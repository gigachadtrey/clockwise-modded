/* One action per character that nobody else does. Each runs as a scripted on-ground act (ST_EVENT / ACT_SCENE), so being
 * grabbed, hit, shot, thrown or losing the window underneath ends it through the engine's own paths; uq_tick then tidies
 * up. Props are painted into the pet's own picture (uq_draw, from dressed()), in "grid units" measured from the feet,
 * x forwards and y up. Anything that falls, bounces, swings or hops is integrated with gravity. Included by winplay.h. */
enum { UQ_NONE, UQ_REWIND, UQ_FAST, UQ_SWEEP, UQ_YOYO, UQ_CAN, UQ_MIRROR, UQ_BOX, UQ_TEA, UQ_DIRT,      /* order = CHARS */
       UQ_LAPTOP, UQ_SHOTGUN, UQ_SANDWICH, UQ_REBOOT, UQ_VISOR, UQ_CAT, UQ_CASTLE, UQ_TRAIN, UQ_RAM, UQ_FISH, UQ_MINES, UQ_PJSK, UQ_MILK, UQ_IPOD, UQ_BOOK, UQ_BOOM, UQ_GOLD, UQ_SAW, UQ_COCO, UQ_CHEESE, UQ_ICE, UQ_VOLLEY, UQ_BOGO, UQ_TV, UQ_BOP, UQ_SOULS, UQ_ROBUX, UQ_PRESS, UQ_SWIRL, UQ_MANGOS, UQ_MONSTER, UQ_RED, UQ_JUMPS, UQ_LISTEN,
       UQ_ORACLE, UQ_DOODLE, UQ_SHRED, UQ_STORM, UQ_SITE, UQ_TOAST, UQ_GADGET, UQ_CANDLES, UQ_SAUCE, UQ_TANTRUM, UQ_RAVE, UQ_SONG, UQ_KAO, UQ_SUNDAE, UQ_SQUIRT, UQ_ROLL, UQ_BOUNCE, UQ_ZAP, UQ_KILL, UQ_RKO, UQ_ZANDRO, UQ_BONES, UQ_GASTER, UQ_SHRIMP, UQ_PETALS, UQ_DOUGH, UQ_HUNT, UQ_BURN, UQ_SPLASH, UQ_OBBY, UQ_SLASH, UQ_SCAN, UQ_PARTNER };
#ifndef __cplusplus
_Static_assert(UQ_WINGS == UQ_PARTNER + 1, "UQ_WINGS");
#endif
#define UQ_HIST 90
static struct { float x; signed char facing; unsigned char frame; } g_uqh[UQ_HIST];   /* Clockwise's last few seconds */
static int g_uqh_n;            /* (the test harness sets the second) */
static unsigned g_uq_next;

/* ---- painting (only onto the canvas of the pet doing it) */
typedef struct { uint32_t *px; int w, h; double s, ox, oy; int dir; } Pic;
static void pic_px(Pic *c, int x, int y, uint32_t col) { if (x >= 0 && y >= 0 && x < c->w && y < c->h) c->px[(size_t)y * c->w + x] = col; else out_of(x, y, c->w, c->h); }
#define INK 0xff17141cu
static void pic_blob(Pic *c, double ax, double ay, double bx, double by, double r, uint32_t col)     /* a fat line */
{
    double x0 = c->ox + c->dir * ax * c->s, y0 = c->oy - ay * c->s, x1 = c->ox + c->dir * bx * c->s, y1 = c->oy - by * c->s, R = r * c->s;
    if (R < 0.7) R = 0.7;
    double dx = x1 - x0, dy = y1 - y0, L2 = dx * dx + dy * dy;
    for (int y = (int)(fmin(y0, y1) - R); y <= (int)(fmax(y0, y1) + R) + 1; y++)
        for (int x = (int)(fmin(x0, x1) - R); x <= (int)(fmax(x0, x1) + R) + 1; x++) {
            double u = L2 > 0 ? clampd(((x + 0.5 - x0) * dx + (y + 0.5 - y0) * dy) / L2, 0, 1) : 0;
            double ex = x + 0.5 - x0 - u * dx, ey = y + 0.5 - y0 - u * dy;
            if (ex * ex + ey * ey <= R * R) pic_px(c, x, y, col);
        }
}
static void pic_line(Pic *c, double ax, double ay, double bx, double by, double r, uint32_t col) { pic_blob(c, ax, ay, bx, by, r + 1.3, INK); pic_blob(c, ax, ay, bx, by, r, col); }
static void pic_disc(Pic *c, double x, double y, double r, uint32_t col) { pic_line(c, x, y, x, y, r, col); }
static void pic_fill(Pic *c, double x, double y, double w, double h, uint32_t col)                    /* corner (x,y), y up */
{
    double a = c->ox + c->dir * x * c->s, b = c->ox + c->dir * (x + w) * c->s;
    int x0 = (int)fmin(a, b), x1 = (int)fmax(a, b), y0 = (int)(c->oy - (y + h) * c->s), y1 = (int)(c->oy - y * c->s);
    for (int yy = y0; yy < y1; yy++) for (int xx = x0; xx < x1; xx++) pic_px(c, xx, yy, col);
}
static void pic_tint(Pic *c, double x, double y, double w, double h, uint32_t col)                    /* see-through: over the pet and the empty space round it */
{
    double a = c->ox + c->dir * x * c->s, b = c->ox + c->dir * (x + w) * c->s;
    int x0 = (int)fmax(0, fmin(a, b)), x1 = (int)fmin(c->w, fmax(a, b)), y0 = (int)fmax(0, c->oy - (y + h) * c->s), y1 = (int)fmin(c->h, c->oy - y * c->s);
    for (int yy = y0; yy < y1; yy++) for (int xx = x0; xx < x1; xx++) {
        uint32_t *d = &c->px[(size_t)yy * c->w + xx], o = 0;
        for (int k = 0; k < 32; k += 8) o |= (((*d >> k & 255) + (col >> k & 255)) / 2) << k;       /* half and half (premultiplied) */
        *d = o;
    }
}
static void pic_box(Pic *c, double x, double y, double w, double h, uint32_t col) { pic_fill(c, x - 1.5, y - 1.5, w + 3, h + 3, INK); pic_fill(c, x, y, w, h, col); }
/* tiny 3x5 letters, never mirrored; centred on grid x */
static void pic_text(Pic *c, double x, double y, const char *t, double size, uint32_t col)
{
    static const struct { char ch; unsigned short bits; } F[] = {
        { 'R', 0x6BAD }, { 'O', 0x2B6A }, { 'C', 0x3923 }, { 'K', 0x5BAD }, { 'S', 0x388E }, { 'G', 0x396B }, { 'I', 0x7497 }, { 'T', 0x7492 },
        { 'P', 0x6BA4 }, { 'U', 0x5B6F }, { 'H', 0x5BED }, { 'D', 0x6B6E }, { 'M', 0x5FED }, { '>', 0x4454 }, { '<', 0x1511 }, { '^', 0x2A00 },
        { '?', 0x6282 }, { '!', 0x2482 }, { '-', 0x01C0 }, { 'v', 0x002A }, { 'x', 0x0AA8 }, { 'o', 0x0AAA }, { '_', 0x0007 }, { '+', 0x05D0 },
        { 'A', 0x2BED }, { 'B', 0x6BAE }, { '2', 0x73E7 }, { '3', 0x73CF }, { '1', 0x2C97 }, { 'F', 0x79A4 }, { 'L', 0x4927 },
        { 'E', 0x79A7 }, { 'N', 0x6B6D }, { 'W', 0x5BFD }, { 'Y', 0x5A92 }, { 'V', 0x5B6A }, { 'J', 0x126A }, { 'Q', 0x2B7B }, { 'X', 0x5AAD }, { 'Z', 0x72A7 }, { '0', 0x7B6F }, { '4', 0x5BC9 },
        { '5', 0x79CF }, { '6', 0x79EF }, { '7', 0x7252 }, { '8', 0x7BEF }, { '9', 0x7BCF }, { '.', 0x0002 }, { ':', 0x0410 }, { '/', 0x12A4 }, { '\'', 0x2400 }, { '%', 0x52A5 }, { '=', 0x0E38 }, { '(', 0x2922 }, { ')', 0x224A } };
    int n = (int)strlen(t), px = (int)(size * c->s + 0.5); if (px < 1) px = 1;
    int x0 = (int)(c->ox + c->dir * x * c->s) - (n * 4 - 1) * px / 2, y0 = (int)(c->oy - y * c->s) - 5 * px / 2;
    for (int i = 0; i < n; i++) for (int k = 0; k < (int)(sizeof F / sizeof F[0]); k++) if (F[k].ch == t[i])
        for (int b = 0; b < 15; b++) if (F[k].bits & (1 << (14 - b)))
            for (int yy = 0; yy < px; yy++) for (int xx = 0; xx < px; xx++) pic_px(c, x0 + i * 4 * px + (b % 3) * px + xx, y0 + (b / 3) * px + yy, col);
}

/* ---- where the body is, in grid units */
static double uq_hx(Pet *p, int fr)                                     /* the near hand */
{
    if (fr >= F_COUNT) { need_frame(p, p->facing > 0, fr); return (p->xhand[p->facing > 0][fr - F_COUNT][0] - as_x(p)) / p->s * p->facing; }
    return (FS(p)->joint[p->facing > 0][fr][J_WN][0] * 0.1 - CV_W * 0.5) * p->facing;
}
static double uq_hy(Pet *p, int fr)
{
    if (fr >= F_COUNT) { need_frame(p, p->facing > 0, fr); return (as_y(p) - p->xhand[p->facing > 0][fr - F_COUNT][1]) / p->s; }
    return CV_GROUND - FS(p)->joint[p->facing > 0][fr][J_WN][1] * 0.1;
}
static void uq_headpt(Pet *p, int fr, float *x, float *y)               /* sprite px; it goes along when the pose moves the head */
{
    int fi = p->facing > 0; if (fr >= F_COUNT) need_frame(p, fi, fr);
    *x = FS(p)->head[fi][TBL(fr)][0] * 0.1f * (float)p->s; *y = FS(p)->head[fi][TBL(fr)][1] * 0.1f * (float)p->s; posed_pt(p, fi, fr, 0, x, y);
}
static double uq_headx(Pet *p, int fr) { float x, y; uq_headpt(p, fr, &x, &y); return (x / p->s - CV_W * 0.5) * p->facing; }
static double uq_heady(Pet *p, int fr) { float x, y; uq_headpt(p, fr, &x, &y); return CV_GROUND - y / p->s; }
/* how far the pose tips the head, in degrees forward (the way he looks): what is worn on it turns along */
static double uq_headtip(Pet *p, int fr)
{
    int fi = p->facing > 0; if (FS(p)->rigid) return 0; if (fr >= F_COUNT) need_frame(p, fi, fr);
    double a[2]; for (int k = 0; k < 2; k++) {
        const short (*j)[2] = FS(p)->joint[fi][k ? F_STAND : TBL(fr)]; float q = 0.1f * (float)p->s, hx = j[J_H][0] * q, hy = j[J_H][1] * q, nx = j[J_N][0] * q, ny = j[J_N][1] * q;
        if (!k) { posed_pt(p, fi, fr, 0, &hx, &hy); posed_pt(p, fi, fr, 0, &nx, &ny); } a[k] = atan2(hx - nx, ny - hy); }
    return (a[0] - a[1]) * 180 / M_PI * p->facing;
}
static double uq_headr(Pet *p) { return FS(p)->head_r10 * 0.1; }
static double uq_grav(Pet *p) { return (g_world.g > 100 ? g_world.g : 100) / p->s / (TPS * (double)TPS); }   /* grid units per tick^2 */

/* ---- loose things: crumbs, shells, a can, clods of earth */
static void uq_bit(Pet *p, int kind, double x, double y, double vx, double vy)
{
    for (int i = 0; i < UQ_BITS; i++) if (!p->bit[i].kind) { p->bit[i].kind = kind; p->bit[i].x = x; p->bit[i].y = y; p->bit[i].vx = vx; p->bit[i].vy = vy; p->bit[i].age = 0; return; }
}
static void uq_bits_step(Pet *p)
{
    double g = uq_grav(p);
    for (int i = 0; i < UQ_BITS; i++) {
        UqBit *b = &p->bit[i]; if (!b->kind || b->kind == 19) continue;       /* 19: a soul, UQ_SOULS moves it */
        b->vy -= g; b->x += b->vx; b->y += b->vy;
        if (b->y < 3) { b->y = 3; b->vy = -b->vy * 0.42; b->vx *= 0.7; if (b->vy < 1.2) b->vy = 0; }
        if (b->x > 92 || b->x < -92) { b->x = clampd(b->x, -92, 92); b->vx = -b->vx * 0.5; }
        if (++b->age > 2 * TPS) b->kind = 0;
    }
}

/* ---- Elena's minesweeper board: which cells are mines, and how far she has got, both follow from one seed */
#define MS_W 9
#define MS_H 5
static unsigned ms_hash(int i, int seed) { unsigned h = (unsigned)i * 2654435761u ^ (unsigned)seed * 40503u; h ^= h >> 13; h *= 1274126177u; return h ^ h >> 16; }
static int ms_mine(int x, int y, int seed) { return x >= 0 && y >= 0 && x < MS_W && y < MS_H && ms_hash(y * MS_W + x, seed) % 6 == 0; }
static int ms_near(int x, int y, int seed) { int n = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) n += ms_mine(x + i, y + j, seed); return n; }

static void ga_end(void);
static int start_gang(int kind, int lead);
#ifdef CW_MODS
static void mod_drawn(Pet *p, Pic *c);
#endif
static void uq_end(Pet *p)
{
    int was = p->uq;
    if ((was == UQ_BOP || was == UQ_RKO) && !p->rb_on) p->angle = 0;
    p->uq = 0; p->gen++; p->hop = 0; p->shown_frame = -1; if (was == UQ_MOD && !p->rb_on) p->angle = 0; if (p->st != ST_BYE) p->alpha = 255;
    memset(p->bit, 0, sizeof p->bit);
    if (!has_extras(p)) { free(p->dress); p->dress = NULL; }
    free(p->wide); p->wide = NULL; p->wide_uq = 0;                                  /* nothing keeps a second picture around */
    if (p->alive && p->st == ST_EVENT && p->act == ACT_SCENE) act_end(p);
    if (was == UQ_CASTLE || was == UQ_PARTNER) {                                   /* never leave the other half mid-air */
        Pet *o = &g_pets[p->uq_with];
        if (o->alive && (o->uq == UQ_CASTLE || o->uq == UQ_PARTNER)) uq_end(o);
    }
#ifdef CW_MODS
    if (was == UQ_MOD) mod_over(p);
#endif
}
static int uq_busy(void) { int n = 0; for (int i = 0; i < WHO_COUNT; i++) n += g_pets[i].alive && g_pets[i].uq != 0 && g_pets[i].uq <= UQ_PARTNER; return n; }
static int g_steady[WHO_COUNT + 1], g_wrap[WHO_COUNT + 1];              /* a mod says so, for this performance: nobody knocks him over; he is seen on both sides while he crosses the edge */
static int steady(const Pet *p) { return (p->uq == UQ_MOD && g_steady[p->who]) || hunting(p) || p->uq == UQ_ROLL || p->uq == UQ_BOUNCE || (p->uq == UQ_MONSTER && p->uq_ph != 5 && p->uq_ph != 6); }      /* (nor the monster, nor who is rolling) */
static int soaring(const Pet *p) { return p->uq == UQ_MOD && p->hop < -40 * p->s; }       /* a mod flies him around: what happens on the floor is far away */
static int uq_free(Pet *p) { return sc_free(p) && !p->uq && (p->st == ST_STAND || p->st == ST_WALK); }
static void uq_begin(Pet *p, int kind)
{
    act_begin(p, ACT_SCENE, 100000);
    p->uq = kind; p->uq_t = 0; p->uq_ph = 0; p->uq_a = p->uq_b = 0; p->uq_x = p->px; p->gen++;
    memset(p->bit, 0, sizeof p->bit);
}
static void set_look(Pet *p, int set);
static struct { int on, who, n, m[WHO_COUNT], i, t, tries, busy, got, total, toss, again; } g_sp;      /* special.h */
static int g_sp_at = -1;                                /* special.h: who it has to be (-1: anybody) */
static int rko_random(void);
#include "gangs.h"
#include "swirl_data.h"
static int g_kill;                                      /* "Clockwise can actually kill" (Settings, off by default) */
static int kill_begin(Pet *p, int who); static int zandro_begin(Pet *p); static int zd_on(const Pet *p); static int hunt_begin(Pet *p, int who, int how); static int zap_ok(Pet *p, Pet *o); static void rko_put(Pet *p, double x, double y, double a); static double rko_floor(Pet *p); static int zandro_random(Pet *p); static int crush_busy(const Pet *p); static void shoot_pet(Pet *p, double x, double y); static void go_down(Pet *p);
static int g_zap;                                       /* "Bread can zap friends" (Settings, off by default) */
static int round_one(const Pet *p), roll_begin(Pet *p, int kind), zap_begin(Pet *p, int who);
static int start_unique_any(Pet *p);
static int start_unique(Pet *p)
{
    if (!start_unique_any(p)) return 0;
    if (p->who >= WHO_CUSTOM0 && g_cust[p->who - WHO_CUSTOM0].count[CW_CATS - 1]) {
        CwCustom *c = &g_cust[p->who - WHO_CUSTOM0];
        g_say_action = 1; say(p, c->list[CW_CATS - 1][rand() % c->count[CW_CATS - 1]], 60); g_say_action = 0;
    }
    return 1;
}
static int start_bop(Pet *p)
{
    if (!uq_free(p)) return 0;
    uq_begin(p, UQ_BOP); say(p, p->who == WHO_CIRCUIT ? L"yo watch this" : L"\x266a \x266b", 45);
    return 1;
}
static const wchar_t *horrible(void)
{
    static const wchar_t *const W[] = { L"what the fuck dude this sounds horrible", L"what the fuck dude this sounds horrible", L"who mixed this. a dishwasher?", L"dude. turn it off", L"my hat sounds better than this", L"nah this is ass" };
    return W[rnd(0, 5)];
}
static void second_line(Pet *p)
{
    static const wchar_t *const W[][2] = { { L"Ask me anything! I know everything!", L"Let me look that up. In my head." }, { L"hold on im drawing something", L"i need a friend. easy" }, { L"let me show you how its done", L"ok MY turn" }, { L"Kneel.", L"You wanted a storm?" }, { L"one website coming right up", L"make a website that is a website. ok" },
        { L"im gonna do it", L"dont try this at home" }, { L"i have invented something", L"Well i do say, behold" }, { L"time for the ritual", L"dont blow on them" }, { L"how hot can it be", L"extra spicy pls" }, { L"IT ALL SUCKS IT ALL SUCKS", L"i am going to lose it" }, { L"helo guys r yall ready", L"this 1 is 4 all of u" }, { L"writing a banger rn", L"one sec im making a song" }, { L"umm wanna c all my faces", L"bunny time hihihi" }, { L"sundae time", L"lets get sundacious" }, { L"somebody say ketchup", L"stand back. or dont lol" } };
    if (p->uq >= UQ_ORACLE && p->uq <= UQ_SQUIRT) say(p, W[p->uq - UQ_ORACLE][rnd(0, 1)], 55);
}
enum { OB_N = 9 };
/* how high he is, t ticks into his obby: from the ground over the blocks and back down */
static double ob_block(const Pet *p, int j) { return j <= 0 || j >= OB_N ? 0 : 26 + (j * 37 + (int)p->uq_len * 11) % 48; }
static double ob_height(const Pet *p, int t)
{
    int J = (int)(0.62 * TPS), a = (int)(0.7 * TPS); if (t < a) return 0; int i = (t - a) / J; double u = ((t - a) % J / (double)J - 0.14) / 0.86; if (u < 0) u = 0; if (i >= OB_N) return 0;
    double h0 = ob_block(p, i), h1 = ob_block(p, i + 1); return h0 + (h1 - h0) * u + 4 * u * (1 - u) * (24 + fabs(h1 - h0) * 0.55);
}
static int in_obby(const Pet *p) { return p->uq == UQ_OBBY; }
static int own_action(Pet *p) { return p->who == WHO_CEN ? UQ_SCAN : p->who == WHO_CRAZED ? UQ_SLASH : p->who == WHO_SNOKUS ? (rnd(0, 1) ? UQ_MINES : UQ_OBBY) : p->who == WHO_JESSA ? UQ_SPLASH : p->who == WHO_MANGOS ? UQ_BURN : p->who == WHO_JOHN ? UQ_DOUGH : p->who == WHO_RUBY ? UQ_PETALS : p->who == WHO_FLOPPA ? UQ_SHRIMP : p->who == WHO_KETCHUP ? UQ_SQUIRT : p->who == WHO_SUNDS ? UQ_SUNDAE : p->who == WHO_RUDOLPH ? UQ_KAO : p->who == WHO_JANIX ? UQ_SONG : p->who == WHO_EMOTICON ? UQ_RAVE : p->who == WHO_TAPHINE ? UQ_TANTRUM : p->who == WHO_TREY ? (rnd(0, 99) < 60 ? UQ_MANGOS : UQ_LAPTOP) : p->who == WHO_DEW ? UQ_MILK : p->who == WHO_PINK ? UQ_IPOD : p->who == WHO_SINGUS ? UQ_RAM : p->who == WHO_JASON ? UQ_MIRROR : p->who == WHO_PLUM ? UQ_BOOM : p->who == WHO_SEBITA ? UQ_GOLD : p->who == WHO_BAD ? UQ_SAW : p->who == WHO_COCO ? UQ_COCO : p->who == WHO_AIDEN ? UQ_CHEESE : p->who == WHO_CRYOGEN ? UQ_ICE : p->who == WHO_OCTAGON ? UQ_VOLLEY : p->who == WHO_SKULL ? UQ_SOULS : p->who == WHO_BREAD ? UQ_ROBUX : p->who == WHO_SBUTTON ? UQ_PRESS : p->who == WHO_WEBSIM ? UQ_SWIRL : p->who == WHO_SARAH ? UQ_MIRROR : p->who == WHO_VERITY ? UQ_MONSTER : p->who == WHO_AKA ? UQ_RED : p->who == WHO_JUMPLINE ? UQ_JUMPS : p->who == WHO_RFM ? UQ_LISTEN : p->who == WHO_NORMAL ? UQ_BOGO : p->who == WHO_GURT ? UQ_TV : p->who == WHO_SETH ? UQ_BOOK : p->who == WHO_MACE ? UQ_CAN : p->who == WHO_AFFECTION ? UQ_SWEEP : p->who == WHO_ELENA ? UQ_FISH + rnd(0, 2) : p->who + 1; }
static int jp_wish(Pet *p); static int jp_jump(Pet *p);
static int sunds_begin(Pet *p, int who, int kind);
static int start_unique_any(Pet *p)
{
    if (crush_busy(p) && !g_sp.on && !on_task(p)) return 0;
    if (p->who == WHO_AADEN) {                          /* his one: tells Trey to work on jumpline (needs Trey close by) */
        if (!uq_free(p) || !jl_ok(p) || !start_gang(GX_JUMPLINE, p->who)) return 0;
        say(p, L"hold on", 25); return 1;
    }
    if (p->who == WHO_TREY && rnd(0, 99) < 40) {        /* now and then Brandon gets the laser, for nothing at all */
        Pet *b = &g_pets[WHO_BRANDON];
        if (uq_free(p) && uq_free(b) && jl_ok(b) && start_gang(GX_JUMPLINE, WHO_BRANDON)) return 1;
    }
    if (p->who == WHO_JUMPLINE) return (rnd(0, 99) < 55 && jp_wish(p)) || jp_jump(p);
    int custom = p->who >= WHO_CUSTOM0;
    if (p->who < 0 || (p->who >= 17 && p->who != WHO_TAPHINE && p->who != WHO_EMOTICON && p->who != WHO_JANIX && p->who != WHO_RUDOLPH && p->who != WHO_SUNDS && p->who != WHO_KETCHUP && p->who != WHO_FLOPPA && p->who != WHO_RUBY && p->who != WHO_JOHN && p->who != WHO_MANGOS && p->who != WHO_JESSA && p->who != WHO_SNOKUS && p->who != WHO_CRAZED && p->who != WHO_CEN && p->who != WHO_SINGUS && p->who != WHO_JASON && p->who != WHO_SETH && p->who != WHO_MACE && p->who != WHO_AFFECTION && p->who != WHO_ELENA && p->who != WHO_PINK && p->who != WHO_PLUM && p->who != WHO_SEBITA && p->who != WHO_BAD && p->who != WHO_COCO && p->who != WHO_AIDEN && p->who != WHO_CRYOGEN && p->who != WHO_OCTAGON && p->who != WHO_NORMAL && p->who != WHO_GURT && p->who != WHO_SKULL && p->who != WHO_BREAD && p->who != WHO_SBUTTON && p->who != WHO_WEBSIM && p->who != WHO_SARAH && p->who != WHO_VERITY && p->who != WHO_AKA && p->who != WHO_JUMPLINE && p->who != WHO_RFM && !custom) /* one per character */ || !uq_free(p)) return 0;
    int kind = custom ? g_cust[p->who - WHO_CUSTOM0].action : own_action(p);
    if (kind <= UQ_NONE || kind >= UQ_PARTNER) return 0;
    if (p->who == WHO_YOTTSU && kind == UQ_YOYO && rnd(0, 1) && start_heli(p)) return 1;                                                     /* Yottsu's other one */
    if (kind == UQ_FAST) { if (ga_target(p, 700) < 0 || !start_gang(GX_YAMS, p->who)) return 0; say(p, L"YAM TIME!!", 45); return 1; }          /* Counterclockwise */
    if (kind == UQ_REBOOT) { if (ga_target(p, 700) < 0 || !start_gang(GX_LAPTOP, p->who)) return 0; say(p, L"booting RockOS...", 45); return 1; }
    if (!g_sp.on && !on_task(p) && zandro_random(p)) return 1;
    if (p->who == WHO_GURT && zd_on(p)) return hunt_begin(p, -1, 0);
    if (kind == UQ_HUNT) return 0;                      /* (only his) */
    if (kind == UQ_BONES || kind == UQ_GASTER) return sunds_begin(p, -1, kind);
    if (p->who == WHO_SUNDS && (g_sp.on ? g_sp.who == p->who : rnd(0, 99) < 60) && sunds_begin(p, -1, rnd(0, 1) ? UQ_BONES : UQ_GASTER)) return 1;
    if (p->who == WHO_CIRCUIT && rnd(0, 1)) return start_bop(p);                        /* Circuit's other one */
    if (kind == UQ_SHOTGUN && ga_target(p, 700) >= 0 && start_gang(GX_SHOT, p->who)) { say(p, L"free lunch bro", 45); return 1; }
    if (!custom && round_one(p) && !on_task(p) && rnd(0, 99) < 35) return roll_begin(p, rnd(0, 1) ? UQ_ROLL : UQ_BOUNCE);
    if (!custom && p->who == WHO_CLOCKWISE && g_kill && (g_sp.on ? g_sp.who == p->who : rnd(0, 99) < 25) && kill_begin(p, -1)) return 1;
    if (!custom && p->who == WHO_BREAD && g_zap && (g_sp.on ? g_sp.who == p->who : rnd(0, 99) < 40) && zap_begin(p, -1)) return 1;
    {   /* the newer ones have a second one, too */
        static const int two[][2] = { { WHO_VERITY, UQ_ORACLE }, { WHO_AKA, UQ_DOODLE }, { WHO_RFM, UQ_SHRED }, { WHO_SARAH, UQ_STORM }, { WHO_WEBSIM, UQ_SITE }, { WHO_BREAD, UQ_TOAST }, { WHO_SBUTTON, UQ_GADGET }, { WHO_SKULL, UQ_CANDLES }, { WHO_BURRITO, UQ_SAUCE } };
        if (!custom && !on_task(p) && rnd(0, 1)) for (size_t i = 0; i < sizeof two / sizeof *two; i++) if (two[i][0] == p->who) { uq_begin(p, two[i][1]); second_line(p); return 1; }
    }
    if (!custom && kind == UQ_VISOR && rnd(0, 1) && start_fly(p)) return 1;                                                    /* Kai's other one */
    if (!custom && kind == UQ_LAPTOP && rnd(0, 1) && start_headhop(p)) return 1;                                               /* Trey's */
    double l, r; int el, er; walk_bounds(p, &l, &r, &el, &er);
    if (kind == UQ_CASTLE) {                            /* needs somebody else on the same surface */
        int best = -1;
        for (int i = 0; i < WHO_COUNT; i++) { Pet *o = &g_pets[i]; if (i != p->who && uq_free(o) && o->plat == p->plat && fabs(o->px - p->px) > 60 * p->s && fabs(o->px - p->px) < 320 * p->s && (best < 0 || rnd(0, 1))) best = i; }
        if (best < 0) return 0;
        Pet *o = &g_pets[best];
        uq_begin(p, kind); uq_begin(o, UQ_PARTNER);
        p->uq_with = best; o->uq_with = p->who; o->uq_x = o->px;
        p->facing = o->px > p->px ? 1 : -1; o->facing = -p->facing;
        say(p, L"CASTLE!", 45);
        return 1;
    }
    if ((kind == UQ_REWIND || kind == UQ_FAST) && r - l < 220 * p->s) return 0;
    uq_begin(p, kind);
    if (kind == UQ_REWIND || kind == UQ_FAST) { p->facing = p->px - l > r - p->px ? -1 : 1; g_uqh_n = 0; }
    static const wchar_t *const line[] = { L"watch my hands go round", L"fast forwarddd!!", L"i should tidy up.", L"wanna see a trick?", L"white monster time",
        L"my hair is perfect today.", L"box time :3", L"tea time? \x2665", L"see ya", L"ok let me push this", L"free lunch bro", L"sandwich time, bonjour",
        L"Rebooting RockOS...", L"visor test~", L"here kitty kitty", 0, L"Tunnelbanan!", L"upgrade time", L"gone fishing", L"minesweeper time", L"one quick song", L"milk break", L"put the song on", L"reading time", 0, L"ooh, shiny", L"time to cut some wood", L"watch this", L"snack time", L"brrr", L"FIRE EVERYTHING", L"sorting time", L"my show is on", L"watch this", L"mmm, souls", L"i cant find robux.", L"what do i do. lets see" };
    if (p->who == WHO_SETH) say(p, L"Scheduled reading. It's in the plan.", 50);
    else if (p->who == WHO_SEBITA) say(p, L"Behold, gentleman.", 50);
    else if (p->who == WHO_BAD) say(p, L"time to do a bad thing", 50);
    else if (p->who == WHO_SKULL) say(p, L"ill eat your souls", 50);
    else if (p->who == WHO_BREAD) say(p, L"i cant find robux.", 50);
    else if (p->who == WHO_SBUTTON) { static const wchar_t *const w[] = { L"lets find out what i do", L"i will press me", L"Well i do say, i am an inventor." }; say(p, w[rnd(0, 2)], 55); }
    else if (kind == UQ_MANGOS) { static const wchar_t *const w[] = { L"yo watch this", L"mango time", L"boiiii" }; say(p, w[rnd(0, 2)], 45); }
    else if (kind == UQ_MONSTER) { static const wchar_t *const w[] = { L"Who were you talking to?", L"Something is coming.", L"You weren't listening to me." }; say(p, w[rnd(0, 2)], 50); }
    else if (kind == UQ_LISTEN) say(p, rnd(0, 1) ? L"ok lets hear it" : L"somebody sent me a song", 50);
    else if (kind == UQ_RED) say(p, p->set == SET_AKA99RED ? L"ok ok calming down" : L"ok now im mad", 45);
    else if (p->who == WHO_SARAH) say(p, rnd(0, 1) ? L"There is no god. Only me." : L"What are YOU looking at.", 55);
    else if (p->who == WHO_WEBSIM) { static const wchar_t *const w[] = { L"ok check this out", L"rendering a swirl real quick", L"watch this lol" }; say(p, w[rnd(0, 2)], 50); }
    else if (p->who == WHO_GURT) say(p, L"SOUTH PARK IS ON 🥶👌", 50);
    else if (p->who == WHO_OCTAGON) say(p, L"testing all cannons", 50);
    else if (p->who == WHO_NORMAL) say(p, L"im going to use bogo sort btw", 50);
    else if (p->who == WHO_CRYOGEN) say(p, L"minus 196. watch this =3", 50);
    else if (p->who == WHO_AIDEN) say(p, L"yo who left cheese here", 50);
    else if (p->who == WHO_COCO) say(p, L"Hello, these are my friends", 50);
    else if (p->who == WHO_AFFECTION) say(p, L"Oki cleaning time. For science.", 50);
    else if (p->who == WHO_DEW) say(p, L"milk break. don't talk to me", 50);
    else if (p->who == WHO_PINK) say(p, L"THE RIZZY MANGO IPOD 🥭🥶🥶", 50);
    else if (p->who == WHO_ELENA) say(p, kind == UQ_FISH ? L"casting. nobody talk" : kind == UQ_MINES ? L"minesweeper. expert only" : L"pjsk time. watch this", 50);
    else if (p->who == WHO_CEN) say(p, p->set == SET_CENB ? L"..." : rnd(0, 1) ? L"Hold still." : L"Hm. Scanning..", 40);
    else if (p->who == WHO_CRAZED) say(p, rnd(0, 1) ? L"do you hear them. the sparks" : L"hehehe. watch this buddeh", 50);
    else if (p->who == WHO_SNOKUS) say(p, kind == UQ_MINES ? L"*plays minesweeper*" : rnd(0, 1) ? L"*plays obbies*" : L"ht15. easy :3", 50);
    else if (p->who == WHO_MACE) say(p, L"Drink Break (Not The One With Legs)", 50);
    else if (kind >= UQ_ORACLE) second_line(p);
    else if (kind <= (int)(sizeof line / sizeof *line) && line[kind - 1]) say(p, line[kind - 1], 50);
    return 1;
}

/* whoever is on the same floor gets the tablet, busy or not (but not in the middle of a job for the user) */
static int pj_target(Pet *p)
{
    if (g_sp_at >= 0) return g_sp_at;
    int best = -1;
    for (int i = 0; i < WHO_COUNT; i++) {
        Pet *o = &g_pets[i];
        if (o == p || on_task(o) || !o->alive || o->dead || o->rb_on || o->dragging || o->pressed || o->rope || !on_ground(o) || o->plat != p->plat || o->st == ST_BYE || fabs(o->px - p->px) > 850 * p->s) continue;
        if (best < 0 || fabs(o->px - p->px) < fabs(g_pets[best].px - p->px)) best = i;
    }
    return best;
}

/* going after somebody and throwing what is in the hand at them. uq_ph: 2 chasing, 3 it is in the air, 4 it has landed */
static int uq_throw(Pet *p, int t, double l, double r, const wchar_t *cry, const wchar_t *hit, const wchar_t *miss)
{
    int sec = TPS; double s = p->s;
    Pet *o = p->uq_with >= 0 ? &g_pets[p->uq_with] : NULL;
    if (o && (!o->alive || o->dead || o->rb_on || on_task(o) || o->plat != p->plat || o->st == ST_BYE)) { o = NULL; p->uq_with = -1; }       /* got away */
    if (p->uq_ph == 2) {
        double d = o ? (o->px - p->px) / s : 0;
        if (t < sec * 2 / 3) { p->frame = XF_ANIM(AN_SHIVER, (t / 2) % 2); if (o) p->facing = d > 0 ? 1 : -1; return 1; }
        if (o) p->facing = d > 0 ? 1 : -1;
        if (o && fabs(d) > 80 && t < 5 * sec) { p->px = clampd(p->px + p->facing * 7 * s * 30 / TPS, l, r); p->frame = XF_SPRINT0 + t % 8; return 1; }
        if (o && fabs(d) > 90) { o = NULL; p->uq_with = -1; }                /* could not get near: the floor will do */
        double T = 0.3 * TPS, g = uq_grav(p), tx = o ? fabs(d) : 46, ty = o ? 70 : 4;
        p->frame = XF_ANIM(AN_POINT, 0); p->uq_a = uq_hx(p, p->frame); p->uq_b = uq_hy(p, p->frame);
        p->uq_len = (tx - p->uq_a) / T; p->uq_v = (ty - p->uq_b) / T + 0.5 * g * T;
        p->uq_ph = 3; p->uq_t = 0; say(p, cry, 35);
        return 1;
    }
    p->frame = p->uq_ph == 3 || t < sec / 2 ? XF_ANIM(AN_POINT, 0) : XF_ANIM(AN_SHRUG, 0);
    p->uq_v -= uq_grav(p); p->uq_a = clampd(p->uq_a + p->uq_len, -90, 90); p->uq_b += p->uq_v;
    if (p->uq_ph == 3 && o && fabs((o->px - p->px) / s * p->facing - p->uq_a) < 14 && p->uq_b > 8) {           /* bonk */
        pet_knock(o, p->facing * 380 * o->s, -300 * o->s, o->plat);
        p->uq_ph = 4; p->uq_t = 0; p->uq_len *= -0.25; p->uq_v = 1.5;
    }
    if (p->uq_b < 4) { p->uq_b = 4; p->uq_v = -p->uq_v * 0.35; if (p->uq_v < 1) p->uq_v = 0; p->uq_len *= 0.6; if (p->uq_ph == 3) { p->uq_ph = 4; p->uq_t = 0; } }
    if (p->uq_ph == 4 && p->uq_t == sec * 2 / 3) say(p, p->uq_with >= 0 ? hit : miss, 55);
    return p->uq_ph == 3 ? t < 3 * sec : t < 2 * sec + sec / 2;
}

#include "monster.h"
#include "zandro.h"
#include "ketchup.h"
#include "jumpline.h"
#include "sofa.h"
#include "rolling.h"
#include "rko.h"
#include "sunds.h"
/* one behaviour tick of the action. Returns 0 when it is over. */
static int uq_step(Pet *p)
{
    int t = ++p->uq_t, sec = TPS;
    double l, r; int el, er; walk_bounds(p, &l, &r, &el, &er);
    double s = p->s;
    p->frame = F_STAND;
    uq_bits_step(p);
    switch (p->uq) {
    case UQ_SOFA: return sofa_step(p);
    case UQ_ROLL: case UQ_BOUNCE: return roll_step(p, t);
    case UQ_ZAP: return zap_step(p, t, l, r);
    case UQ_ZANDRO: return zandro_step(p, t);
    case UQ_HUNT: return hunt_step(p, t, l, r);
    case UQ_KILL: return kill_step(p, t, l, r);
    case UQ_RKO: return rko_step(p, t, l, r);
    case UQ_BONES: case UQ_GASTER: return sunds_step(p, t, l, r);
#ifdef CW_MODS
    case UQ_MOD: return mod_step(p);
#endif
    case UQ_REWIND:
        if (!p->uq_ph) {                                /* does a little stroll, remembering every step */
            p->px = clampd(p->px + p->facing * 2.2 * s * 30 / TPS, l, r);
            p->frame = F_WALK0 + (t / 4) % 6;
            if (t == 2 * sec / 2) p->facing = -p->facing;
            if (t == 3 * sec / 2) p->frame = F_WAVE0;
            if (g_uqh_n < UQ_HIST) { g_uqh[g_uqh_n].x = (float)(p->px - p->uq_x); g_uqh[g_uqh_n].facing = (signed char)p->facing; g_uqh[g_uqh_n].frame = (unsigned char)p->frame; g_uqh_n++; }
            if (g_uqh_n >= UQ_HIST || t >= 2 * sec) { p->uq_ph = 1; say(p, L"<< REWIND <<", 50); }
            return 1;
        }
        if (g_uqh_n <= 0) return t < 8 * sec && ++p->uq_ph < sec / 2;
        --g_uqh_n;
        p->px = clampd(p->uq_x + g_uqh[g_uqh_n].x, l, r); p->facing = g_uqh[g_uqh_n].facing; p->frame = g_uqh[g_uqh_n].frame;
        p->uq_a += 0.45;
        return 1;
    case UQ_FAST:
        p->px += p->facing * 9 * s * 30 / TPS;
        if (p->px >= r || p->px <= l) { p->px = clampd(p->px, l, r); p->facing = -p->facing; p->uq_ph++; }
        p->frame = XF_SPRINT0 + t % 8;
        return t < 3 * sec;
    case UQ_SWEEP:
        p->frame = XF_ANIM(AN_BROOM, (t / (sec / 3)) % 2);
        p->px = clampd(p->px + p->facing * 0.35 * s, l, r);
        if (t % (sec / 3) == 1) for (int i = 0; i < 3; i++) uq_bit(p, 1, 52 + rnd(-4, 8), 6, 0.3 * rnd(2, 7), 0.3 * rnd(1, 6));
        return t < 4 * sec;
    case UQ_YOYO: {                                     /* a weight on a string: it drops, swings, and is reeled back */
        p->frame = XF_ANIM(AN_HOLD, 1);
        double g = uq_grav(p), maxL = uq_hy(p, p->frame) - 8; if (maxL > 62) maxL = 62;
        if (t == 1) { p->uq_a = 0.25; p->uq_b = 0; p->uq_len = 8; p->uq_v = 0; }
        double cycle = fmod(t / (double)sec, 1.6), want = cycle < 1.1 ? maxL : 8;
        p->uq_v += cycle < 1.1 ? g * 0.6 : -g * 0.9; p->uq_len += p->uq_v;
        if (p->uq_len >= maxL) { p->uq_len = maxL; p->uq_v = -p->uq_v * 0.25; }
        if (p->uq_len <= 8) { p->uq_len = 8; p->uq_v = 0; if (want > 8) p->uq_b += 0.09; }        /* a flick of the wrist */
        p->uq_b += -g / (p->uq_len > 12 ? p->uq_len : 12) * sin(p->uq_a);                          /* pendulum */
        p->uq_b *= 0.995; p->uq_a += p->uq_b;
        return t < 5 * sec;
    }
    case UQ_CAN:
        if (t < 2 * sec) p->frame = t < sec / 2 ? XF_ANIM(AN_HOLD, 1) : XF_ANIM(AN_SIP, (t / (sec / 3)) % 2);
        else if (t < 2 * sec + sec / 4) p->frame = XF_ANIM(AN_HOLD, 0);
        else { if (!p->uq_ph) { p->uq_ph = 1; uq_bit(p, 2, uq_hx(p, XF_ANIM(AN_HOLD, 0)), uq_hy(p, XF_ANIM(AN_HOLD, 0)), 2.6, 4.5); say(p, L"yeet. WIRED.", 45); }
               p->frame = XF_ANIM(AN_SHIVER, t % 2); }
        return t < 4 * sec;
    case UQ_MIRROR:
        p->frame = t < 2 * sec ? XF_ANIM(AN_HOLD, 0) : XF_ANIM(AN_SIP, (t / (sec / 4)) % 2);      /* looks, then flips her hair */
        if (t > 2 * sec && t % 4 == 0) uq_bit(p, 3, uq_headx(p, F_STAND) - 14 - rnd(0, 14), uq_heady(p, F_STAND) + rnd(-10, 10), -0.2 * rnd(1, 6), 0.3 * rnd(2, 8));
        if (t == 2 * sec) say(p, L"flawless.", 45);
        return t < 4 * sec;
    case UQ_BOX: {
        if (t == 1) { p->uq_len = 165; p->uq_v = 0; }
        if (t < 3 * sec) { p->uq_v -= uq_grav(p); p->uq_len += p->uq_v; if (p->uq_len < 0) { p->uq_len = 0; p->uq_v = -p->uq_v * 0.3; if (p->uq_v < 1.5) p->uq_v = 0; } }
        else { if (t == 3 * sec) { p->uq_v = 7.5; say(p, L"SURPRISE :3", 45); } p->uq_v -= uq_grav(p); p->uq_len += p->uq_v; }   /* flings it off */
        p->frame = t > sec && t < 3 * sec ? F_SIT : F_STAND;
        if (t > 3 * sec) p->frame = XF_ANIM(AN_CHEER, (t / 6) % 2);
        return t < 4 * sec;
    }
    case UQ_TEA:
        p->frame = t < 2 * sec ? XF_ANIM(AN_HOLD, 0) : XF_ANIM(AN_SIP, (t / (sec / 2)) % 2);
        if (t == 3 * sec) say(p, L"mmm~ lovely", 45);
        return t < 5 * sec;
    case UQ_DIRT: {                                     /* No Name blinks out, and is somewhere else */
        int out = sec, gone = sec + sec / 3, in = 2 * sec + sec / 3;
        p->frame = XF_ANIM(AN_SHIVER, (t / 3) % 2);
        if (t < out) p->alpha = 255 - 255 * t / out;
        else if (t < gone) {
            p->alpha = 0;
            if (t == out) {
                int c[64], n = 0; double hw = half_w(p);
                for (int i = 0; i < g_nplats && n < 64; i++) { Plat *q = &g_plats[i]; if (!q->bot && q->x1 - q->x0 > 2 * hw + 20 && q->y > p->work_t + 160 * s && q->y < p->work_b - 80 * s && q->x0 < p->work_r - hw && q->x1 > p->work_l + hw) c[n++] = i; }
                Window w = 0; double x = p->work_l + hw + rnd(0, (int)(p->work_r - p->work_l - 2 * hw));
                if (n && rnd(0, 99) < 50) { Plat *q = &g_plats[c[rand() % n]]; w = q->win; x = clampd(q->x0 + rnd(0, (int)(q->x1 - q->x0)), q->x0 + hw, q->x1 - hw); }
                p->px = x; attach_plat(p, w, 0);
                p->py = (p->plat ? p->plat_wt : p->work_b) - frame_low(p, F_STAND);
            }
        } else if (t < in) { p->alpha = 255 * (t - gone) / (in - gone); if (t == gone + 2) say(p, L"...huh? where am i", 45); }
        else return 0;
        if ((t < out || t > gone) && t % 3 == 0) uq_bit(p, 5, rnd(-24, 24), rnd(20, 130), 0, 0.1 * rnd(5, 20));
        return 1;
    }
    case UQ_LAPTOP:
        p->frame = F_SIT;
        if (t == 3 * sec) { static const wchar_t *const w[] = { L"ok i'm fixing", L"that's in the next version", L"it compiled. i'm scared", L"why is it 40 files", L"shipped it", L"ok who broke the build. me", L"no tests we die like men", L"pushed to main lol" }; say(p, w[rnd(0, 7)], 55); }
        return t < 4 * sec + sec / 2;
    case UQ_SHOTGUN: {
        int k = t % sec;
        p->frame = XF_ANIM(AN_POINT, k < sec / 6);
        if (k == 1 && t < 3 * sec) { uq_bit(p, 6, uq_hx(p, p->frame), uq_hy(p, p->frame) + 5, -0.2 * rnd(8, 16), 0.3 * rnd(12, 18)); p->px = clampd(p->px - p->facing * 3 * s, l, r); plat_shot_sound(1); }
        if (t == 3 * sec) say(p, L"that wad had it coming", 50);
        return t < 4 * sec;
    }
    case UQ_SANDWICH:
        p->frame = (t / (sec / 2)) % 2 ? XF_ANIM(AN_SIP, 0) : XF_ANIM(AN_HOLD, 1);
        if (t % sec == 3 * sec / 4) { p->uq_ph++; for (int i = 0; i < 3; i++) uq_bit(p, 7, uq_hx(p, XF_ANIM(AN_SIP, 0)), uq_hy(p, XF_ANIM(AN_SIP, 0)) - 3, 0.2 * rnd(-4, 8), 0.2 * rnd(0, 6)); }
        if (p->uq_ph >= 4) { say(p, L"magnifique.", 45); return 0; }
        return 1;
    case UQ_REBOOT:
        p->frame = t < 3 * sec ? F_STAND_BLINK : XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t == 3 * sec) say(p, L"RockOS never crashes!", 55);
        return t < 4 * sec;
    case UQ_VISOR:
        p->frame = XF_ANIM(AN_SHRUG, (t / sec) % 2);
        if (t == sec) say(p, L"\x3053\x3093\x306b\x3061\x306f!", 35);
        if (t == 3 * sec) say(p, L"\x4f60\x597d!", 35);
        return t < 6 * sec;
    case UQ_CAT: {                                      /* the cat trots in, leaps up onto her head, curls up, hops off */
        double headx = uq_headx(p, F_STAND), heady = uq_heady(p, F_STAND) + uq_headr(p), g = uq_grav(p);
        p->frame = F_STAND;
        if (t == 1) { p->uq_a = 78; p->uq_b = 0; p->uq_ph = 0; }
        if (p->uq_ph == 0) { p->uq_a -= 1.4; if (p->uq_a <= 45) { double T = 0.55 * TPS; p->uq_ph = 1; p->uq_v = (heady - p->uq_b) / T + 0.5 * g * T; p->uq_len = (headx - p->uq_a) / T; } }
        else if (p->uq_ph == 1) { p->uq_v -= g; p->uq_a += p->uq_len; p->uq_b += p->uq_v; if (p->uq_v < 0 && p->uq_b <= heady) { p->uq_b = heady; p->uq_a = headx; p->uq_ph = 2; p->uq_t = sec * 2; say(p, L"the cat tree", 45); } }
        else if (p->uq_ph == 2) { p->uq_a = headx; p->uq_b = heady; if (t > sec * 5) { p->uq_ph = 3; p->uq_v = 4; p->uq_len = -2.0; } }
        else { p->uq_v -= g; p->uq_a += p->uq_len; p->uq_b += p->uq_v; if (p->uq_b <= 0) return 0; }
        if (p->uq_a < -85) return 0;
        return t < 8 * sec;
    }
    case UQ_CASTLE: case UQ_PARTNER: {                  /* both leap, on true parabolas, into each other's spots */
        Pet *o = &g_pets[p->uq_with];
        if (!o->alive || (o->uq != UQ_CASTLE && o->uq != UQ_PARTNER)) return 0;
        int wait = sec / 2, fly = sec;
        if (t <= wait) { p->frame = F_LAND; return 1; }
        double u = (t - wait) / (double)fly;
        if (t == wait + 1) p->uq_a = o->uq_x;
        if (u >= 1) { p->px = clampd(p->uq_a, l, r); p->hop = 0; p->frame = F_LAND; return t < wait + fly + sec / 4; }
        p->px = clampd(p->uq_x + (p->uq_a - p->uq_x) * u, l, r);
        p->hop = -4 * u * (1 - u) * (p->uq == UQ_CASTLE ? 150 : 80) * s;
        p->frame = XF_LEAP;
        return 1;
    }
    case UQ_TRAIN:
        p->frame = t < sec ? XF_ANIM(AN_POINT, 0) : F_WAVE0 + (t / 5) % 2;
        if (t == 2 * sec) say(p, L"Slussen! T-centralen!", 55);
        return t < 6 * sec;
    case UQ_RAM:                                        /* Singus: two sticks of RAM go into a little PC, which likes it */
        p->frame = t < 4 * sec ? XF_ANIM(AN_HOLD, t % (2 * sec) < sec ? 1 : 0) : t < 5 * sec ? F_STAND_BLINK : XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t == 2 * sec) say(p, L"not single", 40);
        if (t == 4 * sec) say(p, L"dual channel", 50);
        if (t > 5 * sec && t % 4 == 0) uq_bit(p, 8, 58 + rnd(-10, 10), 44, 0.1 * rnd(-12, 12), 0.1 * rnd(25, 50));
        return t < 6 * sec + sec / 2;
    case UQ_MILK:                                       /* a whole carton, in one go */
        p->frame = t < sec ? XF_ANIM(AN_HOLD, 1) : t < 4 * sec ? XF_ANIM(AN_SIP, (t / (sec / 3)) % 2) : XF_ANIM(AN_HOLD, 0);
        if (t > sec && t < 4 * sec && t % (sec / 2) == 0) uq_bit(p, 9, uq_hx(p, p->frame), uq_hy(p, p->frame), 0.1 * rnd(4, 14), 0.1 * rnd(0, 10));
        if (t == 4 * sec) say(p, L"got milk?", 55);
        return t < 6 * sec;
    case UQ_IPOD:                                       /* dances to the one song on it */
        p->frame = XF_ANIM(AN_CHEER, (t / (sec / 4)) % 2);
        p->hop = -fabs(sin(t * M_PI / (sec / 2.0))) * 9 * s;
        if (t % sec == 0) p->facing = -p->facing;
        if (t == 3 * sec) say(p, p->who == WHO_PINK ? L"10 HOUR VERSION 😂😂👌" : L"best song ever", 50);
        return t < 6 * sec;
    case UQ_FISH: {                                     /* casts into a little pool, waits, and reels something in. uq_a: what it is */
        if (t == 1) p->uq_a = rnd(0, 3);
        int bite = 3 * sec, up = bite + sec / 2, got = up + sec * 2 / 3;
        p->frame = t < sec / 3 ? XF_ANIM(AN_CHEER, 0) : t < up ? XF_ANIM(AN_HOLD, 0) : t < got ? XF_ANIM(AN_HOLD, 1) : XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t == bite) say(p, L"WAIT WAIT", 25);
        if (t == got) say(p, p->uq_a < 1 ? L"a boot. cool" : p->uq_a < 3 ? L"got one" : L"MYTHICAL???", 55);
        if (p->uq_a < 1 && t > got) p->frame = XF_ANIM(AN_SHRUG, 0);
        return t < got + 2 * sec;
    }
    case UQ_MINES: {                                    /* sits and clears a board; she is good at it. uq_ph: the board; uq_b: 1 = this one goes wrong */
        if (t == 1) { p->uq_ph = rnd(1, 9999); p->uq_b = rnd(0, 9) == 0; }
        int end = (int)(4.5 * sec);
        p->frame = t < end || p->uq_b < 1 ? F_SIT : F_SURPRISED;
        if (t == 2 * sec) say(p, p->who == WHO_SNOKUS ? L"that one is a 2 so.. mrow" : L"thats a 50/50. no its not", 50);
        if (t == end) say(p, p->who == WHO_SNOKUS ? (p->uq_b ? L"what?? meow" : L"nya!! all clear :3") : p->uq_b ? L"I MISCLICKED" : L"ez. new record", 55);
        return t < end + 2 * sec;
    }
    case UQ_PJSK: {                                     /* a song on the tablet; loses half the time, and then somebody gets the tablet */
        int end = 4 * sec;                              /* uq_ph: 0 playing, 1 won, 2 going after them, 3 tablet in the air, 4 done */
        if (t == 1 && !p->uq_ph) p->uq_with = -1;
        if (p->uq_ph == 0) {
            p->frame = XF_ANIM(AN_HOLD, (t / (sec / 5)) % 2);
            if (t < end) return 1;
            p->uq_t = 0;
            if (rnd(0, 1)) { p->uq_ph = 1; say(p, L"ALL PERFECT", 55); return 1; }
            p->uq_ph = 2; p->uq_with = pj_target(p); say(p, L"ONE GREAT???", 40); return 1;
        }
        if (p->uq_ph == 1) { p->frame = XF_ANIM(AN_CHEER, (t / 6) % 2); return t < 2 * sec; }
        return uq_throw(p, t, l, r, L"TAKE THIS", L"it was the tablet's fault", L"i need a new tablet");
    }
    case UQ_BOOK:                                       /* a quiet read; half the time somebody ends up with the book */
        if (t == 1 && !p->uq_ph) p->uq_with = -1;
        if (p->uq_ph == 0) {
            p->frame = XF_ANIM(AN_HOLD, 0);
            if (t == 2 * sec) { static const wchar_t *const rd[] = { L"Chapter seven. The enemy sleeps.", L"Page 212. As I predicted.", L"The author has clearly never led a siege." }; say(p, rd[rnd(0, 2)], 55); }
            if (t < 5 * sec) return 1;
            p->uq_t = 0; p->uq_with = rnd(0, 1) ? pj_target(p) : -1;
            if (p->uq_with < 0) { p->uq_ph = 1; say(p, L"Fascinating. I shall read it again.", 50); return 1; }
            p->uq_ph = 2; say(p, L"New strategy: throw the book at them.", 45); return 1;
        }
        if (p->uq_ph == 1) { p->frame = XF_ANIM(AN_HOLD, 0); return t < sec + sec / 2; }
        return uq_throw(p, t, l, r, L"REQUIRED READING!", L"A direct hit. Knowledge is power.", L"The floor is now better informed.");
    case UQ_BOOM:                                       /* focking exploding: swells with worry, goes bang, turns up again */
        if (t == 1) say(p, L"im focking exploding what the fock", 60);
        p->frame = t < 3 * sec ? XF_ANIM(AN_SHIVER, (t / (t < 2 * sec ? 3 : 1)) % 2) : F_STAND;
        if (t < 3 * sec && t % (t < 2 * sec ? 8 : 3) == 0) uq_bit(p, 10, rnd(-20, 20), rnd(60, 100), 0.1 * rnd(-8, 8), 0.1 * rnd(20, 45));
        if (t == 3 * sec) for (int i = 0; i < 14; i++) uq_bit(p, 11, rnd(-14, 14), 50 + rnd(-16, 24), 0.2 * rnd(-24, 24), 0.2 * rnd(8, 30));
        if (t == 5 * sec) say(p, L"...im good. what the fock", 55);
        return t < 6 * sec + sec / 2;
    case UQ_GOLD:                                       /* admires a bar of gold */
        p->frame = XF_ANIM(AN_HOLD, t < 2 * sec ? 0 : (t / sec) % 2);
        if (t % (sec / 3) == 0) uq_bit(p, 12, uq_hx(p, p->frame) + rnd(-12, 14), uq_hy(p, p->frame) + rnd(0, 18), 0, 0.1 * rnd(10, 22));
        if (t == 2 * sec) say(p, L"This is as Golden as Gold. It's peak.", 60);
        return t < 5 * sec;
    case UQ_SAW:                                        /* saws a plank in half, delighted */
        p->frame = XF_ANIM(AN_BROOM, (t / 4) % 2);
        if (t < 4 * sec && t % 2 == 0) uq_bit(p, 13 + (t % 4 == 0), 50 + rnd(-3, 3), 46, 0.2 * rnd(-14, 16), 0.2 * rnd(8, 24));
        if (t == 4 * sec) { p->uq_ph = 1; p->uq_a = 0; p->uq_v = 0; say(p, L"now there are two", 55); }
        if (p->uq_ph) { p->frame = F_STAND; p->uq_v += uq_grav(p); p->uq_a += p->uq_v; if (p->uq_a > 38) { p->uq_a = 38; p->uq_v = 0; } }
        return t < 6 * sec;
    case UQ_VOLLEY:                                     /* three full rounds from every cannon at once; the shells drop and roll */
        p->frame = t % sec < sec / 6 && t >= sec && t < 4 * sec ? F_SURPRISED : F_STAND;
        if (t >= sec && t < 4 * sec && t % sec == 0) { p->uq_ph++; for (int i = 0; i < 8; i++) { double a = (i + 0.5) * M_PI / 4; uq_bit(p, 18, uq_headx(p, F_STAND) + 44 * cos(a), uq_heady(p, F_STAND) + 44 * sin(a), 5.5 * cos(a), 5.5 * sin(a) + 1); } }
        if (t == 4 * sec + sec / 2) say(p, L"all 30 cannons work. hi", 55);
        return t < 6 * sec;
    case UQ_BOP: {                                      /* four beats a second: duck, up, duck on the other leg, up */
        int beat = t * 4 / sec, q = beat % 4; double u = fmod(t * 4.0 / sec, 1);
        p->frame = q < 2 ? XF_ANIM(AN_BOP, q) : XF_ANIM(AN_BOP2, q - 2);
        p->hop = q % 2 ? 0 : -4 * u * (1 - u) * 7 * s;
        if (FS(p)->rigid || !p->lay[4 + (p->facing > 0)][L_TORSO]) { p->angle = 0.2 * sin((t * 4.0 / sec) * M_PI / 2); p->hop *= 1.8; }      /* all in one piece: rocks from side to side */
        if (t == 4 * sec && p->who == WHO_CIRCUIT) say(p, L"lowkey kinda cold with it", 50);
        return t < 7 * sec; }
    case UQ_ROBUX:                                      /* digs through a box for robux. It is only ever bread. The coin lies behind him all along */
        p->frame = t < sec || t > 5 * sec ? F_STAND : XF_ANIM(AN_BROOM, (t / 5) % 2);
        if (t >= sec && t < 5 * sec && t % (sec / 3) == 0) uq_bit(p, 20, 44, 34, 0.1 * rnd(-16, 24), 0.1 * rnd(46, 62));
        if (t == 3 * sec) say(p, L"thats just bread", 40);
        if (t == 5 * sec + sec / 4) say(p, L"i cant find robux.", 60);
        return t < 7 * sec;
    case UQ_MANGOS:                                     /* juggles three mangos, more or less */
        p->frame = XF_ANIM(AN_HOLD, (t / 9) % 2);
        if (t == 3 * sec) { static const wchar_t *const w[] = { L"67 mangos", L"nah im locked in", L"bro i'm actually good at this", L"mango fried chips next" }; say(p, w[rnd(0, 3)], 50); }
        if (t == 6 * sec + 4) say(p, rnd(0, 1) ? L"my mango bro" : L"skill issue", 45);
        return t < 7 * sec;
    case UQ_MONSTER: return monster_step(p, t, l, r);
    case UQ_RED: return red_step(p, t);
    case UQ_ORACLE: {                                   /* questions circle round his head until he has the answer */
        static const wchar_t *const w[] = { L"The answer is 42! I checked!", L"Your sock is behind the washing machine!", L"It's a trapezoid!", L"Yes! But not on a Tuesday!", L"I know where it is! I'm not telling!" };
        p->frame = t < 4 * sec ? XF_ANIM(AN_THINK, (t / 16) % 2) : t < 5.5 * sec ? XF_ANIM(AN_POINT, 0) : F_STAND; p->hop = t > 4 * sec && t < 4.4 * sec ? -sin((t - 4 * sec) / (0.4 * sec) * M_PI) * 14 * p->s : 0;
        if (t == 4 * sec) say(p, w[rnd(0, 4)], 70);
        return t < 7 * sec; }
    case UQ_DOODLE:                                     /* draws somebody with a pencil. They wave. Then they fall apart */
        p->frame = t < 3.4 * sec ? XF_ANIM(AN_POINT, (t / 5) % 2) : t < 5.6 * sec ? F_WAVE0 + (t / 6) % 2 : F_SURPRISED;
        if (t == (int)(3.6 * sec)) say(p, rnd(0, 1) ? L"this is my friend green" : L"hi little guy", 50);
        if (t == (int)(5.8 * sec)) say(p, L"oh no", 45);
        return t < 7.4 * sec;
    case UQ_SHRED:                                      /* a guitar, far too loud, until a string goes */
        p->frame = t < 5 * sec ? XF_ANIM(AN_GUITAR, (t / 3) % 2) : t < 5.6 * sec ? F_SURPRISED : XF_ANIM(AN_SHRUG, (t / 8) % 2); p->hop = t > sec && t < 5 * sec ? -fabs(sin(t * 0.3)) * 7 * p->s : 0;
        if (t == 3 * sec) say(p, L"THIS is music", 45);
        if (t == (int)(5.4 * sec)) say(p, rnd(0, 1) ? L"what the fuck dude the string" : L"it was a bad guitar anyway", 60);
        return t < 7.4 * sec;
    case UQ_STORM:                                      /* her own thunderstorm */
        p->frame = t < sec ? F_STAND : XF_ANIM(AN_CHEER, (t / 12) % 2);
        if (t == (int)(2.6 * sec)) say(p, rnd(0, 1) ? L"HAHAHAHA" : L"There. Weather.", 50);
        if (t == (int)(5.6 * sec)) say(p, L"Now my hair is wet.", 50);
        return t < 7 * sec;
    case UQ_SITE:                                       /* types a website into the air, and publishes it */
        p->frame = t < 4 * sec ? XF_ANIM(AN_HOLD, (t / 3) % 2) : t < 5 * sec ? XF_ANIM(AN_POINT, 0) : XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t == 2 * sec) say(p, L"adding a button that does nothing", 45);
        if (t == 5 * sec) say(p, rnd(0, 1) ? L"published. 0 bugs. i didnt look" : L"its live lol", 60);
        return t < 7 * sec;
    case UQ_TOAST:                                      /* into the toaster, and out of it again */
        if (t < sec) p->frame = F_STAND;
        else if (t < 1.5 * sec) { double u = (t - sec) / (0.5 * sec); p->hop = -sin(u * M_PI) * 46 * p->s; p->frame = F_FALL0; }
        else if (t < 4.5 * sec) { p->frame = F_SIT; p->hop = 0; if (t % 5 == 0) p->hop = -1.5 * p->s; }
        else { double u = (t - 4.5 * sec) / (0.9 * sec); p->hop = u < 1 ? -4 * u * (1 - u) * 44 * p->s : 0; p->frame = u < 1 ? F_SURPRISED : F_STAND; }
        if (t == 3 * sec) say(p, L"its getting warm", 40);
        if (t == (int)(5.6 * sec)) say(p, rnd(0, 1) ? L"i am toast" : L"golden brown baby", 55);
        return t < 7.4 * sec;
    case UQ_GADGET:                                     /* a machine with a crank. It makes ducks */
        p->frame = t < 3.5 * sec ? XF_ANIM(AN_BROOM, (t / 5) % 2) : t < 4.5 * sec ? F_SURPRISED : XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t == 4 * sec) say(p, L"it makes ducks", 45);
        if (t == (int)(5.6 * sec)) say(p, rnd(0, 1) ? L"i do not know why it makes ducks" : L"Well i do say. A duck.", 60);
        return t < 7.6 * sec;
    case UQ_CANDLES:                                    /* lights five candles, one after another, and then something answers */
        p->frame = t < 3 * sec ? XF_ANIM(AN_POINT, 0) : t < 5.6 * sec ? XF_ANIM(AN_CHEER, (t / 9) % 2) : F_STAND;
        if (t == (int)(3.2 * sec)) say(p, L"RISE", 45);
        if (t == (int)(5.7 * sec)) say(p, rnd(0, 1) ? L"he only wanted to say hi" : L"wrong number", 55);
        return t < 7.4 * sec;
    case UQ_SAUCE:                                      /* a whole bottle of hot sauce. It takes a moment */
        p->frame = t < 2.2 * sec ? XF_ANIM(AN_SIP, (t / 9) % 2) : t < 3.2 * sec ? F_STAND : t < 5.4 * sec ? XF_ANIM(AN_SHIVER, (t / 2) % 2) : F_STAND; p->hop = t > 3.2 * sec && t < 5.4 * sec ? -fabs(sin(t * 0.5)) * 6 * p->s : 0;
        if (t == (int)(2.4 * sec)) say(p, L"thats not even", 25);
        if (t == (int)(3.3 * sec)) say(p, L"HOT HOT HOT", 50);
        if (t == (int)(5.8 * sec)) say(p, rnd(0, 1) ? L"i regret nothing" : L"7 out of 10", 55);
        return t < 7.4 * sec;
    case UQ_TANTRUM:                                    /* everything sucks. Then there is a donut */
        p->frame = t < 3.2 * sec ? XF_ANIM(AN_MARCH, (t / 3) % 2) : t < 4 * sec ? F_SURPRISED : XF_ANIM(AN_SIP, (t / 11) % 2); p->hop = t < 3.2 * sec ? -fabs(sin(t * 0.55)) * 10 * p->s : 0;
        if (t < 3.2 * sec && t % 6 == 0) uq_bit(p, 30, rnd(-30, 30), 4, 0.1 * rnd(-26, 26), 0.1 * rnd(14, 34));
        if (t == (int)(3.4 * sec)) say(p, L"oh a donut", 40);
        if (t == (int)(5.8 * sec)) say(p, L"homer simpson", 60);
        return t < 7.6 * sec;
    case UQ_SQUIRT:                                     /* shakes a bottle of ketchup, squirts a puddle on the floor and lies about it */
        p->frame = t < 2 * sec ? XF_ANIM(AN_HOLD, (t / 4) % 2) : t < 5 * sec ? XF_ANIM(AN_POINT, 0) : t < 7 * sec ? F_SURPRISED : XF_ANIM(AN_SHRUG, 0);
        if (t == 2 * sec) say(p, L"SQUIRT", 35);
        if (t == 5 * sec) say(p, rnd(0, 1) ? L"OH NO. SOMEBODY CALL A DOCTOR" : L"ITS BLOOD!! ...", 50);
        if (t == 7 * sec) say(p, rnd(0, 1) ? L"its ketchup. relax lol" : L"got you. suree i did", 55);
        return t < 9 * sec;
    case UQ_PETALS: {                                   /* a cookie, then Crescent Rose, two swings, and then she is a cloud of petals at the other end */
        int a = 2 * sec, b = 6 * sec, e = (int)(6.9 * sec), k = t - (int)(3.4 * sec);
        if (t < a) p->frame = t < sec / 2 ? XF_ANIM(AN_HOLD, 0) : XF_ANIM(AN_SIP, (t / 5) % 2);
        else if (t < b) p->frame = k < 0 ? XF_ANIM(AN_CHEER, 0) : k < 0.9 * sec ? (k % 12 < 6 ? XF_ANIM(AN_POINT, 0) : F_WAVE0) : XF_ANIM(AN_HOLD, 0);
        else if (t < e) {
            if (t == b) { p->uq_x = p->px; p->facing = p->px - l > r - p->px ? -1 : 1; p->uq_len = (int)clampd(p->px + p->facing * 420 * s, l, r); say(p, L"PETAL BURST!", 30); }
            double u = clampd((t - b) / (0.8 * sec), 0, 1); u = u * u * (3 - 2 * u); p->px = p->uq_x + (p->uq_len - p->uq_x) * u; p->hop = -26 * s * sin(M_PI * u); p->alpha = 255; p->frame = XF_LEAP; p->gen++;
        } else { p->hop = 0; p->frame = XF_ANIM(AN_CHEER, (t / 6) % 2); }
        if (t == sec / 3) say(p, rnd(0, 1) ? L"cookie!" : L"just one. okay, two", 40);
        if (t == a + sec / 4) say(p, rnd(0, 1) ? L"this is my sweetheart. Crescent Rose!" : L"it's also a gun!", 55);
        if (t == e + sec / 6) say(p, rnd(0, 1) ? L"ta-da!" : L"petals everywhere. sorry", 45);
        return t < 8.3 * sec; }
    case UQ_OBBY: {                                     /* an obby, a hard total one: the blocks come to him, he jumps from one to the next */
        int J = (int)(0.62 * sec), a = (int)(0.7 * sec), i = t < a ? -1 : (t - a) / J; double u = t < a ? 0 : (t - a) % J / (double)J;
        if (t == 1) { p->uq_v = rnd(0, 99) < 60 ? 1 : 2; p->uq_len = rnd(0, 40); }
        if (p->uq_v > 1 && i == OB_N - 3 && u > 0.55) { static const wchar_t *const F[] = { L"NYAAA", L"that jump is EVIL", L"i was at the TOP" }; double y = p->hop; p->hop = 0; p->py += y; say(p, F[rnd(0, 2)], 50); pet_knock(p, p->facing * 120 * s, -120 * s, 0); return 0; }
        if (i >= OB_N) { p->hop = 0; p->frame = XF_ANIM(AN_CHEER, (t / 5) % 2); if (i == OB_N && t - a - OB_N * J < 1) { static const wchar_t *const W[] = { L"beat it :3 nya", L"ht15 done. mrow", L"only took 1 try hehe" }; say(p, W[rnd(0, 2)], 65); } return t < a + OB_N * J + 2 * sec; }
        p->hop = -ob_height(p, t) * s; p->frame = i < 0 ? XF_ANIM(AN_CHEER, 0) : u < 0.14 ? F_LAND : u < 0.6 ? XF_LEAP : F_FALL0;
        if (i == OB_N / 2 && u < 1.0 / J) say(p, rnd(0, 1) ? L"mrow mrow mrow" : L"wraparound :3", 30);
        return 1; }
    case UQ_SPLASH: {                                   /* a sip from a tall glass, a few words, and the rest goes over whoever stands in front */
        int a = 2 * sec, b = (int)(5.2 * sec), hit = b + (int)(0.42 * sec);
        p->frame = t < a ? (t < sec / 2 || t > a - sec / 3 ? XF_ANIM(AN_HOLD, 0) : XF_ANIM(AN_SIP, (t / 6) % 2)) : t < b ? XF_ANIM(AN_POINT, 0) : t < b + 0.7 * sec ? XF_ANIM(AN_PUNCH, 0) : t < 7.4 * sec ? XF_ANIM(AN_SHRUG, 0) : XF_ANIM(AN_HOLD, 0);
        if (t == a) say(p, L"You are THIRSTY and NOT in the way that needs WATER!", 100);
        if (t == hit) for (int i = 0; i < WHO_COUNT; i++) {
            Pet *o = &g_pets[i]; double dx = (o->px - p->px) * p->facing; if (o == p || !o->alive || o->dead || o->rb_on || o->pressed || o->dragging || on_task(o) || !sc_free(o) || o->plat != p->plat || o->plat_bot != p->plat_bot || dx < 0 || dx > 150 * s) continue;
            pet_knock(o, p->facing * 330 * o->s, -260 * o->s, o->plat); say(o, rnd(0, 1) ? L"HEY I'M ALL WET" : L"cold cold COLD", 45); break; }
        if (t == b + sec) say(p, rnd(0, 1) ? L"There. Now you have both." : L"You are WELCOME.", 55);
        return t < 8.4 * sec; }
    case UQ_BURN: {                                     /* a mango: away with it. Then a computer mouse and a match, and it burns down to a black crumb */
        int a = (int)(1.5 * sec), b = (int)(2.3 * sec), d = (int)(3.6 * sec), e = (int)(6.8 * sec);
        p->frame = t < a ? XF_ANIM(AN_HOLD, (t / 6) % 2) : t < b ? XF_ANIM(AN_PUNCH, (t / 4) % 2) : t < e ? XF_ANIM(AN_HOLD, (t / 7) % 2) : XF_ANIM(AN_CHEER, (t / 5) % 2);
        if (t == sec / 4) say(p, L"is that.. a MANGO", 40);
        if (t == a) for (int i = 0; i < 4; i++) uq_bit(p, 8, 30, 50, 0.3 * rnd(6, 18), 0.3 * rnd(4, 12));
        if (t == b) say(p, L"i hate ur mangos im gonna burn your mouse now 🤑🤑🤑🤑🤑🤑", 95);
        if (t > d && t < e && t % 6 == 0) uq_bit(p, 8, 24 + rnd(-6, 6), 62 + rnd(0, 8), 0.3 * rnd(-3, 3), 0.3 * rnd(5, 12));
        if (t == e) say(p, L"🤑🤑🤑", 60);
        return t < 8.8 * sec; }
    case UQ_SCAN: {                                     /* what the helmet can do: the antennae light up and it looks through whoever is closest. Without it: washes a paw, like a cat */
        if (p->who == WHO_CEN && p->set == SET_CENB) {
            p->frame = t < 3.4 * sec ? XF_ANIM(AN_SIP, (t / 9) % 2) : F_STAND; if (t == sec) say(p, L"*licks paw*", 45); if (t == (int)(3.4 * sec)) { static const wchar_t *const W[] = { L"What? It had dust on it.", L"Bleh. Fur.", L"You saw nothing." }; say(p, W[rnd(0, 2)], 60); }
            return t < 5 * sec; }
        if (!p->uq_ph) { p->uq_ph = 1; Pet *b = NULL; for (int i = 0; i < WHO_COUNT; i++) { Pet *o = &g_pets[i]; if (o == p || !o->alive || o->st == ST_BYE || o->plat != p->plat || o->plat_bot != p->plat_bot || fabs(o->px - p->px) > 420 * s) continue; if (!b || o->who == WHO_CICI || (b->who != WHO_CICI && fabs(o->px - p->px) < fabs(b->px - p->px))) b = o; }
            p->uq_a = b ? b->who : -1; if (b) p->facing = b->px < p->px ? -1 : 1; }
        int e = (int)(3.8 * sec), w = (int)p->uq_a; Pet *o = w >= 0 && w < WHO_COUNT && g_pets[w].alive ? &g_pets[w] : NULL; p->frame = t < 0.8 * sec ? XF_ANIM(AN_THINK, 0) : F_STAND;
        if (t == e) {
            wchar_t b[160]; static const wchar_t *const W[] = { L"%ls: 100%% %ls. Huh.", L"Hm. %ls has bones. Good.", L"%ls: battery at 12%%. Go sleep.", L"Uuhh.. %ls comes up as \"unknown\".", L"%ls: mostly harmless.", L"%ls: no antennae. Sad." }, *const C[] = { L"Cici: 100% cat. Meow!", L"Cici detected. Good.", L"Cici: cute. ...The helmet said that.", L"Cici: happy. Hm. Me too." }, *const N[] = { L"Nobody here. Scanned a wall.", L"Results: air.", L"Hm. Just dust." };
            int k = rnd(0, 5); if (!o) say(p, N[rnd(0, 2)], 70); else if (o->who == WHO_CICI && p->who == WHO_CEN) { say(p, C[rnd(0, 3)], 80); if (sc_free(o) && !o->uq) { static const wchar_t *const A[] = { L"did you just scan me", L"meow :3", L"what does it say" }; say(o, A[rnd(0, 2)], 70); } } else { swprintf(b, 160, W[k], CHARS[o->who].name, CHARS[o->who].name); say(p, b, 80); }
        }
        return t < e + 2.4 * sec; }
    case UQ_SLASH: {                                    /* a sword of big pixels: he cuts the air apart until the sparks cry for mercy. Whoever stands there flies */
        int a = (int)(1.4 * sec), sw = (int)(0.5 * sec), e = a + 6 * sw, k = t - a;
        p->frame = t < a ? XF_ANIM(AN_CHEER, 0) : t < e ? (k % sw < sw * 0.4 ? F_WAVE0 : XF_ANIM(AN_POINT, 0)) : t < e + 1.6 * sec ? XF_ANIM(AN_CHEER, (t / 5) % 2) : F_STAND;
        if (t >= a && t < e && k % sw == (int)(0.5 * sw)) for (int i = 0, n = 0; i < WHO_COUNT; i++) {
            Pet *o = &g_pets[i]; double dx = (o->px - p->px) * p->facing; if (o == p || !o->alive || o->dead || o->rb_on || o->pressed || o->dragging || on_task(o) || !sc_free(o) || o->plat != p->plat || o->plat_bot != p->plat_bot || dx < -20 * s || dx > 105 * s) continue;
            pet_knock(o, p->facing * (480 + 80 * n++) * o->s, -460 * o->s, o->plat);
        }
        if (t == a) say(p, p->who == WHO_CRAZED ? L"i will cut you apart until the very sparks cry for mercy" : L"take that, air!", 80);
        if (t == e + sec / 4) { static const wchar_t *const W[] = { L"hear that? mercy. good sparks", L"sa is four slashes. i did six. thats sussy", L"the air had it coming buddeh" }; say(p, p->who == WHO_CRAZED ? W[rnd(0, 2)] : L"and stay cut!", 60); }
        return t < e + 2.6 * sec; }
    case UQ_DOUGH: {                                    /* kneads a lump of dough, his eye bakes it, and out comes a baguette: three swings at whoever stands there, then a bite */
        int a = (int)(2.4 * sec), b = (int)(3.4 * sec), d = (int)(4.6 * sec), e = (int)(6.7 * sec), k = t - d, sw = (int)(0.7 * sec);
        p->frame = t < a ? XF_ANIM(AN_HOLD, (t / 5) % 2) : t < b ? F_SURPRISED : t < d ? XF_ANIM(AN_CHEER, 0) : t < e ? (k % sw < sw * 0.4 ? F_WAVE0 : XF_ANIM(AN_POINT, 0)) : t < 8.2 * sec ? XF_ANIM(AN_SIP, (t / 5) % 2) : XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t < a && t % 9 == 5) uq_bit(p, 8, 24 + rnd(-4, 4), 48, 0.3 * rnd(-6, 6), 0.3 * rnd(4, 10));
        if (t == b) for (int i = 0; i < 6; i++) uq_bit(p, 8, 24, 60, 0.3 * rnd(-12, 12), 0.3 * rnd(5, 16));
        if (t >= d && t < e && k % sw == (int)(0.5 * sw)) for (int i = 0, n = 0; i < WHO_COUNT; i++) {
            Pet *o = &g_pets[i]; double dx = (o->px - p->px) * p->facing; if (o == p || !o->alive || o->dead || o->rb_on || o->pressed || o->dragging || on_task(o) || !sc_free(o) || o->plat != p->plat || o->plat_bot != p->plat_bot || dx < -20 * s || dx > 105 * s) continue;
            pet_knock(o, p->facing * (520 + 80 * n++) * o->s, -430 * o->s, o->plat); uq_bit(p, 8, clampd(dx / s, 0, 80), 60, 0.3 * rnd(-9, 9), 0.3 * rnd(5, 12));
        }
        if (t == sec / 3) say(p, rnd(0, 1) ? L"Knead for speed!" : L"First, the dough.", 45);
        if (t == b) say(p, L"You baguetter get bready, because I am freshly baked!", 70);
        if (t == d + sw * 2) say(p, L"This was your last CHIVES!", 50);
        if (t == (int)(8.2 * sec)) say(p, L"Dough ho ho!", 50);
        return t < 9.6 * sec; }
    case UQ_SHRIMP: {                                   /* a bucket of shrimps: throws them up one after another and catches them with the mouth. The last one is too high */
        int k = (t - 2 * sec) / (int)(1.3 * sec), q = (t - 2 * sec) % (int)(1.3 * sec);
        p->frame = t < 2 * sec ? XF_ANIM(AN_HOLD, 0) : k > 4 ? (t < 10.5 * sec ? XF_ANIM(AN_CHEER, (t / 6) % 2) : XF_ANIM(AN_SHRUG, 0)) : q < 0.3 * sec ? F_WAVE0 : q < 0.85 * sec ? F_STAND : k < 4 ? XF_ANIM(AN_SIP, (t / 4) % 2) : F_SURPRISED;
        if (t == sec / 2) say(p, rnd(0, 1) ? L"i need shrimps" : L"shrimps. ok yes", 45);
        if (k == 1 && q == sec) say(p, rnd(0, 1) ? L"Yea" : L"good shrimp", 35);
        if (k == 4 && q == (int)(0.9 * sec)) { say(p, L"uhh", 30); }
        if (t == (int)(9 * sec)) say(p, rnd(0, 1) ? L"Ok yes. all gone" : L"Okai. more shrimps please", 55);
        return t < 11.5 * sec; }
    case UQ_SUNDAE:                                     /* piles up an ice cream sundae, eats it, then waves bones out of the floor */
        p->frame = t < 3 * sec ? XF_ANIM(AN_HOLD, (t / 9) % 2) : t < 5 * sec ? XF_ANIM(AN_SIP, (t / 8) % 2) : t < 8 * sec ? XF_ANIM(AN_CHEER, (t / 7) % 2) : XF_ANIM(AN_SHRUG, 0);
        if (t == (int)(2.4 * sec)) say(p, L"with a cherry on it", 45);
        if (t == 5 * sec) say(p, rnd(0, 1) ? L"brain freeze. wait. no brain" : L"ARE WE FEELING SUNDACIOUS?", 60);
        if (t == 8 * sec) say(p, rnd(0, 1) ? L"heh. sundacious" : L"loco, right?", 45);
        return t < 9 * sec;
    case UQ_KAO: {                                       /* sits down with the plush bunny and goes through all the faces */
        p->frame = t < 7 * sec ? F_SIT : t < 8 * sec ? F_WAVE0 + (t / 5) % 2 : F_PET0 + (t / 9) % 2;
        if (t && t < 8 * sec && t % (sec * 3 / 4) == 0) set_look(p, p->set == SET_RUDOLPH ? SET_RUDOLPHB : SET_RUDOLPH);
        if (t == 2 * sec) { static const wchar_t *const w[] = { L"this 1 is my happy one", L"umm this 1 is guud 2", L"look bunny look", L"i have so many hihihi" }; say(p, w[rnd(0, 3)], 60); }
        if (t == 5 * sec) {
            Pet *o = &g_pets[WHO_SINGUS]; int near_ = o->alive && !o->dead && fabs(o->px - p->px) < 420 * p->s && fabs(o->py - p->py) < 60 * p->s && !on_task(o);
            if (near_) { say(p, L"this 1 is 4 singus", 60); if (o->st == ST_STAND && !o->uq) o->facing = p->px < o->px ? -1 : 1; } else say(p, L"which 1 is ur favorite", 60);
            p->uq_ph = near_;
        }
        if (t == 7 * sec && p->uq_ph) say(&g_pets[WHO_SINGUS], rnd(0, 1) ? L"ok. thats cute" : L"-_- (blushing)", 60);
        if (t == 8 * sec) say(p, L"mwamwamwa ^w^", 50);
        return t < 9 * sec + sec / 2; }
    case UQ_SONG: {                                      /* sits down with the laptop, then gets up and sings it: whoever stands around bops along */
        if (t < 5 * sec) p->frame = F_SIT;
        else if (t < 9 * sec) { p->frame = XF_ANIM(AN_HOLD, (t / 9) % 2); p->hop = -fabs(sin((t - 5 * sec) * M_PI * 2 / sec)) * 5 * s; }
        else p->frame = F_WAVE0 + (t / 5) % 2;
        if (t == 2 * sec) { static const wchar_t *const w[] = { L"this beat is tuff", L"dont interrupt the creative flow", L"typing lyrics on my laptop", L"song about to be ez" }; say(p, w[rnd(0, 3)], 60); }
        if (t == 5 * sec) {
            static const wchar_t *const w[] = { L"yaaams, dont touch my yaaams", L"plaaay my gaaame, broooo", L"creeeedits, theyre so tuuuuff" }; say(p, w[rnd(0, 2)], 90);
            for (int i = 0, k = 0; i < WHO_COUNT && k < 3; i++) { Pet *o = &g_pets[i]; if (o != p && o->alive && !o->dead && fabs(o->px - p->px) < 280 * p->s && fabs(o->py - p->py) < 60 * p->s && !on_task(o) && start_bop(o)) k++; }
        }
        if (t == 9 * sec) say(p, rnd(0, 1) ? L"bro this chorus is fire" : L"10 out of 10. by me", 60);
        return t < 10 * sec + sec / 2; }
    case UQ_RAVE:                                       /* decks first, then the drop: glow sticks, lights, and whoever stands around has to dance */
        if (t < 3 * sec) p->frame = t < sec / 2 ? F_STAND : XF_ANIM(AN_HOLD, (t / 4) % 2);
        else if (t < 7.4 * sec) { double b = (t - 3 * sec) * M_PI * 170 / 60 / sec; p->frame = XF_ANIM(AN_CHEER, (int)(b / M_PI) % 2); p->hop = -fabs(sin(b)) * 11 * p->s; }
        else p->frame = F_WAVE0 + (t / 5) % 2;
        if (t == (int)(1.8 * sec)) say(p, L"here it comes", 35);
        if (t == 3 * sec) {
            say(p, rnd(0, 1) ? L"NANANANANANANA" : L"HANDS UP", 60);
            for (int i = 0, k = 0; i < WHO_COUNT && k < 4; i++) { Pet *o = &g_pets[i]; if (o != p && o->alive && !o->dead && fabs(o->px - p->px) < 330 * p->s && fabs(o->py - p->py) < 60 * p->s && !on_task(o) && start_bop(o)) k++; }
        }
        if (t == (int)(7.5 * sec)) say(p, rnd(0, 1) ? L"ty guys ur the best" : L"ok water then AGAIN", 60);
        return t < 9 * sec;
    case UQ_LISTEN:                                     /* gives a song a fair chance, about three seconds of it, and then the speaker has to go */
        if (t == 1) p->uq_ph = 0;
        if (t < 3 * sec) { p->frame = t < sec ? F_STAND : XF_ANIM(AN_THINK, (t / 12) % 2); return 1; }
        if (t == 3 * sec) say(p, horrible(), 75);
        if (t < 4.4 * sec) { p->frame = XF_ANIM(AN_SHRUG, (t / 8) % 2); return 1; }
        if (t < 5 * sec) { p->frame = XF_ANIM(AN_KICK, t < 4.6 * sec ? 0 : 1); return 1; }
        if (t == (int)(5.6 * sec)) say(p, rnd(0, 1) ? L"much better" : L"now THAT is a good sound", 50);
        p->frame = F_STAND; return t < 7.4 * sec;
    case UQ_JUMPS: return jumps_step(p, t, l, r);
    case UQ_SWIRL:                                      /* spins up a rainbow swirl in his hand, and somebody gets it */
        if (t == 1 && !p->uq_ph) p->uq_with = -1;
        if (p->uq_ph == 0) {
            p->frame = XF_ANIM(AN_HOLD, 0);
            if (t < 2 * sec) return 1;
            p->uq_t = 0; p->uq_ph = 2; p->uq_with = pj_target(p); return 1;
        }
        return uq_throw(p, t, l, r, L"SWIRL", L"absolute garbage masterpiece", L"it's rendering, give it a sec");
    case UQ_PRESS: {                                    /* presses itself three times: nothing, confetti, cheese */
        int k = t / (2 * sec), q = t % (2 * sec); double top = uq_heady(p, F_STAND) + 4, hx = uq_headx(p, F_STAND);
        p->frame = k > 2 ? F_STAND : q < sec / 2 ? F_WAVE0 : q < sec ? F_LAND : k ? F_SURPRISED : F_STAND;
        if (k == 1 && q == sec / 2) for (int i = 0; i < UQ_BITS; i++) uq_bit(p, 21 + i % 3, hx, top, 0.1 * rnd(-34, 34), 0.1 * rnd(20, 52));
        if (k == 2 && q == sec / 2) uq_bit(p, 24, 40, 150, 0, 0);
        if (k < 3 && q == sec) say(p, k == 0 ? L"nothing. hm" : k == 1 ? L"i did that??" : L"Is that the last cheese?", 50);
        return t < 7 * sec; }
    case UQ_SOULS: {                                    /* little ghosts come up out of the floor, and he breathes them in */
        double mx = uq_headx(p, F_STAND), my = uq_heady(p, F_STAND) - 11;
        if (t < 4 * sec && t % (sec / 2) == 0) uq_bit(p, 19, (t / (sec / 2)) & 1 ? rnd(38, 62) : rnd(-62, -38), 6, 0, 0);
        int eating = 0;
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind == 19) {
            UqBit *b = &p->bit[i]; double dx = mx - b->x, dy = my - b->y, d = hypot(dx, dy), v = fmin(0.8 + 34 / (d + 6), 3.2);
            if (d < 5) { b->kind = 0; p->uq_ph++; continue; }
            b->vx = dx / d * v + (d > 24 ? 0.7 * sin(t * 0.3 + i * 2) : 0); b->vy = dy / d * v + (b->y < 60 ? 0.6 : 0);       /* (up first, then to the mouth) */
            b->x += b->vx; b->y += b->vy; if (d < 40) eating = 1;
        }
        p->frame = eating ? F_SURPRISED : t > 5 * sec ? XF_ANIM(AN_CHEER, (t / 5) % 2) : F_STAND;
        if (t == 5 * sec) say(p, L"yum. tasted like candy corn", 60);
        return t < 6 * sec + sec / 2; }
    case UQ_TV:                                         /* sits down in front of a little telly and laughs at it */
        p->frame = (t / 3) % 28 == 0 ? F_SIT_BLINK : F_SIT;
        if (t == 3 * sec) say(p, L"HAHAHA 💀💀", 45);
        if (t == 5 * sec + sec / 2) say(p, L"ok next episode ✌️", 50);
        return t < 7 * sec;
    case UQ_BOGO:                                       /* shuffles the bars, looks, shuffles again. It is never sorted */
        p->frame = t < 5 * sec ? XF_ANIM(AN_POINT, 0) : F_STAND;
        if (t % (sec / 3) == 0 && t < 5 * sec) p->uq_ph++;
        if (t == 5 * sec) say(p, L"still not sorted. you know what happens", 65);
        return t < 7 * sec;
    case UQ_ICE:                                        /* frost climbs up, a solid block, it rattles and bursts */
        p->frame = t < sec ? XF_ANIM(AN_SHIVER, (t / 3) % 2) : t < 4 * sec ? F_STAND : XF_ANIM(AN_CHEER, (t / 5) % 2);
        if (t < sec && t % 3 == 0) uq_bit(p, 16, rnd(-34, 34), 120, 0, 0);
        if (t == 4 * sec) { for (int i = 0; i < UQ_BITS; i++) { p->bit[i].kind = 0; uq_bit(p, 17, rnd(-26, 26), rnd(10, 100), 0.2 * rnd(-24, 24), 0.2 * rnd(4, 30)); } say(p, L"boom. my final verdict is cold", 60); }
        return t < 6 * sec;
    case UQ_CHEESE:                                     /* sniffs at a wedge of cheese, then eats it bite by bite */
        p->frame = t < sec ? XF_ANIM(AN_HOLD, 0) : p->uq_ph >= 5 ? F_STAND : XF_ANIM(AN_SIP, (t / (sec / 3)) % 2);
        if (t > sec && t % (sec * 3 / 4) == 0 && p->uq_ph < 5) { p->uq_ph++; for (int i = 0; i < 3; i++) uq_bit(p, 15, uq_hx(p, p->frame), uq_hy(p, p->frame), 0.2 * rnd(-6, 8), 0.2 * rnd(0, 8)); if (p->uq_ph == 5) say(p, L"cheese was fire ngl 😭", 55); }
        return t < 6 * sec;
    case UQ_COCO:                                       /* juggles three coconuts; then one lands on the other coconut */
        p->frame = XF_ANIM(AN_HOLD, (t / (sec / 5)) % 2);
        if (t == 2 * sec) say(p, L"I like coconuts", 45);
        if (t == 5 * sec) { p->uq_ph = 1; p->uq_a = uq_heady(p, F_STAND) + uq_headr(p) + 4; p->uq_v = 3.2; p->uq_len = 0; say(p, L"Tok", 40); }
        if (p->uq_ph) { p->frame = F_STAND_BLINK; p->uq_v -= uq_grav(p); p->uq_a += p->uq_v; p->uq_len += 1.1; if (p->uq_a < 7) { p->uq_a = 7; p->uq_v = -p->uq_v * 0.4; if (p->uq_v < 1) p->uq_v = 0; } }
        return t < 6 * sec + sec / 2;
    }
    return 0;
}

/* a pink shrimp, curled up, turned by a */
static void uq_shrimp(Pic *c, double x, double y, double a, double k)
{
    for (int pass = 0; pass < 2; pass++) {
        double g = pass ? 0 : 1.2;
        for (int i = 0; i < 6; i++) { double b = a + i * 0.62, r = 4.4 * k; pic_blob(c, x + cos(b) * r, y + sin(b) * r, x + cos(b) * r, y + sin(b) * r, (2.7 - i * 0.26) * k + g, pass ? i & 1 ? 0xffffc2a8u : 0xffff8f73u : INK); }
        double e = a + 3.8, ex = x + cos(e) * 5 * k, ey = y + sin(e) * 5 * k; pic_blob(c, ex, ey, ex + cos(e + 1.2) * 3 * k, ey + sin(e + 1.2) * 3 * k, 1 * k + g, pass ? 0xffe8604au : INK);
    }
    pic_blob(c, x + cos(a - 0.1) * 5 * k, y + sin(a - 0.1) * 5 * k, x + cos(a - 0.1) * 5 * k, y + sin(a - 0.1) * 5 * k, 0.7 * k, INK);
}
static void uq_draw(Pet *p, uint32_t *buf, int fr)
{
    Pic c = { buf, p->fw + p->pad[0] + p->pad[2], p->fh + p->pad[1] + p->pad[3], p->s, p->fw * 0.5 + p->pad[0], CV_GROUND * p->s + p->pad[1], p->facing };
    int t = p->uq_t, sec = TPS;
    if (p->uq >= GX_HIGHFIVE) { ga_draw(p, buf); return; }
    double hx = uq_hx(p, fr), hy = uq_hy(p, fr), ex = uq_headx(p, fr), ey = uq_heady(p, fr), er = uq_headr(p);
    switch (p->uq) {
#ifdef CW_MODS
    case UQ_MOD: mod_drawn(p, &c); break;
#endif
    case UQ_SOFA: sofa_draw(p, &c); break;
    case UQ_ZAP: zap_draw(p, &c, fr); break;
    case UQ_BONES: case UQ_GASTER: sunds_draw(p, &c, fr); break;
    case UQ_ZANDRO:                                     /* green light shooting out of him */
        if (t > TPS / 2 && t < 2.4 * TPS) for (int i = 0; i < 10; i++) { double a = i * 0.628 + t * 0.03, r = 46 + 5 * ((t / 2 + i * 3) % 4); pic_line(&c, r * cos(a), 78 + r * 1.1 * sin(a), (r + 9) * cos(a), 78 + (r + 9) * 1.1 * sin(a), 1.4, p->who == WHO_GURT ? 0xffe02838u : 0xff6fd038u); }
        break;
    case UQ_KILL: kill_draw(p, &c, fr); break;
    case UQ_MONSTER: monster_draw(p, &c); break;
    case UQ_WINGS: {
        wings_draw(buf, c.w, c.h, p->s, c.ox, c.oy);
        break; }
    case UQ_ROTOR:
        if (p->uq_t > TPS) for (int i = 0; i < 3; i++) {      /* the whoosh of the blades */
            double q = p->uq_t * 0.9 + i * 2.1, py = 0, px = 0;
            for (int k = 0; k <= 5; k++) { double an = q + k * 0.22, x = 92 * cos(an), y = 132 + 12 * sin(an); if (k) pic_blob(&c, px, py, x, y, 1.2, 0xffe8f4ffu); px = x; py = y; }
        }
        break;
    case UQ_REWIND:
        if (p->uq_ph) { double y = fmin(ey + er + 16, 145); pic_disc(&c, ex, y, 11, 0xfff2efe6u);
            pic_line(&c, ex, y, ex + 8 * sin(-p->uq_a * p->facing), y + 8 * cos(p->uq_a), 0.8, 0xffd0303au); pic_line(&c, ex, y, ex, y + 5, 0.8, INK); pic_text(&c, ex - 24, y, "<<", 2.4, 0xff58c8ffu); }
        break;
    case UQ_FAST:
        pic_text(&c, 0, ey + er + 14, ">>", 3.2, 0xffffd23cu);
        for (int i = 0; i < 3; i++) pic_line(&c, -30 - 6 * i, 30 + 26 * i, -58 - 8 * ((t + i) % 3), 30 + 26 * i, 1, 0xffdfe8ffu);
        break;
    case UQ_SWEEP: { double tx = hx + 24, ty = 12;
        pic_line(&c, hx - 8, hy + 16, tx, ty, 1.8, 0xff9a6a38u);
        for (int i = -2; i <= 3; i++) pic_line(&c, tx, ty, tx + i * 4, 1.5, 1.2, 0xffd9b256u);
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) pic_disc(&c, p->bit[i].x, p->bit[i].y, 2.2, 0xffb9ab97u);
        break; }
    case UQ_YOYO: { double bx = hx + sin(p->uq_a) * p->uq_len, by = hy - cos(p->uq_a) * p->uq_len;
        pic_blob(&c, hx, hy, bx, by, 0.6, 0xffe8e8f0u); pic_disc(&c, bx, by, 6, 0xffe0344au); pic_disc(&c, bx, by, 1.8, 0xfff4f4f4u);
        break; }
    case UQ_CAN:
        if (!p->uq_ph) { pic_box(&c, hx - 4, hy - 6, 9, 17, 0xfff0f0f0u); pic_text(&c, hx + 0.5, hy + 3, "M", 1.3, 0xff303038u); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind == 2) { double a = p->bit[i].x * 0.25; pic_line(&c, p->bit[i].x - 6 * cos(a), p->bit[i].y - 6 * sin(a), p->bit[i].x + 6 * cos(a), p->bit[i].y + 6 * sin(a), 3.5, 0xfff0f0f0u); }
        break;
    case UQ_MIRROR:
        if (t < 2 * sec) { pic_line(&c, hx, hy - 3, hx + 3, hy + 8, 1.5, 0xffc9a2e8u); pic_disc(&c, hx + 6, hy + 17, 9, 0xffc9a2e8u); pic_disc(&c, hx + 6, hy + 17, 6, 0xffd8f4ffu); pic_blob(&c, hx + 3, hy + 19, hx + 6, hy + 21, 1, 0xffffffffu); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) { UqBit *b = &p->bit[i]; pic_blob(&c, b->x - 4, b->y, b->x + 4, b->y, 0.8, 0xfffff2a0u); pic_blob(&c, b->x, b->y - 4, b->x, b->y + 4, 0.8, 0xfffff2a0u); }
        break;
    case UQ_BOX: { double top = ey + er + 8, y = p->uq_len, x = t > 3 * sec ? -(t - 3 * sec) * 1.6 : 0;
        if (t < 3 * sec && t > sec) top = ey + er - 4;                       /* she ducks: the box goes right down */
        double w = 66, h = top < 96 ? top : 96;
        double base = y;
        pic_box(&c, x - w / 2, base, w, h, 0xffc08a50u); pic_fill(&c, x - w / 2, base + h - 8, w, 3, 0xff9a6a38u); pic_fill(&c, x - 4, base + h - 26, 8, 26, 0xffd8b684u);
        if (t > sec && t < 3 * sec) { pic_box(&c, x - 17, base + h * 0.5, 34, 11, INK); if ((t / (sec / 3)) % 5) { pic_disc(&c, x - 7, base + h * 0.5 + 5.5, 2.6, 0xffffe070u); pic_disc(&c, x + 7, base + h * 0.5 + 5.5, 2.6, 0xffffe070u); }
            for (int i = -1; i <= 1; i += 2) pic_line(&c, x + i * 16, base + h + 1, x + i * 20, base + h + 24, 3, 0xffe8a23cu); }
        break; }
    case UQ_TEA: {                                      /* pours from the pot in her hand into the cup on its little table, then drinks */
        double cx = uq_hx(p, XF_ANIM(AN_HOLD, 0)) + 22;
        pic_line(&c, cx - 8, 30, cx + 12, 30, 1.6, 0xff8a5a30u); pic_line(&c, cx + 2, 29, cx + 2, 2, 1.6, 0xff8a5a30u);
        if (t < 2 * sec) {
            pic_box(&c, cx - 3, 33, 11, 8, 0xfffafafau);
            pic_disc(&c, hx + 9, hy + 2, 8.5, 0xfff6e6ecu); pic_line(&c, hx, hy + 1, hx + 4, hy - 2, 1.6, 0xfff6e6ecu); pic_line(&c, hx + 15, hy + 3, cx - 1, hy - 1, 1.6, 0xfff6e6ecu); pic_disc(&c, hx + 9, hy + 12, 2.2, 0xffd86a8au);
            pic_blob(&c, cx, hy - 3, cx + 2, 42, 0.9, 0xffa8602cu);
        } else {
            pic_box(&c, hx - 3, hy - 3, 11, 9, 0xfffafafau); pic_line(&c, hx - 5, hy + 3, hx - 7, hy, 0.8, 0xfffafafau);
            for (int i = 0; i < 3; i++) { double k = fmod(t * 0.8 + i * 9, 24); pic_blob(&c, hx + 2 + 3 * sin(k * 0.4), hy + 9 + k, hx + 2 + 3 * sin(k * 0.4 + 1), hy + 13 + k, 0.8, 0xffffffffu); }
        }
        break; }
    case UQ_DIRT:
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) { double x = p->bit[i].x, y = p->bit[i].y; pic_blob(&c, x - 3, y, x + 3, y, 0.8, 0xff9ae8ffu); pic_blob(&c, x, y - 3, x, y + 3, 0.8, 0xff9ae8ffu); }
        break;
    case UQ_LAPTOP: {
        double lx = hx + 6, ly = fmax(hy - 5, 4);
        pic_line(&c, lx - 18, ly, lx + 12, ly, 3, 0xffb8bcc8u);                     /* keyboard on his lap... */
        pic_line(&c, lx + 12, ly, lx + 24, ly + 28, 3.5, 0xffb8bcc8u); pic_line(&c, lx + 12, ly + 4, lx + 21, ly + 26, 1.2, 0xff6cf06cu);   /* ...and the lit screen */
        pic_disc(&c, lx + 20, ly + 17, 2, (t / 6) % 2 ? 0xffffffffu : 0xff6cf06cu);
        if (t < 3 * sec && (t / 3) % 2) pic_disc(&c, lx - 8, ly + 4, 2.6, 0xff6e4a34u);
        double bx = ex + 6, by = fmin(ey + er + 18, 144);
        pic_box(&c, bx - 30, by - 10, 60, 20, 0xff14181cu); pic_text(&c, bx, by + 3, t < 3 * sec ? "GIT PUSH" : "PUSHD !", 1.6, 0xff6cf06cu);
        pic_fill(&c, bx - 24, by - 7, 48 * clampd((t - sec) / (2.0 * sec), 0, 1), 3, 0xff6cf06cu);
        break; }
    case UQ_SHOTGUN:
        pic_line(&c, hx - 10, hy - 2, hx + 22, hy + 3, 3, 0xff6a6e78u); pic_line(&c, hx - 14, hy - 8, hx - 6, hy - 1, 3.5, 0xff8a5a30u); pic_line(&c, hx + 2, hy - 3, hx + 12, hy - 1, 2.5, 0xff8a5a30u);
        if (t % sec < sec / 8 && t < 3 * sec) { pic_disc(&c, hx + 30, hy + 4, 7, 0xffffb428u); pic_disc(&c, hx + 30, hy + 4, 3.5, 0xfffff6c0u); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) pic_line(&c, p->bit[i].x - 2, p->bit[i].y, p->bit[i].x + 2, p->bit[i].y, 1.8, 0xffd03a2eu);
        break;
    case UQ_SANDWICH: {
        double w = 24 - p->uq_ph * 5;
        if (w > 2) { pic_box(&c, hx - 4, hy - 5, w, 4, 0xffe0b06au); pic_fill(&c, hx - 4, hy - 1, w, 2.5, 0xff5cc04au); pic_fill(&c, hx - 4, hy + 1.5, w, 2.5, 0xffd8485au); pic_box(&c, hx - 4, hy + 4, w, 4, 0xffe0b06au); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) pic_disc(&c, p->bit[i].x, p->bit[i].y, 1.4, 0xffe0b06au);
        break; }
    case UQ_REBOOT: {
        double bx = ex, by = fmin(ey + er + 22, 141);
        pic_box(&c, bx - 32, by - 15, 64, 30, t < 3 * sec ? 0xff1c4fb8u : 0xff1f8a4cu);
        pic_text(&c, bx, by + 7, "ROCKOS", 2, 0xffffffffu);
        if (t < 3 * sec) { pic_box(&c, bx - 24, by - 9, 48, 6, 0xff0c2860u); pic_fill(&c, bx - 24, by - 9, 48 * clampd(t / (3.0 * sec), 0, 1), 6, 0xffffffffu); }
        else pic_text(&c, bx, by - 6, "OK !", 1.8, 0xffffffffu);
        break; }
    case UQ_VISOR: {
        static const char *face[] = { "^_^", ">_<", "o_o", "x_x", "^v^", "?_?" };
        double vx = ex + er * 0.35, vy = ey;
        pic_box(&c, vx - 13, vy - 8, 26, 16, 0xff0c1410u);
        pic_text(&c, vx, vy, face[(t / sec) % 6], 2, (t / sec) % 2 ? 0xffff9a3cu : 0xff7dff6au);
        break; }
    case UQ_MANGOS: {                                   /* in turn from one hand to the other in a high arc over the head; at the end one is missed */
        double top = ey + er + 32 - hy, T = 1.5 * sec;
        for (int i = 0; i < 3; i++) {
            double w = t / T + i / 3.0, u = w - floor(w), dir = (int)floor(w) % 2 ? 1 : -1, x = ex + dir * (17 - 34 * u), y = hy + 5 + top * 4 * u * (1 - u), a = t * 0.13 + i * 2;
            double end = 6.0 * sec + 0.0;
            if (t > end) { double v = (t - end) / (double)sec; w = end / T + i / 3.0; u = w - floor(w); dir = (int)floor(w) % 2 ? 1 : -1;        /* they come down where they are */
                x = ex + dir * (17 - 34 * u) + dir * v * 14; y = fmax(4.5, hy + 5 + top * 4 * u * (1 - u) - 190 * v * v); a = end * 0.13 + i * 2; }
            double ca = cos(a) * 3, sa = sin(a) * 3;
            pic_blob(&c, x - ca, y - sa, x + ca, y + sa, 5.9, INK); pic_blob(&c, x - ca, y - sa, x + ca, y + sa, 5, 0xffffb02au);        /* a mango: yellow-orange, red on one side, a leaf */
            pic_blob(&c, x + ca * 0.9, y + sa * 0.9, x + ca * 1.1, y + sa * 1.1, 3.4, 0xfff2652eu); pic_blob(&c, x - ca * 0.9 - 1, y - sa * 0.9 + 1.6, x - 1, y + 2, 0.9, 0xffffe08au);
            pic_blob(&c, x - ca * 2.4, y - sa * 2.4, x - ca * 3.2 + sa * 0.7, y - sa * 3.2 + ca * 0.7, 1.4, 0xff3f9a3cu);
        }
        break; }
    case UQ_SWIRL: {
        double x = hx + 6, y = hy + 9, R = p->uq_ph ? 11 : 11 * clampd(t / (1.4 * sec), 0.05, 1), a = p->uq_t * 0.35 + p->uq_ph;
        if (p->uq_ph >= 3) { x = p->uq_a; y = p->uq_b + 5; if (p->uq_ph == 4) R *= clampd(1.6 - t / (1.2 * sec), 0, 1); }        /* on the floor it runs out */
        if (R < 0.6) break;
        double cx = c.ox + c.dir * x * c.s, cy = c.oy - y * c.s, q = R * c.s, ca = cos(a), sa = sin(a);
        pic_blob(&c, x, y, x, y, R + 0.9, INK);
        for (int v = (int)(cy - q); v <= (int)(cy + q) + 1; v++) for (int u = (int)(cx - q); u <= (int)(cx + q) + 1; u++) {
            double dx = (u + 0.5 - cx) / q, dy = (v + 0.5 - cy) / q; if (dx * dx + dy * dy > 1) continue;
            double mx = (dx * ca + dy * sa) * 0.95, my = (dy * ca - dx * sa) * 0.95;        /* turned; between four pixels of it */
            double fx = clampd(mx * 16 + 15.5, 0, 30.99), fy = clampd(my * 16 + 15.5, 0, 30.99); int ix = (int)fx, iy = (int)fy; fx -= ix; fy -= iy;
            uint32_t o = 0xff000000u; for (int sh = 0; sh < 24; sh += 8) {
                #define SW(i, j) ((SWIRL_PX[(iy + (j)) * 32 + ix + (i)] >> sh) & 255)
                o |= (uint32_t)((SW(0, 0) * (1 - fx) + SW(1, 0) * fx) * (1 - fy) + (SW(0, 1) * (1 - fx) + SW(1, 1) * fx) * fy) << sh; }
            pic_px(&c, u, v, o);
        }
        if (p->uq_ph == 3) for (int i = 1; i < 6; i++) { static const uint32_t K[] = { 0xffe8344cu, 0xfff5a623u, 0xffffe04au, 0xff43b562u, 0xff3b82f0u }; double k = x - i * 5.5; if (k > -80) pic_blob(&c, k, y + 6 - i * 2.4, k - 5, y + 6 - i * 2.4, 1.2, K[i - 1]); }
        break; }
    case UQ_BOOK: {
        double x = hx + 5, y = hy + 4;
        if (p->uq_ph >= 3) {                            /* flying shut, then lying there */
            double a = p->uq_ph == 3 ? t * 0.5 : 0, ca = cos(a) * 9, sa = sin(a) * 9; x = p->uq_a; y = p->uq_b + 1;
            pic_line(&c, x - ca, y - sa, x + ca, y + sa, 5, 0xff7a2438u); pic_blob(&c, x - ca * 0.9 - sa * 0.1, y - sa * 0.9 + ca * 0.1, x + ca, y + sa, 2.2, 0xfff2ead2u); break;
        }
        if (p->uq_ph == 2) { pic_box(&c, x - 7, y - 9, 14, 18, 0xff7a2438u); pic_fill(&c, x - 5, y - 9, 1.6, 18, 0xff561526u); pic_fill(&c, x - 1, y + 2, 5, 3, 0xffe8c65au); break; }
        for (int d = -1; d <= 1; d += 2) {              /* open: two covers, two pages with lines of print */
            pic_line(&c, x, y - 6, x + d * 13, y - 3, 2.2, 0xff7a2438u); pic_line(&c, x, y + 6, x + d * 13, y + 9, 2.2, 0xff7a2438u); pic_line(&c, x + d * 13, y - 3, x + d * 13, y + 9, 2.2, 0xff7a2438u);
        }
        for (int d = -1; d <= 1; d += 2) for (double q = 0; q <= 12; q += 0.5) pic_blob(&c, x + d * q, y - 5 + q * 0.25, x + d * q, y + 6 + q * 0.25, 0.6, 0xfff6efdau);
        for (int d = -1; d <= 1; d += 2) for (int i = 0; i < 4; i++) pic_blob(&c, x + d * 3, y + 5 - i * 3, x + d * 10, y + 6.6 - i * 3, 0.45, 0xff8a7f78u);
        pic_blob(&c, x, y - 6, x, y + 6, 0.6, INK);
        { double k = fmod(t, 1.5 * sec) / (0.35 * sec); if (k < 1 && !p->uq_ph) { double a = k * M_PI; pic_line(&c, x, y + 6, x + 11 * cos(a), y + 7 + 6 * sin(a), 0.6, 0xfff6efdau); pic_line(&c, x, y - 5, x + 11 * cos(a), y - 4 + 6 * sin(a), 0.6, 0xfff6efdau); pic_line(&c, x + 11 * cos(a), y - 4 + 6 * sin(a), x + 11 * cos(a), y + 7 + 6 * sin(a), 0.6, 0xfff6efdau); } }
        break; }
    case UQ_BOOM: {
        double b = (t - 3 * sec) / (0.45 * sec);
        if (b >= 0 && b < 1) {                          /* the bang: a jagged star that fills the picture */
            double R = 28 + 46 * sin(b * M_PI * 0.6), cy = 52; if (R > 70) R = 70;
            for (int k = 0; k < 14; k++) { double a = k * M_PI / 7 + 0.2, q = k % 2 ? 0.74 : 1; pic_line(&c, 0, cy, R * q * cos(a), cy + R * q * 0.72 * sin(a), R * 0.2, 0xffff7a1eu); }
            pic_blob(&c, 0, cy, 0, cy, R * 0.62, 0xffffb428u); pic_blob(&c, 0, cy, 0, cy, R * 0.38, 0xfffff6c0u); pic_text(&c, 0, cy, "BOOM!", 3.4, 0xffd0202au);
        }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) { UqBit *q = &p->bit[i]; if (q->kind == 10) pic_blob(&c, q->x, q->y, q->x, q->y, 1.5, 0xffc8e8ffu); else pic_disc(&c, q->x, q->y, 3.4, i % 2 ? 0xff8238eau : 0xff5b5560u); }
        if (b >= 1 && t < 5 * sec) for (int i = 0; i < 4; i++) { double k = fmod(t * 0.7 + i * 11, 44); pic_blob(&c, -18 + i * 12 + 4 * sin(k * 0.2), 50 + k, -18 + i * 12 + 4 * sin(k * 0.2), 50 + k, 5 - k * 0.08, 0xff6c6872u); }
        break; }
    case UQ_GOLD:
        pic_line(&c, hx - 9, hy - 2, hx + 11, hy - 2, 3.6, 0xffe0a51eu); pic_line(&c, hx - 6, hy + 4, hx + 8, hy + 4, 3, 0xffffd84cu); pic_blob(&c, hx - 4, hy + 5, hx + 2, hy + 5, 0.9, 0xfffff6c0u);
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) { UqBit *b = &p->bit[i]; pic_blob(&c, b->x - 4, b->y, b->x + 4, b->y, 0.8, 0xfffff2a0u); pic_blob(&c, b->x, b->y - 4, b->x, b->y + 4, 0.8, 0xfffff2a0u); }
        break;
    case UQ_SAW: {
        double cut = clampd(t / (4.0 * sec), 0, 1), dr = p->uq_ph ? p->uq_a : 0, gap = p->uq_ph ? 3 : 0;
        for (int d = -1; d <= 1; d += 2) { double x = 54 + d * 22; pic_line(&c, x, 38, x - 6, 2, 1.8, 0xff8a5a30u); pic_line(&c, x, 38, x + 6, 2, 1.8, 0xff8a5a30u); }
        pic_line(&c, 28, 42 - dr * 0.1, 51 - gap, 42 - dr, 3.4, 0xffd9a866u); pic_line(&c, 53 + gap, 42 - dr, 82, 42 - dr * 0.1, 3.4, 0xffd9a866u);
        if (!p->uq_ph) { pic_fill(&c, 50, 42 - 3.4, 4, 6.8, 0xffd9a866u); pic_fill(&c, 51.4, 45.4 - 6.8 * cut, 1.4, 6.8 * cut, INK); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) { UqBit *b = &p->bit[i]; if (b->kind == 14) pic_blob(&c, b->x, b->y, b->x - b->vx * 0.7, b->y - b->vy * 0.7, 0.8, 0xffffd23cu); else pic_blob(&c, b->x, b->y, b->x, b->y, 1.3, 0xffe8c890u); }
        break; }
    case UQ_VOLLEY: {
        double k = t >= sec && t < 4 * sec ? (t % sec) / (sec / 5.0) : 9;
        if (k < 1) for (int i = 0; i < 8; i++) { double a = (i + 0.5) * M_PI / 4, x = ex + 46 * cos(a), y = ey + 46 * sin(a); if (y < 8) continue; pic_disc(&c, x, y, 6.5 - 3 * k, 0xffffb428u); pic_blob(&c, x, y, x, y, 3 - k, 0xfffff6c0u); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) pic_disc(&c, p->bit[i].x, p->bit[i].y, 2.8, 0xffa179ffu);
        break; }
    case UQ_ORACLE: {
        double k = clampd((t - 3.6 * sec) / (0.4 * sec), 0, 1);
        if (t < 4 * sec) for (int i = 0; i < 6; i++) { double w = i * M_PI / 3 + t * 0.07, r = (er + 24) * (1 - k) * fmin(1, t / (0.5 * sec)); static const uint32_t col[] = { 0xffc07cffu, 0xff4cc8ffu, 0xffffd84cu }; pic_text(&c, ex + r * cos(w) * 1.15 - 3, ey + r * sin(w) - 5, "?", 2.2, col[i % 3]); }
        else if (t < 6.4 * sec) { double y = ey + er + 24; pic_disc(&c, ex, y, 9, 0xffffe680u); pic_box(&c, ex - 3.6, y - 14, 7.2, 5, 0xff9a9aa4u); for (int i = 0; i < 7; i++) { double w = -0.3 + i * (M_PI + 0.6) / 6; pic_blob(&c, ex + 14 * cos(w), y + 14 * sin(w), ex + (19 + (t / 5 % 2) * 2) * cos(w), y + (19 + (t / 5 % 2) * 2) * sin(w), 1.3, 0xffffe680u); } }
        break; }
    case UQ_DOODLE: {                                   /* line by line, at the pencil's pace */
        static const float L[][4] = { { 62, 44, 62, 22 }, { 62, 22, 54, 4 }, { 62, 22, 70, 4 }, { 62, 38, 50, 28 }, { 62, 38, 74, 28 } }; double u = t / (3.2 * sec) * 6, tx = hx + 8, ty = hy + 6, drop = t > 5.6 * sec ? (t - 5.6 * sec) / sec : 0; int wave = t > 3.4 * sec && !(drop > 0);
        if (t > 7 * sec) break;
        for (int i = 0; i < 24 && i < u * 24; i++) { double a = M_PI / 2 + i * 2 * M_PI / 24, b = a + 2 * M_PI / 24; double y = 54 - 160 * drop * drop * 0.4; if (y < 11) y = 11; pic_line(&c, 62 + 9 * cos(a), y + 9 * sin(a), 62 + 9 * cos(b), y + 9 * sin(b), 1.3, 0xff3fbf5fu); tx = 62 + 9 * cos(b); ty = y + 9 * sin(b); }
        for (int i = 0; i < 5; i++) { double k = clampd(u - 1 - i, 0, 1), x2 = L[i][2], y2 = L[i][3]; if (k <= 0) break; if (i == 4 && wave) { x2 = 74; y2 = 50 + 4 * sin(t * 0.5); } double f = fmin(drop * drop * 90, fmin(L[i][1], y2) - 2 + i); if (drop <= 0) f = 0; double qx = L[i][0] + (x2 - L[i][0]) * k, qy = L[i][1] + (y2 - L[i][1]) * k; pic_line(&c, L[i][0] + drop * (i - 2) * 5, L[i][1] - f, qx + drop * (i - 2) * 9, fmax(qy - f, 2), 1.5, 0xff3fbf5fu); tx = qx; ty = qy; }
        if (u < 6) { pic_line(&c, tx, ty, tx - 10, ty + 9, 1.9, 0xffffc83cu); pic_blob(&c, tx, ty, tx - 1.6, ty + 1.5, 1.2, INK); pic_disc(&c, tx - 11, ty + 10, 1.9, 0xffff8a9au); }
        break; }
    case UQ_SHRED: {
        double q = t < 5 * sec ? 0.6 * sin(t * 1.4) : 0, bx = 4, by = 50 + q;
        for (int o = 1; o >= 0; o--) { pic_blob(&c, bx - 8, by - 2, bx - 8, by - 2, 9 + 1.4 * o, o ? INK : 0xffd8404au); pic_blob(&c, bx + 3, by + 1, bx + 3, by + 1, 7 + 1.4 * o, o ? INK : 0xffd8404au); }
        pic_line(&c, bx + 6, by + 3, bx + 40, by + 19, 1.8, 0xffb07a44u); pic_line(&c, bx + 40, by + 19, bx + 46, by + 22, 3, 0xff3a3a44u); pic_blob(&c, bx - 6, by - 2, bx + 40, by + 19, 0.5, 0xfffafafau); pic_disc(&c, bx - 2, by, 2, 0xff3a3a44u);
        if (t > sec / 2 && t < 5 * sec) for (int i = 0; i < 4; i++) { double a = 0.5 + i * 0.72 + 0.1 * sin(t * 0.7 + i), r = 62 + (t * 3 + i * 9) % 26, x = r * cos(a) * 1.1, y = 62 + r * sin(a) * 0.9; uint32_t cl = i & 1 ? 0xffffd84cu : 0xffff7a3cu; pic_line(&c, x, y, x + 6, y + 7, 1.6, cl); pic_line(&c, x + 6, y + 7, x + 3, y + 9, 1.6, cl); pic_line(&c, x + 3, y + 9, x + 9, y + 18, 1.6, cl); }
        if (t >= 5 * sec) { double w = 5 * sin((t - 5 * sec) * 0.5) * exp(-(t - 5 * sec) * 0.04); pic_blob(&c, bx + 36, by + 17, bx + 24 + w, by + 34, 0.7, 0xfffafafau); pic_blob(&c, bx + 24 + w, by + 34, bx + 32 + w, by + 42, 0.7, 0xfffafafau); }
        break; }
    case UQ_STORM: {
        double k = fmin(1, t / (0.9 * sec)) * (t > 6 * sec ? clampd((7 * sec - t) / (double)sec, 0, 1) : 1), y = ey + er + 30; if (k <= 0) break;
        if (t > sec) for (int i = 0; i < 12; i++) { double q = fmod(t * 5 + i * 37, y - 8), x = -56 + (i * 41) % 112; pic_blob(&c, x, y - q, x - 1.5, y - q - 7, 0.8, 0xff7ab4e8u); }
        int bt = t % (sec * 4 / 5); if (t > 1.2 * sec && t < 5.6 * sec && bt < 7) { double x = (t / (sec * 4 / 5)) & 1 ? 58 : -58, yy = y - 6, px = x * 0.7; for (int i = 1; i <= 5; i++) { double nx = x + ((i * 7 + t / 3) % 3 - 1) * 9, ny = yy * (1 - i / 5.0) + 2; pic_line(&c, px, yy + (i == 1 ? 0 : 0) - yy * (i - 1) / 5.0, nx, ny, 2.2, 0xfffff2a0u); px = nx; } for (int i = -2; i <= 2; i++) pic_blob(&c, px, 3, px + i * 7, 10 - abs(i) * 2, 1.2, 0xffffffffu); }
        for (int o = 1; o >= 0; o--) for (int i = -3; i <= 3; i++) pic_blob(&c, i * 16 * k, y + (i & 1 ? 5 : 0), i * 16 * k, y + (i & 1 ? 5 : 0), (14 - abs(i) * 1.6) * k + 1.5 * o, o ? INK : i & 1 ? 0xff5a5f70u : 0xff484c5cu);
        break; }
    case UQ_SITE: {
        double k = fmin(1, t / (0.4 * sec)), x = 30, y = 52, w = 74 * k, h = 58 * k; if (t > 6.7 * sec) break; int n = t < 4 * sec ? t * 9 / (4 * sec) : 9, pub = t > 4.6 * sec;
        pic_box(&c, x, y, w, h, 0xffffffffu); pic_fill(&c, x, y + h - 9, w, 9, 0xff3a3a48u); if (k < 1) break;
        for (int i = 0; i < 3; i++) pic_blob(&c, x + 5 + i * 6, y + h - 4.5, x + 5 + i * 6, y + h - 4.5, 1.7, i == 0 ? 0xffff5a5au : i == 1 ? 0xffffc83cu : 0xff4cd05au);
        if (!pub) for (int i = 0; i < n; i++) { static const uint32_t col[] = { 0xff7c5cffu, 0xff4cc8ffu, 0xffff5a78u }; pic_fill(&c, x + 5 + (i % 3) * 4, y + h - 15 - i * 4.8, 18 + (i * 23) % 34, 2.6, col[i % 3]); }
        else { static const uint32_t col[] = { 0xffff5a5au, 0xffff9a3cu, 0xffffd84cu, 0xff4cd05au, 0xff4cc8ffu, 0xffa07cffu }; for (int i = 0; i < 90; i++) { double a = i * 0.24 + t * 0.13, r = i * 0.2; pic_blob(&c, x + w / 2 + r * cos(a), y + 25 + r * sin(a), x + w / 2 + r * cos(a), y + 25 + r * sin(a), 1.8, col[(i / 5) % 6]); } }
        break; }
    case UQ_TOAST: {
        double up = -p->hop / p->s, x = -30, y = -up; if (t < sec / 2) y += 0;
        if (t > 6.9 * sec) break;
        if (t < sec) { double q = 1 - fmin(1, t / (0.7 * sec)); x += q * 60; }
        pic_line(&c, x + 4, y + 2, x + 4, y + 4, 3, 0xff3a3a44u); pic_line(&c, x + 56, y + 2, x + 56, y + 4, 3, 0xff3a3a44u);
        for (int o = 1; o >= 0; o--) { pic_blob(&c, x + 6, y + 12, x + 54, y + 12, 6 + 1.4 * o, o ? INK : 0xffc4ccd8u); pic_blob(&c, x + 6, y + 28, x + 54, y + 28, 6 + 1.4 * o, o ? INK : 0xffc4ccd8u); if (!o) pic_fill(&c, x, y + 12, 60, 16, 0xffc4ccd8u); else pic_fill(&c, x - 1.4, y + 12, 62.8, 16, INK); }
        pic_fill(&c, x + 6, y + 27, 48, 3, 0xffeef2f8u); { double ly = t > 1.5 * sec && t < 4.5 * sec ? 12 : 24; pic_line(&c, x + 62, y + ly, x + 68, y + ly, 2.2, 0xff3a3a44u); }
        pic_disc(&c, x + 48, y + 14, 3, t > 1.5 * sec && t < 4.5 * sec ? 0xffff5a3cu : 0xff6a6e78u);
        if (t > 2 * sec) for (int i = 0; i < 4; i++) { double q = fmod(t * 0.9 + i * 11, 44); pic_blob(&c, -18 + i * 12 + 3 * sin(q * 0.2 + i), y + 38 + q + up, -18 + i * 12 + 3 * sin(q * 0.2 + i), y + 38 + q + up, 3.4 * (1 - q / 44) + 0.4, 0xffb8b8c4u); }
        break; }
    case UQ_GADGET: {
        double q = t < 3.5 * sec ? 0.8 * sin(t * 1.3) : 0, x = 62 + q, a = fmin(t, 3.5 * sec) * 0.2;
        pic_box(&c, x - 18, 4, 38, 32, 0xff9a6ad0u); pic_box(&c, x + 6, 37.5, 8, 10, 0xff6a6e78u); pic_disc(&c, x - 6, 22, 7, 0xffffc83cu); for (int i = 0; i < 6; i++) pic_blob(&c, x - 6 + 7 * cos(a + i * 1.047), 22 + 7 * sin(a + i * 1.047), x - 6 + 10 * cos(a + i * 1.047), 22 + 10 * sin(a + i * 1.047), 1.8, 0xffffc83cu); pic_blob(&c, x - 6, 22, x - 6, 22, 2.4, INK);
        pic_line(&c, x - 19, 18, x - 24, 18 + 5 * sin(a), 1.6, 0xff6a6e78u); pic_disc(&c, x - 26, 18 + 7 * sin(a), 2.8, 0xffd8404au); pic_disc(&c, x + 12, 14, 2.4, (t / 8) & 1 ? 0xffff5a5au : 0xff4cd05au);
        if (t < 3.6 * sec) for (int i = 0; i < 3; i++) { double k = fmod(t * 0.8 + i * 12, 36); pic_blob(&c, x + 10 + 3 * sin(k * 0.3), 52 + k, x + 10 + 3 * sin(k * 0.3), 52 + k, 2 + k * 0.1, 0xffc8c8d4u); }
        if (t > 3.6 * sec) { double u = (t - 3.6 * sec) / (0.9 * sec), dx = u < 1 ? x + 10 - 18 * u : x - 8, dy = u < 1 ? 48 + 150 * u * (1 - u) * 0.9 - 9 * u : 39; if (u > 1) dy += fabs(sin(t * 0.3)) * 2; pic_disc(&c, dx, dy + 5, 6, 0xffffd84cu); pic_line(&c, dx + 5, dy + 6, dx + 9, dy + 9, 2.4, 0xffffd84cu); pic_disc(&c, dx - 5, dy + 13, 4.8, 0xffffd84cu); pic_line(&c, dx - 9, dy + 12, dx - 13, dy + 12, 1.5, 0xffff8a2au); pic_blob(&c, dx - 6.4, dy + 14.4, dx - 6.4, dy + 14.4, 1, INK); }
        break; }
    case UQ_CANDLES: {
        int hot = t > 3 * sec && t < 5.6 * sec; static const int px[] = { -62, -38, 38, 62, 84 };
        if (t > 3.2 * sec && t < 5.9 * sec) { double u = clampd((t - 3.2 * sec) / (0.8 * sec), 0, 1) * clampd((5.9 * sec - t) / (0.4 * sec), 0, 1), y = 118 * u, w = 3 * sin(t * 0.2), gx = 62; for (int o = 1; o >= 0; o--) { uint32_t cl = o ? 0xff2a6a4au : 0xffa8ffc8u; pic_blob(&c, gx + w, y, gx + w, y - 26 * u, 15 * u + 1.4 * o, cl); for (int i = -1; i <= 1; i++) pic_blob(&c, gx + w + i * 9 * u, y - 26 * u, gx + w + i * 9 * u + 2 * sin(t * 0.3 + i), y - 44 * u, 4.6 * u + 1.4 * o, cl); } pic_blob(&c, gx + w - 5, y + 2, gx + w - 5, y - 1, 2.2 * u, 0xff103020u); pic_blob(&c, gx + w + 5, y + 2, gx + w + 5, y - 1, 2.2 * u, 0xff103020u); pic_blob(&c, gx + w, y - 9, gx + w, y - 11, 2.6 * u, 0xff103020u); if ((t / 7) & 1) pic_line(&c, gx + w - 14 * u, y - 14 * u, gx + w - 24 * u, y + 2, 3, 0xffa8ffc8u); }
        for (int i = 0; i < 5; i++) { double x = px[i]; pic_box(&c, x - 3, 2, 6, 13 + (i * 5) % 7, 0xfff3ead8u); double top = 17 + (i * 5) % 7; if (t < (i + 1) * sec / 2 || t > 5.9 * sec) { pic_blob(&c, x, top, x, top + 3, 0.6, INK); continue; } double h = (hot ? 13 : 7) + 1.6 * sin(t * 0.7 + i * 2); for (int o = 1; o >= 0; o--) { pic_blob(&c, x, top + 4, x + sin(t * 0.4 + i), top + 3 + h, 2.6 - o * 0 + (o ? 1 : 0), o ? (hot ? 0xff2f9a5au : 0xffff8a2au) : (hot ? 0xffb8ffd0u : 0xffffe680u)); } }
        break; }
    case UQ_SAUCE: {
        if (t < 2.2 * sec) { double x = hx + 3, y = hy; pic_line(&c, x, y - 4, x, y + 8, 4, 0xffd0302eu); pic_line(&c, x, y + 11, x, y + 15, 1.8, 0xff3fa65au); pic_fill(&c, x - 3.4, y - 1, 6.8, 5, 0xfffff2d0u); }
        else if (t > 3.2 * sec && t < 5.4 * sec) { double mx = ex + er * 0.8, my = ey - er * 0.3; for (int i = 0; i < 16; i++) { double k = fmod(t * 2.6 + i * 5.1, 82) / 82, yy = my + (sin(i * 2.4 + t * 0.4) * 15) * k + 4 * k; pic_blob(&c, mx + 5 + k * 74, yy, mx + 5 + k * 74, yy, 2.4 + 8 * sin(k * M_PI * 0.8), k < 0.3 ? 0xfffff2a0u : k < 0.62 ? 0xffffb03cu : 0xffe8502au); } for (int i = -1; i <= 1; i += 2) { double k = fmod(t * 1.2, 20); pic_blob(&c, ex + i * er * 0.7, ey + er * 0.6 + k, ex + i * er * 0.7, ey + er * 0.6 + k, 3.6 - k * 0.14, 0xffe8e8f0u); } }
        else if (t > 5.4 * sec) for (int i = 0; i < 3; i++) { double k = fmod(t * 0.8 + i * 10, 30); pic_blob(&c, ex + er * 0.8 + 3 * sin(k * 0.3), ey + k, ex + er * 0.8 + 3 * sin(k * 0.3), ey + k, 2.8 - k * 0.07, 0xff9a9aa4u); }
        break; }
    case UQ_TANTRUM:
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind == 30) pic_blob(&c, p->bit[i].x, p->bit[i].y, p->bit[i].x, p->bit[i].y, 2.6, 0xffb8a890u);
        if (t < 3.2 * sec) for (int i = 0; i < 5; i++) { static const char *const w[] = { "!", "?", "x", "!", "?" }; double k = fmod(t * 1.5 + i * 16, 80) / 80, a = 0.35 + i * 0.6; pic_text(&c, ex + (er + 8 + 34 * k) * cos(a) - 4, ey + (er + 4 + 26 * k) * sin(a), w[i], 2.4, i & 1 ? 0xffff5a5au : 0xffffd84cu); }
        else { double x = t < 4 * sec ? 40 : hx + 5, y = t < 4 * sec ? hy + 40 * (4 * sec - t) / (0.8 * sec) + 4 : hy + 5; int left = t < 4 * sec ? 14 : 14 - (int)((t - 4 * sec) / (3.0 * sec) * 14); if (left > 0) { for (int o = 2; o >= 0; o--) for (int i = 0; i < left; i++) { double a = 0.6 + i * 2 * M_PI / 14; pic_blob(&c, x + 6.4 * cos(a), y + 6.4 * sin(a) + (o == 0 ? 0.8 : 0), x + 6.4 * cos(a), y + 6.4 * sin(a) + (o == 0 ? 0.8 : 0), o == 2 ? 5.2 : o == 1 ? 3.8 : 2.6, o == 2 ? INK : o == 1 ? 0xffd9964au : 0xffff8ac0u); } for (int i = 0; i < left; i += 2) { double a = 0.8 + i * 2 * M_PI / 14; pic_blob(&c, x + 6.4 * cos(a), y + 6.4 * sin(a) + 1, x + 6.4 * cos(a) + 1, y + 6.4 * sin(a) + 1.6, 0.6, i & 2 ? 0xff4cc8ffu : 0xffffe680u); } } }
        break;
    case UQ_SQUIRT: {
        const uint32_t R = 0xffd8201cu; double u = clampd((t - 2.3 * sec) / (2.7 * sec), 0, 1), gx = hx + 46, k = t > 8 * sec ? clampd((9 * sec - t) / (double)sec, 0, 1) : 1;
        if (u > 0) { pic_line(&c, gx - 20 * u * k, 1.5, gx + 18 * u * k, 1.5, 2.6 * k, R); if (u > 0.4) pic_line(&c, gx - 9 * u * k, 3, gx + 7 * u * k, 3, 3 * k, R); }      /* the puddle */
        if (t > 2 * sec && t < 5 * sec) { double px = hx + 11, py = hy + 6; for (int i = 1; i <= 10; i++) { double q = i / 10.0, x = hx + 11 + (gx - hx - 11) * q, y = (hy + 6) * (1 - q * q) + 10 * q * (1 - q) + 2 * q; if (t - 2 * sec < i) break; pic_line(&c, px, py, x, y, 1.7, R); px = x; py = y; } }
        if (t < 5 * sec) {                              /* the bottle: shaken upright, then held out flat */
            int sq = t >= 2 * sec; double w = sq ? 0 : 3 * sin(t * 1.4), x = hx + 1, y = hy + w, ax = sq ? 1 : 0, ay = sq ? 0.12 : 1;
            pic_line(&c, x - 7 * ax, y - 7 * ay + (sq ? 5 : 3), x + 3 * ax, y + 5 * ay + (sq ? 5 : 3), 4.4, R); pic_line(&c, x + 7 * ax, y + 10 * ay + (sq ? 5 : 3), x + 9.6 * ax, y + 13 * ay + (sq ? 5 : 3), 1.5, 0xfff4f4f0u); pic_blob(&c, x - 5 * ax, y - 1 * ay + (sq ? 5 : 3), x + 1 * ax, y + 1 * ay + (sq ? 5 : 3), 2.4, 0xfff4f4f0u);
        }
        break; }
    case UQ_PETALS: {
        int a = 2 * sec, b = 6 * sec, e = (int)(6.9 * sec), k = t - (int)(3.4 * sec);
        if (t < a) {                                    /* less of it with every bite */
            double cr = t < 0.9 * sec ? 6.4 : t < 1.4 * sec ? 5 : 3.4, x = t < sec / 2 ? hx + 2 : ex + er * 0.55, y = t < sec / 2 ? hy + 3 : ey - er * 0.45; pic_disc(&c, x, y, cr, 0xffd9a05eu); static const signed char ch[4][2] = { { -2, 2 }, { 2, 1 }, { -1, -2 }, { 3, -2 } };
            for (int i = 0; i < 4; i++) if (cr > 4 || i < 2) pic_blob(&c, x + ch[i][0], y + ch[i][1], x + ch[i][0], y + ch[i][1], 0.9, 0xff5a3420u);
        } else if (t < b) {                             /* the scythe unfolds, goes round twice and rests on the floor beside her */
            double in = clampd((t - a) / (0.6 * sec), 0, 1), an = k < 0 ? 1.25 : k < 0.9 * sec ? 1.25 - k / (0.9 * sec) * 4 * M_PI : 1.45, x = k >= 0.9 * sec ? 27 : hx, y = hy; if (k >= 0.9 * sec) y = 44;
            double dx = cos(an), dy = sin(an), nx = -dy, ny = dx, up = 58 * in, dn = (k >= 0.9 * sec ? 40 : 34) * in, tx = x + dx * up, ty = y + dy * up; if (y - dy * dn < 3 && k < 0) dn = (y - 3) / dy;
            pic_line(&c, x - dx * dn, y - dy * dn, tx, ty, 1.7, 0xff3a3238u); pic_blob(&c, x - dx * dn * 0.6, y - dy * dn * 0.6, x - dx * dn * 0.2, y - dy * dn * 0.2, 1.7, 0xffc41a28u); pic_blob(&c, x + dx * up * 0.35, y + dy * up * 0.35, x + dx * up * 0.7, y + dy * up * 0.7, 1.7, 0xffc41a28u);
            for (int pass = 0; pass < 3; pass++) for (int i = 0; i <= 26; i++) {        /* the blade: a red back and a silver edge */
                double u = i / 26.0, q = 46 * in * u, w = 5.2 * (1 - u * 0.85), bx = tx - nx * q - dx * (u * u * 24 * in), by = ty - ny * q - dy * (u * u * 24 * in);
                if (pass == 2) { bx -= dx * w * 0.5; by -= dy * w * 0.5; w *= 0.55; } pic_blob(&c, bx, by, bx, by, w + (pass ? 0 : 1.3), pass == 0 ? INK : pass == 1 ? 0xffc41a28u : 0xffdfe3eau); }
            pic_line(&c, tx + nx * 7 * in, ty + ny * 7 * in, tx - nx * 3, ty - ny * 3, 3.2, 0xff3a3238u);
        } else {                                        /* petals: she is made of them on the way, and they float down afterwards */
            double g = t < e ? clampd((t - b) / (0.12 * sec), 0, 1) * clampd((e - t) / (0.1 * sec), 0, 1) : 0; if (g > 0.3) for (int i = 0; i < c.w * c.h; i++) c.px[i] = 0;
            int n = t < e ? 64 : 30; double age = t < e ? 0 : (t - e) / (1.4 * sec); static const uint32_t col[3] = { 0xffd81e30u, 0xffa81222u, 0xfff04a58u };
            for (int i = 0; i < n; i++) {
                double z = i * 2.39996 + t * (0.22 + (i % 5) * 0.03), R = 6 + (i * 7) % 34, x = t < e ? -(double)((i * 13) % 70) * 0.9 + 22 + R * 0.4 * cos(z) : R * 1.7 * cos(i * 2.4) + 4 * sin(t * 0.15 + i), y = t < e ? 62 + R * 1.15 * sin(z) : (96 - (i * 11) % 60) * (1 - age) + 3, w = t < e ? 1 : clampd(1.6 - age * 1.6, 0, 1), th = z * 1.7; if (y < 3) y = 3; if (w < 0.2) continue;
                pic_blob(&c, x - 1.9 * cos(th), y - 1.9 * sin(th), x + 1.9 * cos(th), y + 1.9 * sin(th), 2.2 * w + 0.8, INK); pic_blob(&c, x - 1.9 * cos(th), y - 1.9 * sin(th), x + 1.9 * cos(th), y + 1.9 * sin(th), 2.2 * w, col[i % 3]); }
        }
        break; }
    case UQ_OBBY: {
        int J = (int)(0.62 * sec), a = (int)(0.7 * sec); double h = ob_height(p, t), q = t < a ? 0 : (t - a) / (double)J, i = floor(q), u = q - i; u = u < 0.14 ? 0 : (u - 0.14) / 0.86; double at = i + u, in = clampd(t / (0.6 * sec), 0, 1), out = q > OB_N ? clampd((q - OB_N) / 2, 0, 1) : 0; if (out >= 1) break;
        static const uint32_t B[] = { 0xff5ad1ffu, 0xffff9ad2u, 0xffffe066u, 0xff9ae66eu, 0xffc79bffu };
        for (int j = 1; j < OB_N; j++) {                /* thin ones, round ones, and the red parts nobody touches */
            double x = (j - at) * 66, y = ob_block(p, j) - h, w = j % 3 == 1 ? 9 : j % 3 == 2 ? 14 : 12; if (x < -110 || x > 170) continue; y -= 60 * (1 - in) + 90 * out;
            if (j % 3 == 2) pic_line(&c, x - w + 4, y - 4, x + w - 4, y - 4, 3.4, B[j % 5]); else { pic_box(&c, x - w, y - 7, 2 * w, 7, B[j % 5]); pic_fill(&c, x - w, y - 7, 2 * w, 2.4, 0x30000000u | (B[j % 5] >> 1 & 0x7f7f7fu) | 0xff000000u); pic_fill(&c, x - w, y - 1.6, 2 * w, 1.6, 0xffffffffu); }
            if (j % 2) { double kx = x + 33, ky = y + 4 + (j % 4 == 1 ? 6 : -10); pic_box(&c, kx - 2, ky - 12, 4, 24, 0xffff3030u); pic_fill(&c, kx - 1.2, ky - 10, 1, 20, 0xffff8a7au); }
        }
        if (in >= 1 && out == 0) { double y = 176; pic_box(&c, -17, y, 34, 13, 0xff2a2440u); pic_text(&c, 0, y + 1.6, "HT15", 1.8, 0xffff5a5au); }
        break; }
    case UQ_SPLASH: {
        int a = 2 * sec, b = (int)(5.2 * sec), th = t - b; double full = t < sec / 2 ? 1 : t < a ? 1 - 0.3 * (t - sec / 2) / (a - sec / 2.0) : t < b ? 0.7 : 0, gx = hx + 3, gy = hy + 1, lean = th >= 0 && th < 0.9 * sec ? 1 : 0; int sip = t > sec / 2 && t < a - sec / 3;
        if (sip) { gx = ex + er * 0.8; gy = ey - er * 0.95; lean = -0.35; }
        double ux = sin(lean * 1.2), uy = cos(lean * 1.2);           /* which way is up for the glass */
        double sx = uy, sy = -ux; for (int pass = 0; pass < 3; pass++) for (int i = 0; i <= 14; i++) {      /* the glass, wider towards the rim, and what is in it */
            if (pass > 1 && (i < 2 || i > 12 * full)) continue;
            double w = 2.2 + 0.13 * i - (pass > 1 ? 1 : 0), q = i - 1; double x1 = gx + q * ux - w * sx, y1 = gy + q * uy - w * sy, x2 = gx + q * ux + w * sx, y2 = gy + q * uy + w * sy; if (pass) pic_blob(&c, x1, y1, x2, y2, pass > 1 ? 0.8 : 0.95, pass > 1 ? 0xff58b4eau : 0xffe2f2f9u); else pic_line(&c, x1, y1, x2, y2, 1.7, 0xffe2f2f9u); }
        if (th >= 0 && th < 1.1 * sec) for (int i = 0; i < 15; i++) {           /* the water: a sheet that breaks up into drops */
            double w = th / (double)sec - i * 0.014; if (w < 0) continue;
            double v = 92 + (i * 37 % 11) * 6, x = gx + 8 + v * w, y = gy + 8 + (34 + (i * 53 % 7) * 9) * w - 150 * w * w; if (y < 1.5) continue;
            double l2 = 5.5 - 3 * w; pic_line(&c, x, y, x - l2, y - l2 * 0.25 * (34 - 300 * w) / 34, 2.7 - 1.1 * w + (i % 3) * 0.4, i % 4 ? 0xff58b4eau : 0xffb8e2f8u); }
        if (th > 0.55 * sec) { double u = clampd((th - 0.55 * sec) / (0.5 * sec), 0, 1), k = t > 7.4 * sec ? clampd((8.4 * sec - t) / (double)sec, 0, 1) : 1; pic_line(&c, gx + 48 - 15 * u * k, 1.4, gx + 48 + 17 * u * k, 1.4, 2.4 * k, 0xff58b4eau); pic_line(&c, gx + 42, 2, gx + 42 + 9 * u * k, 2, 0.8 * k, 0xffd6effbu); }
        break; }
    case UQ_BURN: {
        int a = (int)(1.5 * sec), b = (int)(2.3 * sec), d = (int)(3.6 * sec), e = (int)(6.8 * sec); double x = hx + 5, y = hy + 6;
        if (t < b) {                                    /* the mango, and there it goes */
            if (t >= a) { double u = (t - a) / (double)(b - a); x += 70 * u; y += 46 * u - 95 * u * u; }
            pic_line(&c, x - 2, y - 1, x + 2.4, y + 1.4, 6.6, 0xfff2a02cu); pic_blob(&c, x + 1.8, y + 2.6, x + 3, y + 3, 3, 0xffe8582cu); pic_blob(&c, x - 3, y - 2, x - 2, y + 1, 1.7, 0xffffd060u); pic_line(&c, x + 4, y + 7, x + 8, y + 9.6, 1.6, 0xff4a9a38u);
            break; }
        if (t >= e) {                                   /* what is left of it, and what it was worth */
            pic_line(&c, x - 3, y, x + 3, y, 2.2, 0xff17151au);
            for (int i = 0; i < 9; i++) { double q = fmod((t - e) * 0.9 + i * 11, 96), z = -42 + i * 10.5 + 5 * sin(t * 0.12 + i * 2); pic_line(&c, z - 3.6, 120 - q, z + 3.6, 120 - q + 1.6 * sin(t * 0.2 + i), 2.7, 0xff4fae5au); pic_blob(&c, z, 120 - q, z, 120 - q, 1.4, 0xffd2f0c8u); }
            break; }
        {
            double burn = clampd((t - d) / (double)(e - d), 0, 1), k = 1 - 0.45 * burn; uint32_t body = burn < 0.3 ? 0xffe9e9efu : burn < 0.6 ? 0xff8d8580u : 0xff2c2830u;
            for (int i = 0; i < 8; i++) { double u = i / 8.0, w = (i + 1) / 8.0; pic_line(&c, x + 7 * k + 16 * u, y + 2 - 30 * u * u + 3 * sin(u * 9), x + 7 * k + 16 * w, y + 2 - 30 * w * w + 3 * sin(w * 9), 1.1, 0xff3a3640u); }
            pic_line(&c, x - 5 * k, y, x + 5 * k, y, 6.2 * k, body); pic_blob(&c, x + 3 * k, y + 2.6 * k, x + 7 * k, y + 1.8 * k, 0.6, 0xff55505au); pic_blob(&c, x + 5 * k, y + 5 * k, x + 7.6 * k, y + 4.4 * k, 1.1, 0xff3a86e0u);
            if (t < d) { double u = clampd((t - b) / (0.8 * sec), 0, 1), mx = x + 30 - 22 * u, my = y + 20 - 9 * u; pic_line(&c, mx, my, mx + 12, my + 7, 1.3, 0xffd9b077u); pic_blob(&c, mx, my, mx - 0.6, my + 2.4, 2.4, 0xffff9a20u); pic_blob(&c, mx, my + 0.6, mx, my + 1.6, 1.2, 0xfffff0a0u); }
            else for (int i = 0; i < 6; i++) {          /* flames */
                double z = (i - 2.5) * 3.1 * k, h = (11 + 6 * sin(t * 0.7 + i * 1.9)) * (0.4 + 0.6 * sin(M_PI * clampd(burn + 0.12, 0, 1))) * (1 - fabs(i - 2.5) * 0.16);
                pic_blob(&c, x + z, y + 3, x + z + 1.4 * sin(t * 0.5 + i), y + 3 + h, 3.1, 0xffff6a1au); pic_blob(&c, x + z, y + 3, x + z, y + 3 + h * 0.6, 1.9, 0xffffc030u); }
        }
        break; }
    case UQ_SCAN: {
        if (p->who == WHO_CEN && p->set == SET_CENB) break; int a = (int)(0.8 * sec), e = (int)(3.8 * sec); if (t > e + sec / 3) break;
        for (int i = 0; i < 2; i++) {                    /* the tips of the antennae */
            double x = i ? -22 : -3.6, y = i ? 121 : 126, q = fmod(t * 0.045 + i * 0.5, 1); pic_tint(&c, x - 3, y - 3, 6, 6, 0x901e7e88u); pic_blob(&c, x, y, x, y, 1.7 + 0.6 * sin(t * 0.5 + i), 0xffc9fbffu);
            for (int k = 0; k < 10; k++) { double z = k * 0.6283, l = 4 + 9 * q; pic_blob(&c, x + l * cos(z), y + l * sin(z), x + l * cos(z), y + l * sin(z), 0.75 * (1 - q), 0xff35dff2u); }
        }
        if (t < a || t > e) break; double in = clampd((t - a) / (0.3 * sec), 0, 1) * clampd((e - t) / (0.25 * sec), 0, 1), u = 0.5 - 0.5 * cos((t - a) * 2 * M_PI / (1.5 * sec));
        for (int i = 0; i < 16; i++) { double x = 19 + i * 3.1, l = 3 + i * 3.1 * 0.74 * in, y0 = 96 - i * 1.7; pic_tint(&c, x, y0 - l, 3.1, 2 * l, i % 2 ? 0x7017626au : 0x58124d53u); }        /* the light gets wider, and a line goes up and down in it */
        { double k = (2 * u - 1) * in; for (int i = 0; i < 8; i++) { double x = 20 + i * 6, z = x + 6; pic_blob(&c, x, 96 - (x - 19) * 0.55 + k * (3 + (x - 19) * 0.7), z, 96 - (z - 19) * 0.55 + k * (3 + (z - 19) * 0.7), 0.8, 0xffb8f7ffu); } }
        { static const char *const D[] = { "SCAN", "SCAN.", "SCAN..", "SCAN..." }; pic_text(&c, 24, 132, D[(t / 8) % 4], 1.2, 0xff8ff3ffu); }
        break; }
    case UQ_SLASH: {
        int a = (int)(1.4 * sec), sw = (int)(0.5 * sec), e = a + 6 * sw, k = t - a; double q = k < 0 || t >= e ? 0 : (k % sw) / (double)sw, in = clampd(t / (0.3 * sec), 0, 1) * clampd((e + 1.9 * sec - t) / (0.3 * sec), 0, 1), an = t < a || t >= e ? 1.35 + 0.06 * sin(t * 0.3) : q < 0.4 ? 1.35 + 0.6 * q / 0.4 : q < 0.55 ? 1.95 - (q - 0.4) / 0.15 * 2.2 : -0.25;
        double dx = cos(an), dy = sin(an), u = 3.3;
        for (int pass = 0; pass < 2 && in > 0.05; pass++) for (int i = -3; i < 14; i++) for (int j = -3; j < 4; j++) {        /* hilt, guard and blade, pixel by pixel */
            int guard = i == 1 || (i == 0 && j * j == 4) || (i == 2 && j * j == 9), on = i < 0 ? j == 0 : guard ? 1 : i < 13 ? j * j < 2 && i > 1 : j == 0; if (!on || i > 14 * in) continue;
            int n = (i * 5 + j * 11 + 40) % 3; double x = hx + dx * i * u - dy * j * u, y = hy + dy * i * u + dx * j * u;
            pic_blob(&c, x, y, x, y, pass ? 2 : 3.2, !pass ? INK : i < 0 ? (n ? 0xff6d2a86u : 0xffd87be0u) : guard ? (n ? 0xff5c1f74u : 0xffa838b4u) : j < 0 ? 0xff3a3280u : i < 5 ? 0xffa838b4u : n ? 0xff6a62c8u : 0xff8a6fd6u);
        }
        if (t >= a && t < e && q > 0.42 && q < 0.66) for (int i = 0; i < 11; i++) { double z = 1.8 - i * 0.2; pic_tint(&c, hx + cos(z) * 43 - 2.5, hy + sin(z) * 43 - 2.5, 5, 5, 0x70b48cffu); }
        for (int w = 0; w < 6; w++) {                    /* what flies off every cut, and is sorry */
            double age = (k - (w + 0.5) * sw) / sec; if (age < 0 || age > 1.1) continue;
            for (int i = 0; i < 8; i++) { double vx = 14 + ((i * 37 + w * 23) % 60), vy = 26 + ((i * 53 + w * 31) % 62), x = hx + 30 + vx * age, y = hy + 4 + vy * age - 95 * age * age, r = 1.7 * (1.1 - age); if (y < 2) y = 2; pic_blob(&c, x, y, x - vx * 0.05, y - (vy - 190 * age) * 0.05, r, i % 3 ? 0xffffd23cu : 0xffffffffu); }
            if (w % 2 && age < 0.9) pic_text(&c, hx + 46 + 10 * age, hy + 26 + 16 * age, "MERCY", 1.2, 0xffffe680u);
        }
        break; }
    case UQ_DOUGH: {
        int a = (int)(2.4 * sec), b = (int)(3.4 * sec), d = (int)(4.6 * sec), e = (int)(6.7 * sec), k = t - d, sw = (int)(0.7 * sec);
        if (t < b) {                                    /* the lump grows while he works it, then it glows */
            double g = clampd(t / (2.2 * sec), 0.1, 1), q = t < a ? sin(t * 0.63) * 1.6 : 0, hot = clampd((t - a) / (0.7 * sec), 0, 1), r = 5 + 4.4 * g, x = hx + 5, y = hy + 4; uint32_t col = hot > 0.66 ? 0xffffb040u : hot > 0.33 ? 0xfff0c878u : 0xfff3e6c4u;
            if (hot > 0) { pic_line(&c, ex + er * 0.5, ey + 1, x, y, 1.2 + 0.8 * sin(t * 1.3), 0xffffd21cu); pic_blob(&c, ex + er * 0.5, ey + 1, x, y, 0.8, 0xfffffcc4u); }
            pic_line(&c, x - r * 0.55 - q, y, x + r * 0.55 + q, y, r * 0.72 - q * 0.4, col); pic_blob(&c, x - r * 0.4, y + r * 0.3, x + r * 0.1, y + r * 0.36, 1.1, 0xfffffaeau);
            break; }
        {                                               /* the baguette: straight up, swung down in front of him, then shorter with every bite */
            double q = k < 0 ? 0 : (k % sw) / (double)sw, L = t < b + sec / 4 ? 46.0 * (t - b) / (sec / 4) : 46, an = t < d ? 1.45 : t < e ? (q < 0.4 ? 1.45 + 0.5 * q / 0.4 : q < 0.55 ? 1.95 - (q - 0.4) / 0.15 * 2.0 : -0.05) : 2.2, x = hx, y = hy; if (L < 4) L = 4;
            if (t >= e) { int bite = clampd((t - e) / (0.4 * sec), 0, 4); L = 40 - 6 * bite; if (t >= 8.2 * sec) { an = 1.2; L = 16; } else { an = 0.35; x = ex + er * 0.7; y = ey - er * 0.5; } }
            double dx = cos(an), dy = sin(an), x0 = x - dx * (t >= e && t < 8.2 * sec ? 0 : 7), y0 = y - dy * (t >= e && t < 8.2 * sec ? 0 : 7);
            pic_line(&c, x0, y0, x0 + dx * L, y0 + dy * L, 4.6, 0xffc8842eu); pic_blob(&c, x0 - dy * 1.4, y0 + dx * 1.4, x0 + dx * L - dy * 1.4, y0 + dy * L + dx * 1.4, 2.5, 0xffdea24cu);
            for (double w = 5; w < L - 3; w += 8) pic_blob(&c, x0 + dx * (w - 1.6) - dy * 3, y0 + dy * (w - 1.6) + dx * 3, x0 + dx * (w + 1.6) + dy * 2, y0 + dy * (w + 1.6) - dx * 2, 1.1, 0xfff6deaau);
            if (t >= e) pic_blob(&c, x0, y0, x0, y0, 3.4, 0xfffbeec8u);
            if (t >= d && t < e && q > 0.42 && q < 0.62) for (int i = 0; i < 9; i++) { double z = 1.8 - i * 0.2; pic_tint(&c, x + cos(z) * 44 - 2, y + sin(z) * 44 - 2, 4, 4, 0x60fff4d0u); }
        }
        break; }
    case UQ_SHRIMP: {
        double bx = 33, mx = ex + 7, my = ey - 4; int k = (t - 2 * sec) / (int)(1.3 * sec), q = (t - 2 * sec) % (int)(1.3 * sec); double in = clampd(t / (0.4 * sec), 0, 1) * clampd((11.5 * sec - t) / (0.3 * sec), 0, 1); if (in < 0.1) break;
        for (int i = 0; i < (t < 2 * sec ? 5 : 5 - k - 1); i++) uq_shrimp(&c, bx - 6 + i * 4 - (i > 2 ? 10 : 0), 18 * in + (i > 2 ? 4 : 0), 0.6 + i * 0.7, in);      /* heaped up in the bucket */
        for (int pass = 0; pass < 2; pass++) for (int i = 0; i <= 8; i++) { double w = (7.4 + i * 0.45) * in; pic_blob(&c, bx - w, (3 + i * 1.7) * in, bx + w, (3 + i * 1.7) * in, pass ? 1.4 : 2.9, pass ? i == 5 || i == 6 ? 0xfff4f4f0u : 0xff4a90d8u : INK); }
        if (t >= 2 * sec && k < 5) {                    /* the one in the air */
            double T = 0.8 * sec, u = q / T, sx = bx, sy = 22, top = k == 4 ? 60 : 34; if (k == 4 && u >= 1) { double w = q - T; if (my - 0.35 * w * w > 0) uq_shrimp(&c, mx + 9 + w * 0.6, my + 8 - 0.35 * w * w, 1 + w * 0.3, 1); else uq_shrimp(&c, bx + 21, 5, 0, 1); }
            else if (u < 1) uq_shrimp(&c, sx + (mx + (k == 4 ? 9 : 0) - sx) * u, sy + (my + (k == 4 ? 8 : 0) - sy) * u + top * 4 * u * (1 - u), u * 9, 1);
        } else if (k >= 5) uq_shrimp(&c, bx + 21, 5, 0, in);
        break; }
    case UQ_SUNDAE:
        if (t < 5 * sec) {                              /* the glass, and a scoop more every half second */
            static const uint32_t SC[] = { 0xfffff0cfu, 0xffff9ec4u, 0xff8ad9a0u }; double x = hx + 3, y = hy + 3; int n = t / (sec / 2) - 1; if (n > 3) n = 3; if (t > 4 * sec) n = t > 4.6 * sec ? 0 : 1;
            pic_line(&c, x - 4, y - 9, x + 4, y - 9, 1.6, 0xffdfeef8u); pic_line(&c, x, y - 8, x, y - 4, 1.6, 0xffdfeef8u); pic_line(&c, x - 4, y - 2, x + 4, y - 2, 3.4, 0xffc4e2f4u); pic_line(&c, x - 6, y + 2, x + 6, y + 2, 2.4, 0xffdfeef8u);
            for (int i = 0; i < n; i++) pic_disc(&c, x + (i == 0 ? -3.6 : i == 1 ? 3.6 : 0), y + (i < 2 ? 6 : 11), 4.4, SC[i]);
            if (n == 3) { pic_line(&c, x - 3, y + 14, x + 3, y + 14, 1.6, 0xff5a3420u); if (t > 2.2 * sec) { pic_disc(&c, x, y + 17.4, 2.1, 0xffe0243cu); pic_line(&c, x, y + 19, x + 2, y + 22, 0.6, 0xff3a8a30u); } pic_line(&c, x + 5, y + 8, x + 10, y + 17, 1.4, 0xffffffffu); pic_disc(&c, x + 9.4, y + 18.2, 1.5, 0xffffffffu); pic_disc(&c, x + 11.2, y + 17, 1.5, 0xffffffffu); }      /* a bone in it */
        } else if (t < 8 * sec) for (int i = 0; i < 8; i++) {      /* a wave of bones, out from the middle and down again */
            double x = (i < 4 ? i - 4 : i - 3) * 15.0, a = (t - 5 * sec) / (double)sec * 2.4 - fabs(x) * 0.02, h = 30 * fmax(0, sin(a * M_PI / 1.5)); if (a < 0 || h < 3) continue;
            pic_line(&c, x, 0, x, h, 2.2, 0xffffffffu); pic_disc(&c, x - 1.9, h + 1.4, 2.1, 0xffffffffu); pic_disc(&c, x + 1.9, h + 1.4, 2.1, 0xffffffffu);
        }
        break;
    case UQ_KAO: {
        static const char *const K[] = { "(^_^)", "(^.^)", "(^o^)", "(>_<)", "(^-^)", "(o_o)", "(^x^)", "(-_-)", "=(^.^)=", "(o.o)" };
        static const uint32_t R[] = { 0xffffd6efu, 0xfffff4c8u, 0xffd2f0ffu, 0xffdcffd8u };
        if (t < 8 * sec) {                              /* the bunny, hugged tight */
            double x = t < 7 * sec ? hx + 5 : hx + 1, y = t < 7 * sec ? fmax(hy - 9, 13) : hy - 4, w = 1.2 * sin(t * 0.15); uint32_t W = 0xfff7f6f8u, k = 0xffffb4e8u;
            pic_line(&c, x - 3, y + 15, x - 6 + w, y + 28, 2.6, W); pic_line(&c, x + 3, y + 15, x + 9 + w, y + 25, 2.6, W); pic_blob(&c, x - 3.6, y + 18, x - 5.6 + w, y + 26, 1, k); pic_blob(&c, x + 4, y + 17.6, x + 8 + w, y + 24, 1, k);
            pic_line(&c, x - 3, y - 7, x - 5, y - 10, 2.6, W); pic_line(&c, x + 3, y - 7, x + 5, y - 10, 2.6, W); pic_line(&c, x, y - 3, x, y + 1, 5, W); pic_blob(&c, x, y - 4, x, y - 1, 2.8, k);
            pic_line(&c, x - 5, y + 1, x - 8, y - 3, 2, W); pic_line(&c, x + 5, y + 1, x + 8, y - 3, 2, W);
            pic_line(&c, x - 1.6, y + 10, x + 1.6, y + 10, 6.6, W); pic_blob(&c, x - 3, y + 11, x - 3, y + 12, 1.1, INK); pic_blob(&c, x + 3, y + 11, x + 3, y + 12, 1.1, INK); pic_blob(&c, x - 1, y + 7.6, x + 1, y + 7.6, 0.5, INK);
        }
        if (t > sec / 2 && t < 9 * sec) for (int i = 0; i < 3; i++) {      /* and the faces float away */
            int life = 3 * sec, a = t - sec / 2 + i * sec, n = a / life; double q = (double)(a % life) / life; const char *f = K[(n * 3 + i * 7) % 10]; int len = (int)strlen(f);
            if (t - a % life < sec / 2 - 1) continue;
            double x = ex + (i - 1) * 40 + 3 * sin(a * 0.08), y = ey + er + (i == 1 ? 22 : 6) + 22 * q, z = q < 0.1 ? q * 10 : q > 0.9 ? (1 - q) * 10 : 1, w = (len * 4 * 2 + 5) / 2 * z;
            if (z < 0.3) continue;
            pic_line(&c, x - w + 5 * z, y, x + w - 5 * z, y, 7.5 * z, R[(n + i) % 4]); if (z > 0.95) pic_text(&c, x, y, f, 2, INK);
        }
        break; }
    case UQ_SONG: {
        static const uint32_t R[] = { 0xff4a5cffu, 0xff28c8c0u, 0xffff8a3cu, 0xffffd81eu };
        int sing = t >= 5 * sec;
        if (!sing) {                                    /* the laptop on his lap, with the song on the screen */
            double lx = hx + 6, ly = fmax(hy - 5, 4), bx = ex + 6, by = fmin(ey + er + 18, 144), k = clampd((t - 0.5 * sec) / (4.0 * sec), 0, 1);
            pic_line(&c, lx - 18, ly, lx + 12, ly, 3, 0xff3a3e4cu); pic_line(&c, lx + 12, ly, lx + 24, ly + 28, 3.5, 0xff3a3e4cu); pic_line(&c, lx + 12, ly + 4, lx + 21, ly + 26, 1.2, 0xff28c8c0u);
            if ((t / 3) % 2) pic_disc(&c, lx - 8, ly + 4, 2.6, 0xffffc89cu);
            pic_box(&c, bx - 32, by - 11, 64, 22, 0xff14181cu);
            for (int i = 0; i < 16; i++) { double h = 2 + 7 * fabs(sin(i * 1.7 + 0.4) * cos(i * 0.6)); if (i < k * 16) h *= 0.75 + 0.25 * sin(t * 0.5 + i); pic_line(&c, bx - 28 + i * 3.7, by - h, bx - 28 + i * 3.7, by + h, 1.7, i < k * 16 ? R[i / 4] : 0xff3a4048u); }
        } else {                                        /* and then he sings it */
            pic_line(&c, hx, hy - 1, hx + 5, hy + 9, 2.6, 0xff3a3e4cu); pic_disc(&c, hx + 6, hy + 11, 3.8, INK); pic_disc(&c, hx + 6, hy + 11, 2.9, 0xffb8bcc8u);
        }
        for (int i = 0; i < (sing ? 6 : 2); i++) {      /* notes on their way up */
            double q = fmod(t * (sing ? 1.2 : 0.8) + i * 23, 60) / 60, x = ex + (i & 1 ? 1 : -1) * (er + 12 + 9 * q + 2.5 * (i % 3)) + 2.5 * sin(t * 0.2 + i), y = ey - 6 + 30 * q, z = 1 - 0.5 * q; uint32_t cl = R[(i + t / 40) % 4];
            if (t < sec / 2 || t > 9 * sec) continue;
            for (int o = 1; o >= 0; o--) { uint32_t v = o ? INK : cl; double g = o * 1.1; pic_disc(&c, x, y, 3 * z + g, v); pic_line(&c, x + 2.4 * z, y, x + 2.4 * z, y + 11 * z, 1.4 * z + g, v); pic_line(&c, x + 2.4 * z, y + 11 * z, x + 7 * z, y + 8 * z, 1.8 * z + g, v); }
        }
        break; }
    case UQ_RAVE: {
        static const uint32_t R[] = { 0xffff4a3cu, 0xffffd81eu, 0xff3ade5eu, 0xff28b4ffu, 0xffd05cffu };
        double drop = t - 3.0 * sec, k = fmin(1, t / (0.4 * sec)); int beat = (int)(t * 170 / 60 / sec);
        if (drop >= 0 && t < 7.4 * sec) {
            for (int i = 0; i < 7; i++) { double a = (i - 3) * 0.36 + 0.13 * sin(t * 0.11), x = sin(a), y = cos(a); int on = (i + beat) % 2; for (int q = 0; q < 6; q++) { double r = 66 + q * 11, z = on ? 1.1 + q * 0.55 : 0.8 + q * 0.2; pic_blob(&c, x * r * 0.95, 44 + y * r, x * r * 0.95, 44 + y * r, z, R[(i + beat / 2) % 5]); } }          /* lights */
            for (int i = -1; i <= 1; i += 2) { double gx = i > 0 ? hx : -hx, w = 0.5 * sin(t * 0.7 + i), top = 17; uint32_t cl = R[(beat + (i > 0 ? 2 : 0)) % 5]; pic_line(&c, gx, hy, gx + top * sin(w + i * 0.3), hy + top * cos(w + i * 0.3), 3.4, INK); pic_line(&c, gx, hy, gx + top * sin(w + i * 0.3), hy + top * cos(w + i * 0.3), 2.2, cl); }      /* glow sticks */
        }
        if (t < 3 * sec && k > 0.5) {                   /* the decks, on a stand in front of him */
            double y = 34 * k, sp = t * 0.5; pic_line(&c, -20, y, -26, 2, 2, 0xff5a5a68u); pic_line(&c, 34, y, 40, 2, 2, 0xff5a5a68u);
            pic_box(&c, -28, y, 70, 9, 0xff34303eu);
            for (int i = 0; i < 2; i++) { double x = i ? 27 : -13; for (int o = 1; o >= 0; o--) pic_blob(&c, x - 6, y + 11, x + 6, y + 11, 3.4 + 1.2 * o, o ? INK : 0xff1a1a22u); pic_blob(&c, x + 5 * cos(sp * (i ? 1 : -1)), y + 11 + 1.4 * sin(sp * (i ? 1 : -1)), x + 5 * cos(sp * (i ? 1 : -1)), y + 11 + 1.4 * sin(sp * (i ? 1 : -1)), 1.1, R[i * 3]); }
            for (int i = 0; i < 5; i++) pic_blob(&c, 1 + i * 3, y + 4, 1 + i * 3, y + 4, 0.9, R[(i + beat) % 5]);
            pic_blob(&c, -18, y + 4.5, -18, y + 4.5, 2.6, 0xffffd81eu);
        }
        for (int i = 0; i < 4; i++) { double q = fmod(t * 1.1 + i * 17, 68) / 68, x = (i & 1 ? 1 : -1) * (er + 14 + 12 * q + i * 3); if (t > sec && t < 7.4 * sec) pic_text(&c, x, ey + 26 * q + (i & 2 ? 6 : 0), i % 3 ? "NA" : "!", 2.6 - 0.7 * q, R[(i + (int)(t / 20)) % 5]); }
        break; }
    case UQ_LISTEN: {                                   /* a speaker on the floor, jumping to its own beat until it is kicked */
        double T = 4.62 * sec, v = (t - T) / sec, x = 42, y = 0, a = 0, sq = t > sec / 3 && v < 0 ? 1.5 * fabs(sin(t * M_PI / (sec / 4.0))) : 0;
        if (v > 0) { double T1 = 0.92; x += 130 * fmin(v, 2.2); a = -7 * fmin(v, 1.5); y = v < T1 ? 230 * v - 250 * v * v : fabs(sin((v - T1) * 5)) * 22 * fmax(0, 1 - (v - T1)); if (v > 1.5) a = -7 * 1.5; }
        if (t > 7 * sec) break;
        double ca = cos(a), sa = sin(a), cy = 15 + y;
#define SP(u, w) x + (u) * ca - (w) * sa, cy + (u) * sa + (w) * ca
        pic_blob(&c, SP(-5, -7), SP(-5, 7 + sq), 6.6, INK); pic_blob(&c, SP(5, -7), SP(5, 7 + sq), 6.6, INK); pic_blob(&c, SP(-5, -7), SP(-5, 7 + sq), 5.4, 0xff3a3340u); pic_blob(&c, SP(5, -7), SP(5, 7 + sq), 5.4, 0xff3a3340u); pic_blob(&c, SP(0, -7), SP(0, 7 + sq), 5.4, 0xff3a3340u);
        pic_blob(&c, SP(0, -4), SP(0, -4), 6 + sq * 0.6, INK); pic_blob(&c, SP(0, -4), SP(0, -4), 4.6 + sq * 0.6, 0xff8c8c96u); pic_blob(&c, SP(0, -4), SP(0, -4), 1.8, INK); pic_blob(&c, SP(0, 7), SP(0, 7), 3, INK); pic_blob(&c, SP(0, 7), SP(0, 7), 1.8, 0xff8c8c96u);
#undef SP
        if (t > sec / 3 && v < 0) for (int i = 0; i < 3; i++) { double k = fmod(t * 0.9 + i * 14, 42), nx = x + (i - 1) * 13 + 4 * sin(k * 0.3), ny = 34 + k; uint32_t nc = i == 1 ? 0xffb8d048u : 0xff9a7a3cu; pic_disc(&c, nx, ny, 2.2, nc); pic_blob(&c, nx + 1.9, ny, nx + 1.9, ny + 8, 0.7, nc); pic_blob(&c, nx + 1.9, ny + 8, nx + 5, ny + 5, 0.7, nc); }
        break; }
    case UQ_BOP:
        for (int i = 0; i < 2; i++) { double k = fmod(t * 0.9 + i * 19, 38), x = ex + (i ? 34 : -34) + 4 * sin(k * 0.25), y = fmin(ey + 4, 100) + k * 0.8; uint32_t nc = i ? 0xffffcf4au : 0xff6fd2ffu; pic_disc(&c, x, y, 2.2, nc); pic_blob(&c, x + 1.9, y, x + 1.9, y + 8, 0.7, nc); pic_blob(&c, x + 1.9, y + 8, x + 5, y + 6, 0.8, nc); }
        break;
    case UQ_ROBUX: {
        double cx = -40, cy = 9;                         /* a green six-sided coin with a square hole, on edge */
        for (int o = 1; o >= 0; o--) for (int i = 0; i < 6; i++) { double a = (i + 0.5) * M_PI / 3, b = a + M_PI / 3; pic_blob(&c, cx + 5 * cos(a), cy + 5 * sin(a), cx + 5 * cos(b), cy + 5 * sin(b), 2 + 1.3 * o, o ? INK : 0xff3fbf5fu); }
        pic_blob(&c, cx, cy, cx, cy, 4.4, 0xff3fbf5fu); pic_fill(&c, cx - 1.8, cy - 1.8, 3.6, 3.6, INK);
        if ((t / 6) % 4 == 0) { pic_blob(&c, cx - 9, cy + 9, cx - 5, cy + 9, 0.7, 0xffffffffu); pic_blob(&c, cx - 7, cy + 7, cx - 7, cy + 11, 0.7, 0xffffffffu); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind == 20) {                    /* a slice of bread */
            double x = p->bit[i].x, y = p->bit[i].y + 3;
            pic_box(&c, x - 4.5, y - 5, 9, 8, 0xffb9743au); pic_disc(&c, x - 2.6, y + 4, 2.6, 0xffb9743au); pic_disc(&c, x + 2.6, y + 4, 2.6, 0xffb9743au);
            pic_fill(&c, x - 4.5, y - 5, 9, 9, 0xffb9743au); pic_fill(&c, x - 3.2, y - 3.8, 6.4, 8.4, 0xfff3d9a4u);
        }
        pic_box(&c, 30, 1, 30, 22, 0xffc99655u); pic_fill(&c, 30, 18, 30, 5, 0xff5a3d1eu); pic_line(&c, 29, 23, 22, 28, 1.6, 0xffd9aa6cu); pic_line(&c, 61, 23, 68, 28, 1.6, 0xffd9aa6cu); pic_text(&c, 45, 9, "RO?", 1.4, INK);
        break; }
    case UQ_PRESS: {
        int k = t / (2 * sec), q = t % (2 * sec) - sec / 2;
        if (k < 3 && q >= 0 && q < sec / 3) for (int d = -3; d <= 3; d++) { double a = M_PI / 2 + d * 0.42, r = 36 + q * 0.8; pic_line(&c, ex + r * cos(a), ey - 16 + r * sin(a), ex + (r + 5) * cos(a), ey - 16 + (r + 5) * sin(a), 1, 0xffffd84cu); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) {
            static const uint32_t col[3] = { 0xffff5a78u, 0xff4cc8ffu, 0xffffd84cu }; UqBit *b = &p->bit[i];
            if (b->kind < 24) { double w = 1.8 * sin(t * 0.5 + i); pic_blob(&c, b->x - w, b->y, b->x + w, b->y + 1.6, 1.3, col[b->kind - 21]); continue; }
            for (int o = 1; o >= 0; o--) for (int n = 0; n < 7; n++) pic_blob(&c, b->x - 7 + n * 0.4, b->y + n, b->x + 7 - n * 1.6, b->y + n, 1.2 + 1.3 * o, o ? INK : 0xffffc83cu);      /* a wedge of cheese */
            pic_blob(&c, b->x - 3, b->y + 1.6, b->x - 3, b->y + 1.6, 1.3, 0xffd9961eu); pic_blob(&c, b->x + 1.6, b->y + 3, b->x + 1.6, b->y + 3, 1, 0xffd9961eu);
        }
        break; }
    case UQ_SOULS:
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind == 19) {
            UqBit *b = &p->bit[i]; double k = 1.6 * clampd(hypot(ex - b->x, ey - 11 - b->y) / 34, 0.3, 1), w = 1.6 * sin(t * 0.4 + i);       /* they get smaller on the way in */
            for (int q = 0; q < 2; q++) { double o = q ? 0 : 1.2; uint32_t cl = q ? 0xffc8f4ffu : 0xff3a7f9cu;
                pic_blob(&c, b->x, b->y, b->x, b->y - 6 * k, 5 * k + o, cl); pic_blob(&c, b->x, b->y - 6 * k, b->x + w, b->y - 14 * k, 2.4 * k + o, cl); }
            if (k > 0.8) for (int q = -1; q <= 1; q += 2) pic_blob(&c, b->x + q * 2 * k, b->y + 0.4 * k, b->x + q * 2 * k, b->y - 0.8 * k, 0.8 * k, 0xff16303cu);
        }
        break;
    case UQ_TV: {
        double x = 46, y = 8; static const uint32_t col[] = { 0xffe8584au, 0xfff29a3cu, 0xff58b46cu, 0xff5a86e0u };
        for (int d = -1; d <= 1; d += 2) { pic_line(&c, x + 18 + d * 9, y - 1, x + 18 + d * 13, 2, 1.4, 0xff6b4a30u); pic_line(&c, x + 18, y + 31, x + 18 + d * 9, y + 43, 0.6, 0xffc8ccd4u); }
        pic_box(&c, x, y, 36, 30, 0xff8a5f3cu); pic_box(&c, x + 3, y + 5, 24, 21, (t / (sec * 3 / 2)) % 2 ? 0xffbfe4f8u : 0xfff6dca0u);
        pic_fill(&c, x + 3, y + 5, 24, 5, 0xfff4f7fau);                              /* snow, and four little round things bobbing about */
        for (int i = 0; i < 4; i++) { double bx = x + 6.4 + i * 5.7, by = y + 10 + (((t / 4 + i) % 3) == 0 ? 1.6 : 0); pic_blob(&c, bx, by, bx, by + 1, 2.3, col[i]); pic_blob(&c, bx, by + 4.6, bx, by + 4.6, 2, 0xfff3cfa8u); }
        pic_disc(&c, x + 31.6, y + 22, 1.2, 0xffe6e0d4u); pic_disc(&c, x + 31.6, y + 15, 1.2, 0xffe6e0d4u);
        break; }
    case UQ_BOGO: {
        double by = fmin(ey + er + 10, 146 - 42), bx = -38; int v[9]; for (int i = 0; i < 9; i++) v[i] = i + 1;
        for (int i = 8; i > 0; i--) { int j = (int)(ms_hash(i, p->uq_ph + 11) % (unsigned)(i + 1)), q = v[i]; v[i] = v[j]; v[j] = q; }
        int ok = 1; for (int i = 0; i < 8; i++) if (v[i] > v[i + 1]) ok = 0; if (ok) { v[0] = 9; v[8] = 1; }
        pic_box(&c, bx, by, 76, 40, 0xff14181cu);
        for (int i = 0; i < 9; i++) pic_fill(&c, bx + 3 + i * 7.9, by + 3, 6.6, v[i] * 3.7, t >= 5 * sec ? 0xffe0505cu : 0xff6cc8f0u);
        break; }
    case UQ_ICE: {
        double top = fmin(ey + er + 14, 132), h = top * clampd((t - sec / 2) / (1.5 * sec), 0, 1), sh = t > 3 * sec ? ((t / 2) % 2 ? 1.6 : -1.6) : 0, w = 35;
        if (t < 4 * sec && h > 3) {
            pic_tint(&c, sh - w, 0, 2 * w, h, 0xff8fd8f8u);
            pic_blob(&c, sh - w, 1, sh - w, h, 1.3, INK); pic_blob(&c, sh + w, 1, sh + w, h, 1.3, INK); pic_blob(&c, sh - w, h, sh + w, h, 1.3, INK); pic_blob(&c, sh - w, 1, sh + w, 1, 1.3, INK);
            if (h > 30) { pic_blob(&c, sh - w + 5, h - 6, sh - w + 5, h - 22, 1.3, 0xffffffffu); pic_blob(&c, sh - w + 10, h - 6, sh - w + 10, h - 12, 1.1, 0xffffffffu); }
            if (t > 3 * sec) { pic_blob(&c, sh + 4, h, sh - 4, h - 22, 0.8, 0xffffffffu); pic_blob(&c, sh - 4, h - 22, sh + 12, h - 44, 0.8, 0xffffffffu); pic_blob(&c, sh + 12, h - 44, sh + 2, h - 66, 0.8, 0xffffffffu); pic_blob(&c, sh + 12, h - 44, sh + w, h - 52, 0.8, 0xffffffffu); }
        }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) {
            UqBit *b = &p->bit[i];
            if (b->kind == 17) pic_line(&c, b->x - 2, b->y - 1, b->x + 2, b->y + 1.5, 2.2, i % 2 ? 0xffb8e8fcu : 0xff8fd8f8u);
            else for (int k = 0; k < 3; k++) { double a = k * M_PI / 3 + 0.3; pic_blob(&c, b->x - 3 * cos(a), b->y - 3 * sin(a), b->x + 3 * cos(a), b->y + 3 * sin(a), 0.7, 0xffe4f6ffu); }
        }
        break; }
    case UQ_CHEESE: {
        double w = 24 - p->uq_ph * 4.8;
        if (w > 1) {
            for (double q = 0; q <= w; q += 0.5) pic_blob(&c, hx - 3 + q, hy - 4, hx - 3 + q, hy - 4 + 4 + q * 0.5, 2, INK);
            for (double q = 0; q <= w; q += 0.5) pic_blob(&c, hx - 3 + q, hy - 4, hx - 3 + q, hy - 4 + 4 + q * 0.5, 0.8, 0xffffcf3cu);
            if (w > 8) pic_blob(&c, hx + 2, hy - 1, hx + 2, hy - 1, 1.5, 0xffd99a1cu); if (w > 15) pic_blob(&c, hx + 9, hy + 2, hx + 9, hy + 2, 2, 0xffd99a1cu);
        }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) pic_disc(&c, p->bit[i].x, p->bit[i].y, 1.4, 0xffffcf3cu);
        break; }
    case UQ_COCO: {
        double x0 = 12, x1 = 40, y0 = 58;
        for (int i = 0; i < 3; i++) {                   /* a shower: each one goes up on a true arc and comes straight back across */
            if (i == 2 && p->uq_ph) { pic_disc(&c, p->uq_len, p->uq_a, 6.5, 0xffab6f38u); pic_disc(&c, p->uq_len + 1.4, p->uq_a + 2.4, 0.7, INK); pic_disc(&c, p->uq_len - 1.6, p->uq_a + 2.4, 0.7, INK); continue; }
            double x, y; int half = sec * 3 / 5, k = (t + i * half * 2 / 3) % (2 * half); double q = (k % half) / (double)half;
            x = k < half ? x0 + (x1 - x0) * q : x1 - (x1 - x0) * q; y = y0 + 4 * q * (1 - q) * 62;
            if (p->uq_ph) { x = 30 + i * 14; y = 7; }
            pic_disc(&c, x, y, 6.5, 0xffab6f38u); pic_blob(&c, x - 2.6, y - 3, x - 3, y + 2, 0.7, 0xff7f4d22u); for (int d = -1; d <= 1; d++) pic_blob(&c, x + d * 2, y + 3 - (d == 0) * 2.4, x + d * 2, y + 3 - (d == 0) * 2.4, 0.9, INK);
        }
        break; }
    case UQ_MILK: {
        double tip = t >= sec && t < 4 * sec ? 6 : 0;   /* tipped up towards the mouth while drinking */
        pic_box(&c, hx - 7, hy - 7, 15, 19, 0xfff6f8fcu); pic_fill(&c, hx - 7, hy - 7, 15, 5, 0xff4a7fd0u);
        pic_line(&c, hx - 5 - tip * 0.3, hy + 15 + tip * 0.3, hx + 6 - tip * 0.3, hy + 15, 1.8, 0xff4a7fd0u);
        pic_text(&c, hx + 0.5, hy + 4, "MILK", 1, 0xff28406cu);
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind) pic_disc(&c, p->bit[i].x, p->bit[i].y, 1.5, 0xffffffffu);
        break; }
    case UQ_IPOD: {
        double g = uq_headr(p) * 0.9, sd = hx < ex ? -1 : 1;                 /* white wires from the ears down to a mango-coloured player */
        pic_blob(&c, ex + sd * g, ey - 2, hx, hy + 4, 0.6, 0xffffffffu); pic_disc(&c, ex + sd * g, ey - 2, 1.6, 0xffffffffu);
        pic_box(&c, hx - 5, hy - 7, 11, 18, 0xffffa62cu); pic_fill(&c, hx - 3, hy + 2.5, 7, 6, 0xffdff4e0u); pic_disc(&c, hx + 0.5, hy - 2.6, 2.6, 0xfffff4dcu); pic_blob(&c, hx + 3, hy + 13, hx + 6, hy + 15, 1.4, 0xff4fae3cu);
        for (int i = 0; i < 3; i++) { double k = fmod(t * 0.8 + i * 13, 39), x = ex + (i - 1) * 24 + 4 * sin(k * 0.25), y = fmin(ey + g, 110) + k * 0.8; uint32_t nc = i == 1 ? 0xffffb03cu : 0xffff8ab0u; pic_disc(&c, x, y, 2, nc); pic_blob(&c, x + 1.8, y, x + 1.8, y + 8, 0.7, INK); pic_blob(&c, x + 1.8, y + 8, x + 5, y + 6, 0.8, INK); }
        break; }
    case UQ_FISH: {
        int bite = 3 * sec, up = bite + sec / 2, got = up + sec * 2 / 3;
        double tx = hx + 34, ty = hy + 26, wx = uq_hx(p, XF_ANIM(AN_HOLD, 0)) + 42; if (wx > 80) wx = 80;
        if (t < got) { pic_line(&c, wx - 13, 2.5, wx + 13, 2.5, 2.2, 0xff4aa8e0u); pic_blob(&c, wx - 8, 3.4, wx - 1, 3.4, 0.7, 0xffc8ecffu); }
        pic_line(&c, hx - 7, hy - 6, tx, ty, 1.1, 0xffa8743cu); pic_disc(&c, hx + 2, hy - 1, 2.6, 0xffd8d8e2u);
        if (t < up) {                                   /* line and float */
            double y = t < sec / 3 ? hy : 6 + (t >= bite ? -2.5 + 2 * sin(t * 1.3) : 0.8 * sin(t * 0.12));
            pic_blob(&c, tx, ty, wx, y + 4, 0.5, 0xfff0f0f4u); pic_disc(&c, wx, y, 2.8, 0xffe8404cu); pic_blob(&c, wx, y + 2.4, wx, y + 3, 1.6, 0xffffffffu);
            if (t >= bite) pic_text(&c, ex, fmin(ey + er + 16, 142), "!", 3.2, 0xffffe04cu);
        } else {                                        /* up it comes, on an arc, and hangs from the rod */
            double k = clampd((t - up) / (double)(got - up), 0, 1), fx = wx + (tx - wx) * k, fy = 4 + (ty - 20 - 4) * k + 70 * k * (1 - k), w = 1.6 * sin(t * 0.5);
            pic_blob(&c, tx, ty, fx, fy + 7, 0.5, 0xfff0f0f4u);
            if (p->uq_a < 1) { pic_line(&c, fx, fy + 4, fx, fy - 4, 3.2, 0xff7a5234u); pic_line(&c, fx, fy - 5, fx + 7, fy - 5, 2.6, 0xff7a5234u); }
            else {
                uint32_t col = p->uq_a < 2 ? 0xff5ab4e8u : p->uq_a < 3 ? 0xfff09a3cu : (t / 4) % 2 ? 0xffc86cffu : 0xffffd84cu;
                pic_line(&c, fx + w, fy - 9, fx + w - 4, fy - 14, 1.6, col); pic_line(&c, fx + w, fy - 9, fx + w + 4, fy - 14, 1.6, col);
                pic_line(&c, fx, fy + 3, fx + w * 0.5, fy - 5, 4.6, col); pic_disc(&c, fx + 1.6, fy + 3, 0.6, 0xffffffffu);
                if (p->uq_a >= 3) for (int i = 0; i < 4; i++) { double a = t * 0.15 + i * 1.57; pic_blob(&c, fx + 15 * cos(a), fy + 15 * sin(a), fx + 18 * cos(a), fy + 18 * sin(a), 0.8, 0xfffff2a0u); }
            }
        }
        break; }
    case UQ_MINES: {
        int end = (int)(4.5 * sec), lost = t >= end && p->uq_b;
        double lx = uq_hx(p, F_SIT) + 6, ly = fmax(uq_hy(p, F_SIT) - 5, 4), cs = 8, bw = MS_W * cs, bh = MS_H * cs, bx = -bw / 2, by = fmin(uq_heady(p, F_SIT) + er + 12, 144 - bh);
        if (t < end) { pic_line(&c, lx - 18, ly, lx + 12, ly, 3, 0xffb8bcc8u); pic_line(&c, lx + 12, ly, lx + 24, ly + 28, 3.5, 0xffb8bcc8u); }
        else by = 144 - bh;
        pic_box(&c, bx, by, bw, bh, 0xff8a8e98u);
        for (int y = 0; y < MS_H; y++) for (int x = 0; x < MS_W; x++) {
            static const uint32_t ink[] = { 0, 0xff2a5ce0u, 0xff208a3cu, 0xffd83030u };
            double qx = bx + x * cs, qy = by + y * cs, at = sec * 0.4 + (ms_hash(y * MS_W + x, p->uq_ph + 7) % 1000) / 1000.0 * (end - sec * 0.5);
            int mine = ms_mine(x, y, p->uq_ph), n = ms_near(x, y, p->uq_ph), open = t >= at;
            pic_fill(&c, qx + 0.5, qy + 0.5, cs - 1, cs - 1, lost && mine ? 0xffe04040u : open && !mine ? 0xffe6e6eau : 0xffb4b8c2u);
            if (lost && mine) pic_blob(&c, qx + cs / 2, qy + cs / 2, qx + cs / 2, qy + cs / 2, 2.2, INK);
            else if (open && mine) { pic_blob(&c, qx + 3.4, qy + 1.6, qx + 3.4, qy + 6.4, 0.5, INK); pic_fill(&c, qx + 3.6, qy + 3.8, 3, 2.8, 0xffe03038u); }
            else if (open && n) { char d[2] = { (char)('0' + (n > 3 ? 3 : n)), 0 }; pic_text(&c, qx + cs / 2, qy + cs / 2, d, 1, ink[n > 3 ? 3 : n]); }
        }
        break; }
    case UQ_PJSK: {
        double x = hx + 5, y = hy + 2, a = 0;
        if (p->uq_ph >= 3) { x = p->uq_a; y = p->uq_b; a = p->uq_ph == 3 ? t * 0.55 : 0; }
        if (p->uq_ph >= 3) { double ca = cos(a) * 11, sa = sin(a) * 11; pic_line(&c, x - ca, y - sa, x + ca, y + sa, 4, 0xff33363eu); pic_blob(&c, x - ca * 0.8, y - sa * 0.8, x + ca * 0.8, y + sa * 0.8, 2.2, p->uq_ph == 4 ? 0xff20242cu : 0xff6ce0e8u); break; }
        pic_box(&c, x - 15, y - 8, 30, 21, 0xff33363eu); pic_fill(&c, x - 13, y - 6, 26, 17, p->uq_ph == 2 ? 0xff5a1c2cu : 0xff1c1c4cu);
        if (p->uq_ph == 0) {                            /* notes falling down four lanes onto the line */
            static const uint32_t nc[] = { 0xff6ce0e8u, 0xffff8ac8u, 0xffffe04cu, 0xff8cf08cu };
            pic_fill(&c, x - 13, y - 4, 26, 1, 0xffffffffu);
            for (int i = 0; i < 5; i++) { int k = t + i * sec / 5, lane = (int)(ms_hash(k / sec * 5 + i, 3) % 4); double q = (k % sec) / (double)sec; pic_fill(&c, x - 12.5 + lane * 6.5, y + 9 - q * 14, 5.4, 2, nc[lane]); }
            for (int i = 0; i < 3; i++) { double k = fmod(t * 0.7 + i * 12, 36); pic_disc(&c, x - 10 + i * 11 + 3 * sin(k * 0.3), y + 20 + k, 1.6, nc[i]); pic_blob(&c, x - 8.6 + i * 11 + 3 * sin(k * 0.3), y + 20 + k, x - 8.6 + i * 11 + 3 * sin(k * 0.3), y + 26 + k, 0.6, INK); }
        } else pic_text(&c, x, y + 2.5, p->uq_ph == 1 ? "AP!" : "x_x", 1.8, p->uq_ph == 1 ? 0xffffe04cu : 0xffff6a7au);
        break; }
    case UQ_CAT: {
        double x = p->uq_a, y = p->uq_b; int sit = p->uq_ph == 2, step = (t / 3) % 2;
        uint32_t fur = 0xffe8913au;
        pic_line(&c, x + 9, y + 8, x + 16, y + (sit ? 7 : 17) + 2 * sin(t * 0.3), 2, fur);
        if (!sit) for (int i = -1; i <= 1; i += 2) pic_line(&c, x + 5 * i, y + 7, x + 5 * i + (step ? 2 : -2), y + 1.5, 1.8, fur);
        pic_line(&c, x - 5, y + 8, x + 7, y + 8, sit ? 6 : 4.5, fur);
        pic_disc(&c, x - 10, y + 12, 6, fur);
        pic_line(&c, x - 14, y + 16, x - 14, y + 21, 1.2, fur); pic_line(&c, x - 7, y + 16, x - 7, y + 21, 1.2, fur);
        if (sit) { pic_blob(&c, x - 13, y + 12, x - 11, y + 12, 0.7, INK); pic_blob(&c, x - 8, y + 12, x - 6, y + 12, 0.7, INK); }
        else { pic_blob(&c, x - 12, y + 13, x - 12, y + 13, 1.1, INK); pic_blob(&c, x - 7, y + 13, x - 7, y + 13, 1.1, INK); }
        break; }
    case UQ_CASTLE:
        if (t < sec) { pic_box(&c, -9, ey + er + 8, 18, 14, 0xfff0ead8u); for (int i = 0; i < 3; i++) pic_box(&c, -9 + i * 7, ey + er + 22, 4, 6, 0xfff0ead8u); }
        break;
    case UQ_TRAIN: {
        if (t < 2 * sec) { pic_line(&c, hx, hy - 8, hx, hy + 14, 1.2, 0xff8a8e98u); pic_disc(&c, hx, hy + 24, 11, 0xff1f64c8u); pic_text(&c, hx, hy + 24, "T", 2.6, 0xffffffffu); }
        double x = -150 + (t % (3 * sec)) * 300.0 / (3 * sec);                /* round and round at his feet, clipped to the picture */
        pic_blob(&c, -88, 1.5, 88, 1.5, 0.8, 0xff6a5a4au);
        for (int i = 0; i < 3; i++) { double cx = x - i * 31; if (cx < -84 || cx > 58) continue;
            pic_box(&c, cx, 6, 27, 17, 0xff2f8a5au); pic_fill(&c, cx + 3, 13, 8, 7, 0xffd8f4ffu); pic_fill(&c, cx + 15, 13, 8, 7, 0xffd8f4ffu); pic_disc(&c, cx + 6, 5, 3.4, 0xff30303au); pic_disc(&c, cx + 21, 5, 3.4, 0xff30303au); }
        break; }
    case UQ_RAM: {
        int on = t > 5 * sec, in = t / (2 * sec) > 2 ? 2 : t / (2 * sec);              /* sticks already in the case */
        double cx = 46, shake = t > 4 * sec && !on ? ((t / 2) % 2 ? 0.8 : -0.8) : 0;
        pic_box(&c, cx + shake, 2, 26, 38, 0xff2a2d38u); pic_fill(&c, cx + 4 + shake, 6, 18, 26, 0xff14161eu);
        for (int i = 0; i < 2; i++) pic_fill(&c, cx + 7 + i * 7 + shake, 9, 4, 20, i < in ? on ? 0xffff7ae6u : 0xff4ac07au : 0xff2c303cu);
        pic_disc(&c, cx + 21 + shake, 36, 0.8, on ? 0xff6cf06cu : 0xffd04040u);
        if (t < 4 * sec) {                                                             /* the one in hand: held up, then over and down into its slot */
            double k = clampd((t % (2 * sec) - sec) / (0.9 * sec), 0, 1), k1 = clampd(k * 2, 0, 1), k2 = clampd(k * 2 - 1, 0, 1), sx = cx + 9 + in * 7;
            double x = hx + 3 + (sx - hx - 3) * k1, y = hy + 4 + (50 - hy - 4) * k1 - 41 * k2 * k2;
            pic_box(&c, x - 2, y, 4, 20, 0xff4ac07au); for (int i = 0; i < 3; i++) pic_fill(&c, x - 1, y + 3 + i * 6, 2.4, 3.5, 0xff1c2a22u);
        }
        if (t > 4 * sec) { pic_box(&c, cx - 9, 50, 44, 15, 0xff14181cu); pic_text(&c, cx + 13, 57.5, on ? "32 GB" : "RAM ?", 1.7, on ? 0xffff9af0u : 0xffffffffu); }
        for (int i = 0; i < UQ_BITS; i++) if (p->bit[i].kind == 8) { UqBit *b = &p->bit[i]; pic_blob(&c, b->x - 2.4, b->y, b->x + 2.4, b->y, 0.7, 0xffff9af0u); pic_blob(&c, b->x, b->y - 2.4, b->x, b->y + 2.4, 0.7, 0xffff9af0u); }
        break; }
    }
}

#ifndef CW_CURSOR_GRAB
static int aim_wings(Pet *p) { (void)p; return 0; }
#else
static void aim_wings_out(Pet *p) { if (g_fly.on) return; g_wing.phi = 2; g_wing.beat = g_wing.open = g_wing.lift = 0; p->uq = UQ_WINGS; p->uq_t = 0; p->gen++; }
#endif
static void uq_tick(void)
{
    sofa_tick();
    for (int i = 0; i < WHO_COUNT; i++) {
        Pet *p = &g_pets[i];
        if (!p->uq) continue;
        if (!p->alive) { p->uq = 0; continue; }
        if (p->uq >= GX_HIGHFIVE) { if (!g_ga.kind) uq_end(p); continue; }                            /* (ga_tick runs those) */
        if (p->uq == UQ_ROTOR) { if (p->st != ST_BRIDGE || p->pup != PUP_HELI) uq_end(p); continue; }
        if (p->uq == UQ_WINGS) { if ((p->st != ST_BRIDGE || p->pup != PUP_FLY) && !aim_wings(p)) uq_end(p); else { p->uq_t++; p->gen++; if (aim_wings(p)) wings_beat(0.8, 1); } continue; }
        if (p->st != ST_EVENT || p->act != ACT_SCENE) { uq_end(p); continue; }   /* grabbed, hit, thrown, its window gone... */
        if (!uq_step(p)) { uq_end(p); continue; }
        p->gen++;                                                               /* the props moved: redraw */
    }
    ga_tick();
    if (g_uq_hold_random || g_tick < g_uq_next) return;
    int first = !g_uq_next;
    g_uq_next = g_tick + (unsigned)(rnd(5, 12) * TPS);
    if (first || g_gun || uq_busy() >= 2) return;                              /* never more than two at once */
    int c[WHO_COUNT], n = 0;
    for (int i = 0; i < WHO_COUNT; i++) if (uq_free(&g_pets[i])) c[n++] = i;
    if (!n) return;
    Pet *p = &g_pets[c[rand() % n]];
    if (rnd(0, 9) < 3) start_bop(p); else start_unique(p);                     /* anybody may just start dancing instead */
}
