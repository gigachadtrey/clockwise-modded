/* Cat ears that are alive: drawn in the wearer's own hair colour, with fluff inside, and each one is a springy flap on the head. It lags behind when
 * the head moves, overshoots, flops over when the head hangs down, folds back when falling, and twitches now and then. Included by core.h. */
typedef struct { double bend, bv, tip, tv, len, lv; int twitch; } Ear;      /* bend: at the root, tip: how much more towards the tip (both to the right of the head's own up), len: stretched */
static struct { int on, set, shown; double s, hx, hy, vx, vy, up, spin, lx, ly, top[2]; uint32_t fur; Ear e[2]; float ux, uy; } g_ears[WHO_COUNT];
static void head_center(Pet *p, double *hx, double *hy);
static uint32_t ft_over(uint32_t top, uint32_t D) { unsigned ia = 255 - (top >> 24); uint32_t o = 0; for (int k = 0; k < 32; k += 8) { unsigned v = (top >> k & 255) + ((D >> k & 255) * ia + 127) / 255; o |= (uint32_t)(v > 255 ? 255 : v) << k; } return o; }

/* the colour of the hair (what there is most of on top of the head, outlines left out), and how high it goes where the ears are */
static void ears_measure(Pet *p)
{
    const FrameSet *fs = FS(p); const uint32_t *im = p->frm[1][F_STAND]; double k = 0.1 * p->s, cx = fs->joint[1][F_STAND][J_H][0] * k, cy = fs->joint[1][F_STAND][J_H][1] * k, r = fs->acc_r10 * k, mid = head_top(p, 0) * k;
    int w = p->who; g_ears[w].fur = 0xff3a3a44u; g_ears[w].top[0] = g_ears[w].top[1] = mid; if (!im) return;
    static int cnt[512]; static unsigned sum[512][3]; memset(cnt, 0, sizeof cnt); memset(sum, 0, sizeof sum);
    for (int y = (int)(cy - mid); y < cy - mid * 0.45; y++) for (int x = (int)(cx - 0.75 * r); x < cx + 0.75 * r; x++) {
        if (x < 0 || y < 0 || x >= p->fw || y >= p->fh) continue; uint32_t c = im[(size_t)y * p->fw + x]; if (c >> 24 < 250) continue;
        int R = c >> 16 & 255, G = c >> 8 & 255, B = c & 255, q = R >> 5 << 6 | G >> 5 << 3 | B >> 5; cnt[q]++; sum[q][0] += R; sum[q][1] += G; sum[q][2] += B;
    }
    int best = -1, all = 0; for (int q = 0; q < 512; q++) all += cnt[q];
    for (int q = 1; q < 512; q++) if (best < 0 || cnt[q] > cnt[best]) best = q;       /* (0: outlines, and hair that is as black as they are) */
    if (cnt[best] * 5 < all) best = 0;
    if (cnt[best]) g_ears[w].fur = 0xff000000u | sum[best][0] / cnt[best] << 16 | sum[best][1] / cnt[best] << 8 | sum[best][2] / cnt[best];
    for (int e = 0; e < 2; e++) {
        double low = 1e9; for (int j = -2; j <= 2; j++) { int x = (int)(cx + ((e ? 0.56 : -0.56) + j * 0.07) * r), y = 0; if (x < 0 || x >= p->fw) continue; while (y < cy && im[(size_t)y * p->fw + x] >> 24 < 200) y++; if (cy - y < low) low = cy - y; }
        g_ears[w].top[e] = clampd(low, 0.55 * r, mid);
    }
}
static double ear_noise(int i) { double v = sin(i * 12.9898) * 43758.5453; return v - floor(v); }
static uint32_t ear_mix(uint32_t a, uint32_t b, double t) { uint32_t o = 0xff000000u; for (int k = 0; k < 24; k += 8) o |= (uint32_t)((a >> k & 255) * (1 - t) + (b >> k & 255) * t + 0.5) << k; return o; }
/* one of them: the middle line starts at (x, y), and bends on its way to the tip. side -1 left, 1 right (of the picture) */
static void ear_draw(uint32_t *dst, int W, int H, int stride, double x, double y, double ux, double uy, double r, int side, const Ear *e, uint32_t fur)
{
    enum { N = 22 }; double px[N + 1], py[N + 1], L = r * 1.32 * e->len, w0 = r * 0.52 / sqrt(e->len), ol = r * 0.085, base = atan2(ux, -uy) + side * 0.20; if (ol < 0.9) ol = 0.9;
    double lum = ((fur >> 16 & 255) * 3 + (fur >> 8 & 255) * 6 + (fur & 255)) / 10.0; uint32_t line = ear_mix(fur, 0xff0c0a10u, lum > 60 ? 0.84 : 0.7), light = ear_mix(fur, 0xffffffffu, lum > 60 ? 0.22 : 0.17), dark = ear_mix(fur, 0xff1a1024u, 0.34), tuft = ear_mix(fur, 0xfffff4f2u, 0.72);
    px[0] = x; py[0] = y; double mnx = x, mxx = x, mny = y, mxy = y;
    for (int i = 1; i <= N; i++) { double u = (i - 0.5) / N, a = base + e->bend * (0.35 + 0.65 * u) + e->tip * u * u - side * 0.10 * u; px[i] = px[i - 1] + sin(a) * L / N; py[i] = py[i - 1] - cos(a) * L / N; mnx = fmin(mnx, px[i]); mxx = fmax(mxx, px[i]); mny = fmin(mny, py[i]); mxy = fmax(mxy, py[i]); }
    double pad = w0 + ol + 4; int x0 = (int)fmax(0, mnx - pad), x1 = (int)fmin(W - 1, mxx + pad), y0 = (int)fmax(0, mny - pad), y1 = (int)fmin(H - 1, mxy + pad);
    for (int Y = y0; Y <= y1; Y++) for (int X = x0; X <= x1; X++) {
        double qx = X + 0.5, qy = Y + 0.5, bd = 1e18, u = 0, off = 0; int bi = 0;
        for (int i = 0; i <= N; i++) { double d = (qx - px[i]) * (qx - px[i]) + (qy - py[i]) * (qy - py[i]); if (d < bd) { bd = d; bi = i; } }
        int i0 = bi > 0 ? bi - 1 : 0, i1 = bi < N ? bi + 1 : N; double tx = px[i1] - px[i0], ty = py[i1] - py[i0], tl = hypot(tx, ty); if (tl < 1e-6) continue; tx /= tl; ty /= tl;
        double al = (qx - px[bi]) * tx + (qy - py[bi]) * ty; off = -(qx - px[bi]) * ty + (qy - py[bi]) * tx; u = (double)bi / N + al / L;     /* along the ear, and to the right of it */
        if (u < -0.22) continue;
        double uu = clampd(u, 0, 1), wid = w0 * pow(1 - uu, 0.62) * (1 + 0.10 * sin(uu * M_PI)) * (0.74 + 0.26 * sin(clampd((u + 0.14) / 0.30, 0, 1) * M_PI / 2)), out = off * side > 0 ? 1.06 : 0.94, d = fabs(off) - wid * out;       /* < 0: inside */
        if (u > 1) d = hypot(fabs(off), (u - 1) * L); else d *= 0.88 - 0.24 * uu;             /* (the edge leans, so it is nearer than straight across) */
        double root = clampd((u + 0.20) / 0.17, 0, 1), body = clampd(0.5 - d, 0, 1), edge = clampd(0.5 - (d - ol), 0, 1), glow = clampd((2.6 + ol - d) / 2.2, 0, 1) * 0.36;
        if (edge <= 0 && glow <= 0) continue;
        /* fur: lighter along the outer side, darker at the root, and thin strands */
        double q = clampd(off * side / (wid + 0.01), -1, 1), st = ear_noise((int)(q * 9 + 40) + side * 50); uint32_t c = ear_mix(fur, light, clampd(q * 0.9 + 0.15 + (st - 0.5) * 0.5, 0, 1)); c = ear_mix(c, dark, clampd(0.5 - fabs(uu - 0.2) * 2.4 + (st - 0.5) * 0.2, 0, 0.3) * clampd((u - 0.02) * 7, 0, 1));
        /* the inside: pink, deeper towards the root, with an edge of tufts that grow in from the inner side */
        double iw = wid * 0.62 - r * 0.03, io = off + side * wid * 0.10, in = clampd((iw - fabs(io)) * 0.9 + 0.5, 0, 1) * clampd((u - 0.06) * r * 0.9, 0, 1) * clampd((0.86 - u) * r, 0, 1);
        if (in > 0) { uint32_t pk = ear_mix(0xffd9708au, 0xffffb9c4u, clampd(uu * 1.5, 0, 1)); double fl = -io * side / (iw + 0.01);      /* 1 at the inner side */
            pk = ear_mix(pk, 0xffb04e6cu, clampd((fabs(io) - iw + r * 0.10) / (r * 0.10), 0, 1) * 0.45);
            double reach = 0.10 + 0.95 * (0.5 + 0.5 * cos(uu * 24 + fl * 2.4)) * (1 - uu) * 0.9, tu = clampd((fl - (1 - reach)) * iw * 0.8 + 0.3, 0, 1) * (uu < 0.62); pk = ear_mix(pk, tuft, tu * 0.92); c = ear_mix(c, pk, in); }
        double lineq = 1 - body; c = ear_mix(c, line, lineq * clampd((u + 0.02) * 12, 0, 1)); double A = (edge > body ? edge * clampd((u + 0.10) * 9, 0, 1) : body); if (A < body) A = body; A *= root;
        uint32_t *o = &dst[(size_t)Y * stride + X], D = *o, R = 0; double da = (D >> 24) / 255.0; if (u < 0.05) A *= 1 - (1 - da) * clampd((0.05 - u) * r * 0.6, 0, 1);      /* below the hairline only on the head itself */
        double g = glow * root * (1 - A) * (1 - da); static const int GL[3] = { 206, 222, 236 };
        for (int k = 0; k < 3; k++) { double v = (c >> 8 * k & 255) * A + (D >> 8 * k & 255) * (1 - A) + GL[k] * g; R |= (uint32_t)(v > 255 ? 255 : v + 0.5) << 8 * k; }
        double a = A + da * (1 - A) + g; unsigned ia = (unsigned)(a > 1 ? 255 : a * 255 + 0.5); for (int k = 0; k < 24; k += 8) if ((R >> k & 255) > ia) R = (R & ~(255u << k)) | ia << k;
        *o = ia << 24 | R;
    }
}
static int cat_ears(const Pet *p) { return p->acc[SLOT_HEAD] == ACC_EARS && !p->evil && !(p->cworn && p->cslot == SLOT_HEAD && p->cimg); }
static int fox_ears(const Pet *p) { return p->set == SET_CICI && !g_skin[SET_CICI] && !p->evil; }        /* Cici's own */
static int has_ears(const Pet *p) { return cat_ears(p) || fox_ears(p); }
static void ears_need(Pet *p) { int w = p->who; if (!g_ears[w].on || g_ears[w].set != p->set || g_ears[w].s != p->s) { memset(&g_ears[w], 0, sizeof g_ears[w]); g_ears[w].on = 1; g_ears[w].set = p->set; g_ears[w].s = p->s; g_ears[w].e[0].len = g_ears[w].e[1].len = 1; g_ears[w].lx = -1e9; ears_measure(p); } }
/* Cici's own ears: the drawing of tools/cici_render.m (tuft, ear, dark tip, white fluff), painted once at her size and then bent along the middle line.
 * In its units: the root is at (0, 0), up is -y. They are behind everything else of her. */
enum { FX_X0 = -10, FX_X1 = 10, FX_Y0 = -35, FX_Y1 = 7 };
static struct { double s, k; int w, h; uint32_t *px; float *far_; } g_fox;       /* px: premultiplied; far_: how far outside of it, in units */
typedef struct { int n; double p[96][2]; } FoxPath;
static void fox_path(FoxPath *o, const double *d, int n)       /* n times: control point, end point (a straight line: both the same). The first pair is the start */
{
    o->n = 0; double x = d[0], y = d[1]; o->p[o->n][0] = x; o->p[o->n++][1] = y;
    for (int i = 1; i < n; i++) { const double *q = d + i * 4 - 2; int m = q[0] == q[2] && q[1] == q[3] ? 1 : 12; for (int j = 1; j <= m; j++) { double t = (double)j / m, a = (1 - t) * (1 - t), b = 2 * t * (1 - t), c = t * t; o->p[o->n][0] = m == 1 ? q[2] : a * x + b * q[0] + c * q[2]; o->p[o->n++][1] = m == 1 ? q[3] : a * y + b * q[1] + c * q[3]; } x = q[2]; y = q[3]; }
}
static double fox_dist(const FoxPath *o, double x, double y)   /* < 0: inside */
{
    double best = 1e9; int in = 0;
    for (int i = 0, j = o->n - 1; i < o->n; j = i++) {
        double ax = o->p[j][0], ay = o->p[j][1], bx = o->p[i][0], by = o->p[i][1], dx = bx - ax, dy = by - ay, l = dx * dx + dy * dy, t = l > 0 ? clampd(((x - ax) * dx + (y - ay) * dy) / l, 0, 1) : 0, d = hypot(x - ax - t * dx, y - ay - t * dy);
        if (d < best) best = d; if ((ay > y) != (by > y) && x < ax + (y - ay) / (by - ay) * dx) in = !in;
    }
    return in ? -best : best;
}
static int fox_make(double s)
{
    if (g_fox.px && g_fox.s == s) return 1;
#define Q(a, b, c, d) a, b, c, d
#define L_(a, b) a, b, a, b
    static const double TUFT[] = { -1, -26, Q(-2.6, -31, -6.4, -31.4), Q(-4.4, -29.4, -5.4, -28), Q(-3, -28.4, -2.4, -26) }, EAR[] = { -5.4, 4, Q(-6.4, -14, -1.6, -27.4), Q(5, -17, 6, 4) },
        TIP[] = { -5.2, -12.8, Q(-4.4, -20, -1.6, -27.2), Q(2, -21.4, 4.2, -13.6), L_(2.6, -15.4), L_(1.2, -12.4), L_(-0.6, -16), L_(-2.4, -12.4), L_(-3.8, -14.8) },
        FLUFF[] = { -2.8, 1, L_(-4, -2), L_(-2.4, -2.4), L_(-3.4, -5), L_(-1.8, -5), Q(-1.6, -13, -0.6, -18.6), Q(2.4, -12, 3, -5.4), L_(4.4, -4.4), L_(3.4, -2.6), L_(4.6, -0.6), L_(3.6, 1) };
#undef Q
#undef L_
#define FX_N(a) ((int)(sizeof(a) / sizeof *(a)) - 2) / 4 + 1
    static FoxPath P[4]; fox_path(&P[0], TUFT, FX_N(TUFT)); fox_path(&P[1], EAR, FX_N(EAR)); fox_path(&P[2], TIP, FX_N(TIP)); fox_path(&P[3], FLUFF, FX_N(FLUFF));
#undef FX_N
    static const uint32_t FILL[4] = { 0xffffffffu, 0xffffca5cu, 0xff713d20u, 0xffffffffu }; static const double OL[4] = { 0.8, 1.0, 0, 0.55 };
    double k = clampd(2 * s, 3, 10); int w = (int)ceil((FX_X1 - FX_X0) * k), h = (int)ceil((FX_Y1 - FX_Y0) * k);
    free(g_fox.px); free(g_fox.far_); g_fox.px = (uint32_t *)malloc((size_t)w * h * 4); g_fox.far_ = (float *)malloc((size_t)w * h * sizeof(float)); g_fox.s = s; g_fox.k = k; g_fox.w = w; g_fox.h = h;
    if (!g_fox.px || !g_fox.far_) { free(g_fox.px); free(g_fox.far_); g_fox.px = NULL; g_fox.far_ = NULL; return 0; }
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
        double X = FX_X0 + (x + 0.5) / k, Y = FX_Y0 + (y + 0.5) / k, d[4], A = 0, c[3] = { 0, 0, 0 };
        for (int i = 0; i < 4; i++) {
            d[i] = fox_dist(&P[i], X, Y);
            for (int q = OL[i] > 0 ? 0 : 1; q < 2; q++) { double a = clampd(0.5 - (d[i] - (q ? 0 : OL[i])) * k, 0, 1); uint32_t col = q ? FILL[i] : 0xff0b0a0cu; A = a + A * (1 - a); for (int j = 0; j < 3; j++) c[j] = (col >> 8 * j & 255) * a + c[j] * (1 - a); }
        }
        g_fox.far_[y * w + x] = (float)fmin(d[0] - OL[0], d[1] - OL[1]);
        g_fox.px[y * w + x] = (uint32_t)(A * 255 + 0.5) << 24 | (uint32_t)(c[2] + 0.5) << 16 | (uint32_t)(c[1] + 0.5) << 8 | (uint32_t)(c[0] + 0.5);
    }
    return 1;
}
static void fox_draw(const Ear *ears, double s, uint32_t *dst, int W, int H, int stride, double hx, double hy, double up, int fi)
{
    enum { N = 24 }; if (!fox_make(s)) return; double c0 = cos(up), s0 = sin(up); int mir = fi ? -1 : 1;      /* (the drawing looks to the left) */
    for (int k = 0; k < 2; k++) {
        const Ear *q = &ears[fi ? !k : k]; double ox = (k ? 9.6 : -9.4) * mir * s, oy = -10 * s, base = up + mir * (k ? 38 : -7) * M_PI / 180, px[N + 1], py[N + 1], an[N + 1], L = -FX_Y0 * s * q->len / N; int flip = (k ? -1 : 1) * mir;
        px[0] = hx + ox * c0 - oy * s0; py[0] = hy + ox * s0 + oy * c0; double x0 = px[0], x1 = x0, y0 = py[0], y1 = y0;
        for (int i = 0; i <= N; i++) { double u = (double)i / N; an[i] = base + (q->bend * (0.35 + 0.65 * u) + q->tip * u * u) * clampd(u * 6, 0, 1); }
        for (int i = 1; i <= N; i++) { double a = (an[i - 1] + an[i]) / 2; px[i] = px[i - 1] + sin(a) * L; py[i] = py[i - 1] - cos(a) * L; x0 = fmin(x0, px[i]); x1 = fmax(x1, px[i]); y0 = fmin(y0, py[i]); y1 = fmax(y1, py[i]); }
        double pad = 10 * s + 4; int X0 = (int)fmax(0, x0 - pad), X1 = (int)fmin(W - 1, x1 + pad), Y0 = (int)fmax(0, y0 - pad), Y1 = (int)fmin(H - 1, y1 + pad);
        for (int Y = Y0; Y <= Y1; Y++) for (int X = X0; X <= X1; X++) {
            double sum[4] = { 0, 0, 0, 0 }, glow = 0;
            for (int j = 0; j < 4; j++) {
                double wx = X + 0.25 + 0.5 * (j & 1), wy = Y + 0.25 + 0.5 * (j >> 1), bd = 1e18; int b = 0;
                for (int i = 0; i <= N; i++) { double d = (wx - px[i]) * (wx - px[i]) + (wy - py[i]) * (wy - py[i]); if (d < bd) { bd = d; b = i; } }
                double sa = sin(an[b]), ca = cos(an[b]), dx = wx - px[b], dy = wy - py[b], off = dx * ca + dy * sa, al = b * L + dx * sa - dy * ca;
                double tx = (off * flip / s - FX_X0) * g_fox.k - 0.5, ty = (-al / (s * q->len) - FX_Y0) * g_fox.k - 0.5; int ix = (int)floor(tx), iy = (int)floor(ty); if (ix < 0 || iy < 0 || ix >= g_fox.w - 1 || iy >= g_fox.h - 1) continue;
                double fx = tx - ix, fy = ty - iy; const uint32_t *t = &g_fox.px[(size_t)iy * g_fox.w + ix];
                for (int m = 0; m < 4; m++) sum[m] += (((t[0] >> 8 * m & 255) * (1 - fx) + (t[1] >> 8 * m & 255) * fx) * (1 - fy) + ((t[g_fox.w] >> 8 * m & 255) * (1 - fx) + (t[g_fox.w + 1] >> 8 * m & 255) * fx) * fy) / 4;
                glow += clampd((2.9 - g_fox.far_[iy * g_fox.w + ix] * s) / 1.6, 0, 1) * 0.42 / 4;
            }
            double A = sum[3] / 255, g = glow * (1 - A); if (A + g < 0.004) continue; static const int GL[4] = { 206, 222, 236, 255 }; uint32_t t = 0, *o = &dst[(size_t)Y * stride + X], D = *o;
            for (int m = 0; m < 4; m++) { double v = sum[m] + GL[m] * g; t |= (uint32_t)(v > 255 ? 255 : v + 0.5) << 8 * m; }
            *o = D >> 24 < 118 && A > 0.02 ? ft_over(t, D) : ft_over(D, t);      /* (the pale glow of the body does not lie on the ears) */
        }
    }
}
static void ears_draw(Pet *p, uint32_t *dst, int W, int H, int stride, double hx, double hy, double ux, double uy, int fi)
{
    ears_need(p); int w = p->who; double r = FS(p)->acc_r10 * 0.1 * p->s, rx = -uy, ry = ux; g_ears[w].ux = (float)ux; g_ears[w].uy = (float)uy;
    if (fox_ears(p)) fox_draw(g_ears[w].e, p->s, dst, W, H, stride, hx, hy, atan2(ux, -uy), fi);
    if (!cat_ears(p) || !p->wear[SLOT_HEAD].px) return;
    for (int e = 0; e < 2; e++) { int side = e ? 1 : -1; double t = g_ears[w].top[fi ? e : !e] - 0.10 * r, x = hx + rx * side * 0.56 * r + ux * t, y = hy + ry * side * 0.56 * r + uy * t; ear_draw(dst, W, H, stride, x, y, ux, uy, r, side, &g_ears[w].e[e], g_ears[w].fur); }
}
/* once per frame: the head pulls the ears along */
static void ears_tick(Pet *p)
{
    if (!has_ears(p)) { g_ears[p->who].on = 0; return; }
    ears_need(p); int w = p->who, moved = 0; double hx, hy, dt = FRAME_DT, S = 60 * p->s; if (dt <= 0) return; head_center(p, &hx, &hy);
    double up = atan2(g_ears[w].ux, -g_ears[w].uy); if (!p->limbs) up -= p->angle;       /* the picture itself is turned, too */
    double jump = hypot(hx - g_ears[w].lx, hy - g_ears[w].ly); if (g_ears[w].lx < -1e8 || jump > 220 * p->s) { g_ears[w].lx = hx; g_ears[w].ly = hy; g_ears[w].vx = g_ears[w].vy = 0; g_ears[w].up = up; }
    double vx = (hx - g_ears[w].lx) / dt, vy = (hy - g_ears[w].ly) / dt, nx = g_ears[w].vx + (vx - g_ears[w].vx) * 0.35, ny = g_ears[w].vy + (vy - g_ears[w].vy) * 0.35, ax = clampd((nx - g_ears[w].vx) / dt / S, -90, 90), ay = clampd((ny - g_ears[w].vy) / dt / S, -90, 90);
    double turn = wrap_pi(up - g_ears[w].up), sp = g_ears[w].spin + (clampd(turn / dt, -25, 25) - g_ears[w].spin) * 0.35, sa = clampd((sp - g_ears[w].spin) / dt, -220, 220);
    g_ears[w].lx = hx; g_ears[w].ly = hy; g_ears[w].vx = nx; g_ears[w].vy = ny; g_ears[w].up = up; g_ears[w].spin = sp;
    double c = cos(up), s = sin(up), side_a = ax * c + ay * s, up_a = ax * s - ay * c, side_v = (nx * c + ny * s) / S, up_v = (nx * s - ny * c) / S, g = s * 9;      /* in the head's own directions; g: hanging over */
    int scared = p->frame == F_SURPRISED || p->fright > 0;
    for (int e = 0; e < 2; e++) {
        Ear *q = &g_ears[w].e[e]; int side = e ? 1 : -1; double hz = e ? 1.06 : 0.95, K = 420 * hz, D = 6.6, rest = side * (clampd(up_v * 0.075, -0.25, 0.85) + (scared ? 0.45 : 0) + (p->st == ST_SIT && p->frame == F_SLEEP ? 0.35 : 0) + (c < 0 ? -c * 0.25 : 0) + (p->frame == F_PET0 || p->frame == F_PET1 ? 0.4 : 0));      /* rushing up or being scared: folded to the sides */
        if (q->twitch > 0) { q->twitch--; if (q->twitch % 9 == 8) q->bv += side * 9; } else if (rand() % (fox_ears(p) ? 900 : 420) == 0 && !p->dead) q->twitch = rand() % 3 ? 9 : 18;
        double f = clampd(-side_a * 4.5 - sa * 0.3 - side_v * 2.2, -330, 330) + g * 7; q->bv += (f - K * (q->bend - rest) * (1 + 1.6 * q->bend * q->bend) - D * q->bv) * dt; q->bend = clampd(q->bend + q->bv * dt, -1.25, 1.25);
        q->tv += ((q->bend - rest) * 260 + f * 0.8 - 440 * hz * q->tip * (1 + q->tip * q->tip) - 9 * q->tv - q->bv * 9) * dt; q->tip = clampd(q->tip + q->tv * dt, -1.5, 1.5);
        q->lv += (-up_a * 2.0 - 520 * (q->len - 1) * (1 + 14 * (q->len - 1) * (q->len - 1)) - 6.5 * q->lv) * dt; q->len = clampd(q->len + q->lv * dt, 0.72, 1.32);
        moved = moved * 31 + (int)lround(q->bend * 45) + 97 * (int)lround(q->tip * 40) + 9973 * (int)lround(q->len * 60);
    }
    if (moved != g_ears[w].shown) { g_ears[w].shown = moved; p->gen++; }
}
