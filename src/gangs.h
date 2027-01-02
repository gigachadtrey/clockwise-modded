/* Actions done together (two, three or four pets), and the ones aimed at somebody. Every member is held in the same scripted
 * on-ground act as a solo action; if any of them is grabbed, hit, thrown or loses its footing, the whole thing breaks up.
 * Shared objects live in one picture space ("grid units", x from the middle of the group, y up from the ground) and each
 * member paints all of them offset by where it stands, so things pass seamlessly from one pet's picture to the next. */
enum { GX_HIGHFIVE = 90, GX_CATCH, GX_SEESAW, GX_PILLOW, GX_ARM, GX_PONG, GX_DISCO,                  /* two */
       GX_ROPE, GX_MONKEY, GX_BAND, GX_RPS, GX_FIRE, GX_PIZZA, GX_KARAOKE,                              /* three */
       GX_TUG, GX_VOLLEY, GX_BLANKET, GX_CARDS, GX_DRAGON, GX_STADIUM, GX_LIMBO,                        /* four */
       GX_LAPTOP, GX_YAMS, GX_SHOT, GX_JUMPLINE, GX_WISH, GX_END };                /* aimed: Rock, Counterclockwise, Circuit, Aaden, Jumpline */
static struct { int kind, n, m[4], t, phase, k, shots; double cx, gap; double bx, by, bvx, bvy, a, av; int flag; unsigned next; } g_ga;
#define offsetof_ga_t ((size_t)((char *)&g_ga.t - (char *)&g_ga))
static int g_ga_count(int kind) { return kind < GX_ROPE ? 2 : kind < GX_TUG ? 3 : kind < GX_LAPTOP ? 4 : 1; }
static const double ga_slot[][4] = {
    { -31, 31 }, { -70, 70 }, { -62, 62 }, { -35, 35 }, { -36, 36 }, { -84, 84 }, { -46, 46 },
    { -88, 88, 0 }, { -122, 122, 0 }, { -76, 0, 76 }, { -72, 0, 72 }, { -72, 72, -128 }, { -74, 74, 0 }, { -78, 0, 78 },
    { -150, -92, 92, 150 }, { -160, -80, 80, 160 }, { -78, 78, 0, 165 }, { -150, -68, 68, 150 }, { -90, -30, 30, 90 }, { -138, -46, 46, 138 }, { -140, -44, 44, 140 } };

static double ga_x(Pet *p) { return (p->px - g_ga.cx) / p->s; }                                        /* member's place in picture space */
static double ga_hx(Pet *p) { return ga_x(p) + uq_hx(p, p->frame) * p->facing; }                       /* its near hand there */
static double ga_hy(Pet *p) { return uq_hy(p, p->frame) - p->hop / p->s; }
static Pet *ga_m(int i) { return &g_pets[g_ga.m[i]]; }
static int ga_ok(Pet *p) { return p->alive && !p->dead && p->uq == g_ga.kind && p->st == ST_EVENT && p->act == ACT_SCENE; }
static void ga_end(void)
{
    if (!g_ga.kind) return;
    for (int i = 0; i < g_ga.n; i++) { Pet *p = ga_m(i); if (p->uq == g_ga.kind) uq_end(p); }
    g_ga.kind = 0;
}
static void ga_join(Pet *p)
{
    uq_begin(p, g_ga.kind);
    g_ga.m[g_ga.n++] = p->who;
}
static void ga_toss(double x, double y, double tx, double ty, double T, double g)      /* a real throw: gravity does the rest */
{
    g_ga.bx = x; g_ga.by = y; g_ga.bvx = (tx - x) / T; g_ga.bvy = (ty - y) / T + 0.5 * g * (T + 1);
}
static int ga_fly_ball(double g) { g_ga.bvy -= g; g_ga.bx += g_ga.bvx; g_ga.by += g_ga.bvy; if (g_ga.by < 5) { g_ga.by = 5; g_ga.bvy = -g_ga.bvy * 0.45; g_ga.bvx *= 0.7; return 1; } return 0; }

/* try to set up a group action among pets on one surface; `lead` >= 0 forces the first member */
static int g_ga_pick[4], g_ga_npick;             /* from the menu: exactly these (the first is the one clicked) */
static int start_gang(int kind, int lead)
{
    if (g_ga.kind) return 0;
    int need = g_ga_count(kind);
    int tries[WHO_COUNT], nt = 0;
    for (int i = 0; i < WHO_COUNT; i++) if (uq_free(&g_pets[i]) && (lead < 0 || i == lead)) tries[nt++] = i;
    while (nt) {
        int k = rand() % nt, a = tries[k]; tries[k] = tries[--nt];
        Pet *p = &g_pets[a];
        double l, r; int el, er; walk_bounds(p, &l, &r, &el, &er);
        const double *slot = ga_slot[(kind < GX_LAPTOP ? kind : GX_HIGHFIVE) - GX_HIGHFIVE];
        double lo = 0, hi = 0;
        for (int i = 0; i < need && kind < GX_LAPTOP; i++) { if (slot[i] < lo) lo = slot[i]; if (slot[i] > hi) hi = slot[i]; }
        if (r - l < (hi - lo) * p->s + 4) continue;
        int pick_[4] = { a }, n = 1;
        while (n < need) {                              /* the nearest others standing on the same thing */
            int best = -1;
            for (int i = 0; i < WHO_COUNT; i++) {
                int used = 0; for (int j = 0; j < n; j++) used |= pick_[j] == i;
                if (!used && uq_free(&g_pets[i]) && g_pets[i].plat == p->plat && g_pets[i].plat_bot == p->plat_bot && fabs(g_pets[i].px - p->px) < 800 * p->s &&
                    (best < 0 || fabs(g_pets[i].px - p->px) < fabs(g_pets[best].px - p->px))) best = i;
            }
            if (best < 0) break;
            pick_[n++] = best;
        }
        if (n < need) continue;
        if (g_ga_npick) { if (g_ga_npick != need) return 0; for (n = 0; n < need; n++) { pick_[n] = g_ga_pick[n]; if (!uq_free(&g_pets[pick_[n]]) || g_pets[pick_[n]].plat != p->plat) return 0; } }
        if (n < need) continue;
        for (int i = 1; i < n; i++) for (int j = i; j > 0 && g_pets[pick_[j]].px < g_pets[pick_[j - 1]].px; j--) { int t = pick_[j]; pick_[j] = pick_[j - 1]; pick_[j - 1] = t; }
        /* who gets which slot: left to right by where they already are */
        int order[4] = { 0, 1, 2, 3 };
        for (int i = 1; i < n; i++) for (int j = i; j > 0 && slot[order[j]] < slot[order[j - 1]]; j--) { int t = order[j]; order[j] = order[j - 1]; order[j - 1] = t; }
        int who[4]; for (int i = 0; i < n; i++) who[kind < GX_LAPTOP ? order[i] : i] = pick_[i];
        { unsigned keep = g_ga.next; memset(&g_ga.t, 0, sizeof g_ga - offsetof_ga_t); g_ga.next = keep; }
        g_ga.kind = kind; g_ga.n = 0;
        double sum = 0; for (int i = 0; i < n; i++) sum += g_pets[who[i]].px;
        g_ga.cx = clampd(sum / n, l - lo * p->s, r - hi * p->s);
        for (int i = 0; i < n; i++) ga_join(&g_pets[who[i]]);
        return 1;
    }
    return 0;
}

/* somebody for a thrower or a shooter to pick on */
static int ga_target(Pet *p, double reach)
{
    int c[WHO_COUNT], n = 0;
    if (g_sp_at >= 0) return g_sp_at != p->who && uq_free(&g_pets[g_sp_at]) && g_pets[g_sp_at].plat == p->plat ? g_sp_at : -1;
    for (int i = 0; i < WHO_COUNT; i++) { Pet *o = &g_pets[i]; if (i != p->who && !on_task(o) && uq_free(o) && o->plat == p->plat && fabs(o->px - p->px) < reach * p->s) c[n++] = i; }
    return n ? c[rand() % n] : -1;
}
static void ga_knock_target(double vx, double vy)
{
    Pet *o = ga_m(1);
    g_ga.n = 1;                                          /* no longer part of it, so falling over does not end the act */
    if (o->uq == g_ga.kind) { o->uq = 0; o->gen++; act_end(o); }
    pet_knock(o, vx * o->s, vy * o->s, o->plat);
}
/* Aaden: walks up to Trey and tells him to work on jumpline; Trey lasers him (he is not vaporised, just launched very far).
 * Brandon gets the same without asking for it: Trey just looks at him. */
static int jl_ok(Pet *p) { Pet *o = &g_pets[WHO_TREY]; return o != p && !on_task(o) && uq_free(o) && o->plat == p->plat && fabs(o->px - p->px) < 700 * p->s; }
static void jl_launch(void)
{
    Pet *v = ga_m(0), *s = ga_m(1);
    double dir = v->px < s->px ? -1 : 1;
    g_ga.m[0] = g_ga.m[1]; g_ga.n = 1;                   /* Trey stays in the scene; Aaden is no longer part of it */
    g_ga.shots = v->who == WHO_BRANDON;                  /* (for what Trey says about it) */
    if (v->uq == g_ga.kind) { v->uq = 0; v->gen++; act_end(v); }
    pet_knock(v, dir * 1700 * v->s, -760 * v->s, v->plat);
}
static int jl_step(int t)
{
    Pet *p = ga_m(0);
    if (g_ga.phase <= 1) {
        if (!jl_ok(p)) return 0;
        Pet *o = &g_pets[WHO_TREY]; g_ga.n = 1; g_ga.cx = p->px; g_ga.phase = 2; g_ga.k = WHO_TREY; g_ga.t = 0;
        p->facing = o->px < p->px ? -1 : 1;
        return 1;
    }
    Pet *o = &g_pets[g_ga.k];
    if (g_ga.phase == 2) {                              /* walks up to him */
        if (!o->alive || o->plat != p->plat || !on_ground(o) || o->rb_on) return 0;
        p->facing = o->px < p->px ? -1 : 1;
        if (p->who != WHO_BRANDON && fabs(o->px - p->px) > 130 * p->s) {
            double was = p->px; ev_walk(p, o->px - p->facing * 120 * p->s, 2.6 * p->s * 30 / TPS);
            return t < 10 * TPS && fabs(p->px - was) > 0.01;
        }
        if (!uq_free(o)) return t < 10 * TPS;
        uq_begin(o, g_ga.kind); g_ga.m[1] = g_ga.k; g_ga.n = 2;
        o->facing = o->px < p->px ? 1 : -1;
        g_ga.cx = (p->px + o->px) / 2; g_ga.phase = 3; g_ga.t = 0;
        say(o, p->who == WHO_BRANDON ? L"hey brandon" : L"huh?", 30);
        return 1;
    }
    if (g_ga.phase == 3) {                              /* the request */
        p->frame = t > 3 ? XF_ANIM(AN_POINT, 0) : F_STAND; o->frame = F_STAND;
        if (p->who == WHO_BRANDON) {
            static const wchar_t *const ask[] = { L"what", L"yeah?", L"why are you looking at me like that" };
            p->frame = F_STAND;
            if (t == (int)(0.9 * TPS)) say(p, ask[rnd(0, 2)], 40);
        } else {
            if (t == 3) say(p, L"trey work on jumpline", 70);
            if (t == (int)(1.4 * TPS)) say(o, L"no.", 25);
        }
        if (t >= (int)(1.9 * TPS)) { g_ga.phase = 4; g_ga.t = 0; g_ga.gap = p->px < o->px ? -1 : 1; laser_beams(o, p); }
        return 1;
    }
    o->frame = XF_ANIM(AN_POINT, 0);                    /* phase 4: instantly lasered */
    if (g_ga.n == 2) {
        p->frame = F_SURPRISED;
        if (t == 5) jl_launch();
        return 1;
    }
    if (t == (int)(0.9 * TPS)) say(o, g_ga.shots ? (rnd(0, 1) ? L"bye brandon" : L"evil gotham says hi") : L"you work on it", 60);
    return t < (int)(2.4 * TPS);
}
/* Jumpline asks Trey, Burrito or 99aka69 whether they wishlisted. Yes: she jumps for joy. No: out comes the white shotgun, once, and away again */
static int wish_who(int w) { return w == WHO_TREY || w == WHO_BURRITO || w == WHO_AKA; }
static int wish_target(Pet *p)
{
    int c[3], n = 0; static const int W[3] = { WHO_TREY, WHO_BURRITO, WHO_AKA };
    for (int i = 0; i < 3; i++) { Pet *o = &g_pets[W[i]]; if (o != p && !on_task(o) && uq_free(o) && o->plat == p->plat && o->plat_bot == p->plat_bot && fabs(o->px - p->px) < 700 * p->s) c[n++] = W[i]; }
    return n ? c[rnd(0, n - 1)] : -1;
}
static int jp_bounce(Pet *p, int t, int every, double high);
static int g_wish_say = -1;                             /* the tests: 1 = they all say yes, 0 = no */
static int wish_step(int t)
{
    static const wchar_t *const ASK[] = { L"did you wishlist jumpline", L"hey. did you wishlist", L"so did you wishlist me yet", L"wishlisted? yes or no" }, *const JOY[] = { L"YAYYY", L"YOU WISHLISTED", L"yay yay yay", L"best day ever" },
        *const MAD[] = { L"ok.", L"wrong answer", L"oh. ok. hold still" }, *const DONE[] = { L"wishlist jumpline", L"think about it on the way down", L"anyway. jumpline. on itch.io", L"ill ask again later" };
    static const wchar_t *const YEAH[3][3] = { { L"yea bro i did", L"yeah already did", L"obviously boiiii" }, { L"yes. wishlisted", L"burrito wishlisted", L"yep. twice" }, { L"yea. now gimme something for it", L"ok yes i did. happy?", L"i did. dont tell aaden" } },
        *const NOPE[3][3] = { { L"nah", L"i forgor", L"uhh no bro" }, { L"no", L"whats a wishlist", L"nope. im a burrito" }, { L"no lmao", L"no. tell him to work on slime killer", L"what do i get for it. no" } };
    Pet *p = ga_m(0);
    if (g_ga.phase <= 1) {
        int to = wish_target(p); if (to < 0) return 0;
        g_ga.n = 1; g_ga.cx = p->px; g_ga.phase = 2; g_ga.k = to; g_ga.t = 0; g_ga.flag = g_wish_say >= 0 ? g_wish_say : rnd(0, 1); p->facing = g_pets[to].px < p->px ? -1 : 1;
        return 1;
    }
    Pet *o = &g_pets[g_ga.k]; int w = o->who == WHO_TREY ? 0 : o->who == WHO_BURRITO ? 1 : 2, sec = TPS;
    if (g_ga.phase == 2) {                              /* over to them */
        if (!o->alive || o->plat != p->plat || !on_ground(o) || o->rb_on) return 0;
        p->facing = o->px < p->px ? -1 : 1;
        if (fabs(o->px - p->px) > 125 * p->s) {
            double was = p->px; ev_walk(p, o->px - p->facing * 115 * p->s, 2.6 * p->s * 30 / TPS);
            return t < 10 * sec && fabs(p->px - was) > 0.01;
        }
        if (!uq_free(o)) return t < 10 * sec;
        uq_begin(o, g_ga.kind); g_ga.m[1] = g_ga.k; g_ga.n = 2; o->facing = -p->facing;
        g_ga.cx = (p->px + o->px) / 2; g_ga.phase = 3; g_ga.t = 0;
        return 1;
    }
    if (g_ga.phase == 3) {                              /* the question, and what they say */
        p->frame = o->frame = F_STAND;
        if (t == 3) say(p, ASK[rnd(0, 3)], 50);
        if (t == (int)(1.8 * sec)) say(o, g_ga.flag ? YEAH[w][rnd(0, 2)] : NOPE[w][rnd(0, 2)], 50);
        if (t > 1.2 * sec && t < 1.8 * sec) o->frame = F_IDLE2;
        if (t >= 3 * sec) { g_ga.phase = g_ga.flag ? 4 : 5; g_ga.t = 0; say(p, g_ga.flag ? JOY[rnd(0, 3)] : MAD[rnd(0, 2)], 55); }
        return 1;
    }
    if (g_ga.phase == 4) {                              /* yes! */
        jp_bounce(p, t, 13, 34); o->frame = (t / 12) % 2 ? F_STAND : F_IDLE2;
        if (t == 2 * sec) say(p, L"Jumping on my line", 55);
        if (t < 13 * 8) return 1;
        p->hop = 0; p->frame = F_STAND; return 0;
    }
    p->hop = 0; p->frame = F_STAND;
    if (g_ga.phase == 5) {                              /* no. She has no hands, it just hangs there beside her */
        o->frame = t > sec / 2 ? F_SURPRISED : F_STAND;
        if (t == (int)(0.9 * sec)) say(o, w == 0 ? L"BRO WAIT" : w == 1 ? L"burrito regrets this" : L"OK OK ILL WISHLIST", 35);
        if (t < (int)(1.7 * sec)) return 1;
        plat_shot_sound(1); g_ga.phase = 6; g_ga.t = 0; return 1;
    }
    if (g_ga.phase == 6) {                              /* bang */
        double dir = p->facing;
        if (t < 3) { p->frame = F_LAND; o->frame = F_SURPRISED; return 1; }
        if (g_ga.n == 2) ga_knock_target(dir * 1650, -720);
        if (t < 8) p->frame = F_LAND;
        if (t < sec) return 1;
        g_ga.phase = 7; g_ga.t = 0; return 1;
    }
    if (t == sec / 2) say(p, DONE[rnd(0, 3)], 60);      /* and puts it away */
    return t < 1.6 * sec;
}
/* Rock, Counterclockwise and Circuit: walk into range, then let fly. Returns 0 when done. */
static int aimed_step(int t)
{
    if (g_ga.kind == GX_JUMPLINE) return jl_step(t);
    if (g_ga.kind == GX_WISH) return wish_step(t);
    Pet *p = ga_m(0);
    double g = uq_grav(p), l, r; int el, er; walk_bounds(p, &l, &r, &el, &er);
    if (g_ga.kind == GX_LAPTOP && g_ga.phase == 0) {                    /* first, the boot */
        p->frame = F_SIT;
        if (t == (int)(2 * TPS)) say(p, L"it... didn't boot.", 45);
        if (t == (int)(4 * TPS)) say(p, L"STUPID LAPTOP", 45);
        if (t < 5 * TPS) return 1;
        g_ga.phase = 1;
    }
    if (g_ga.phase <= 1) {                              /* picks somebody */
        int to = ga_target(p, 700);
        if (to < 0) return 0;
        Pet *o = &g_pets[to]; g_ga.n = 1; g_ga.cx = p->px; g_ga.phase = 2; g_ga.k = to; g_ga.t = 0;
        p->facing = o->px < p->px ? -1 : 1;
        return 1;
    }
    Pet *o = &g_pets[g_ga.k];
    if (g_ga.phase == 2) {                              /* gets close enough */
        if (!o->alive || o->plat != p->plat || !on_ground(o) || o->rb_on) { g_ga.phase = 1; return ++g_ga.flag < 4; }
        p->facing = o->px < p->px ? -1 : 1;
        if (fabs(o->px - p->px) > 130 * p->s) {
            double was = p->px; ev_walk(p, o->px - p->facing * 120 * p->s, 2.6 * p->s * 30 / TPS);
            if (g_ga.kind == GX_YAMS) p->frame = F_WALK0 + (p->act_t / 3) % 6;
            return t < 10 * TPS && fabs(p->px - was) > 0.01;
        }
        if (!uq_free(o)) return t < 10 * TPS;
        uq_begin(o, g_ga.kind); g_ga.m[1] = g_ga.k; g_ga.n = 2;
        o->facing = o->px < p->px ? 1 : -1;
        g_ga.cx = (p->px + o->px) / 2; g_ga.phase = 3; g_ga.t = 0;
        say(o, L"uh oh", 30);
        return 1;
    }
    o->frame = t > 6 ? F_SURPRISED : F_STAND;
    if (g_ga.phase == 3) {                              /* winds up */
        p->frame = g_ga.kind == GX_SHOT ? XF_ANIM(AN_POINT, 0) : XF_ANIM(AN_CHEER, 0);
        if (g_ga.kind == GX_SHOT) {
            if (t < TPS) return 1;
            plat_shot_sound(1); g_ga.phase = 4; g_ga.t = 0; return 1;
        }
        if (t < TPS / 2) return 1;
        p->frame = XF_ANIM(AN_POINT, 0);
        ga_toss(ga_hx(p), ga_hy(p), ga_x(o), uq_heady(o, F_STAND) - 14, 18, g);
        g_ga.phase = 4; g_ga.t = 0; say(p, g_ga.kind == GX_YAMS ? L"YAM!!" : L"TAKE IT!!", 30);
        return 1;
    }
    p->frame = XF_ANIM(AN_POINT, 0);
    double dir = o->px < p->px ? -1 : 1;
    if (g_ga.kind == GX_SHOT) {
        if (t < 4) return 1;
        if (g_ga.n == 2) { int jp = p->who == WHO_JUMPLINE; ga_knock_target(dir * (jp ? 1500 : 520), jp ? -640 : -300); say(p, jp ? L"wishlist jumpline" : L"got 'em.", 40); }
        return t < TPS;
    }
    if (g_ga.n == 2) {
        ga_fly_ball(g); g_ga.a += dir * 0.4;
        if (fabs(g_ga.bx - ga_x(o)) < 16 || t > 30) { ga_knock_target(dir * 430, -260); g_ga.bvx *= -0.3; g_ga.bvy = 3; g_ga.t = 0; }
        return 1;
    }
    ga_fly_ball(g);
    if (t < TPS / 2) return 1;
    if (g_ga.kind == GX_YAMS && g_sp_at < 0 && ++g_ga.shots < 3) { g_ga.phase = 1; g_ga.flag = 0; return 1; }      /* next victim */
    return 0;
}

/* one tick of a group action once everyone is in place; returns 0 when it is over */
static int arm_less(Pet *p) { return FS(p)->rigid || p->no_arm || !p->lay[5][L_TORSO]; }
/* arm wrestling: the pose for how it stands, and the feet where his hand is on the other one's. by is the top of the table, (bx, bvy) the two hands */
static void arm_place(Pet *p, double f)
{
    double a = g_ga.a * f; int k = (int)floor((a + 1) * 3 + 0.5); if (k == 3 && (g_ga.t / 5) % 2 && g_ga.t > TPS) k = 7;
    double s = p->s, hx, want = g_ga.cx + g_ga.a * 20 * s; p->frame = XF_ANIM(AN_WREST + k / 2, k % 2);
    if (g_ga.t == 1 && f > 0) { double top = 0; for (int i = 0; i < 2; i++) { Pet *m = ga_m(i); double h = arm_less(m) ? 0 : uq_hy(m, XF_ANIM(AN_WREST + 1, 1)); if (h > top) top = h; } g_ga.bvx = top > 0 ? top : 62; g_ga.by = g_ga.bvx - 25; }
    hx = arm_less(p) ? FS(p)->half_w + 22 : uq_hx(p, p->frame);
    p->px += (want - f * (hx + 3) * s - p->px) * (g_ga.t < 12 ? 0.35 : 1);
    double lift = arm_less(p) ? fmax(0, g_ga.by - 40) : fmax(0, g_ga.bvx - uq_hy(p, XF_ANIM(AN_WREST + 1, 1))); p->hop = -lift * s * fmin(1, g_ga.t / 10.0);
    g_ga.bx = g_ga.a * 20; g_ga.bvy = g_ga.by + 4 + 21 * cos(g_ga.a * 1.1);
}
static int ga_step(int t)
{
    int sec = (int)TPS, k = g_ga.kind, n = g_ga.n;
    Pet *a = ga_m(0), *b = ga_m(1), *c = n > 2 ? ga_m(2) : 0, *d = n > 3 ? ga_m(3) : 0;
    double g = uq_grav(a), s = a->s;
    for (int i = 0; i < n; i++) { Pet *p = ga_m(i); p->facing = p->px < g_ga.cx - 1 ? 1 : -1; p->frame = F_STAND; p->hop = 0; }
    switch (k) {
    case GX_HIGHFIVE: {
        double u = (t % sec) / (double)sec, hop = u > 0.3 && u < 0.8 ? sin((u - 0.3) * 2 * M_PI) * 36 : 0;
        for (int i = 0; i < 2; i++) { Pet *p = ga_m(i); p->frame = u < 0.3 ? F_LAND : XF_ANIM(AN_CHEER, 0); p->hop = -fabs(hop) * s; }
        if (t % sec == (int)(sec * 0.55)) say(t < sec ? a : b, L"up top!", 30);
        return t < 3 * sec;
    }
    case GX_CATCH: {
        int T = 26, beat = (t - 1) % (T + 10), turn = ((t - 1) / (T + 10)) % 2;
        Pet *from = turn ? b : a, *to = turn ? a : b;
        a->frame = b->frame = XF_ANIM(AN_HOLD, 1);
        if (beat < 8) { from->frame = XF_ANIM(AN_HOLD, 0); g_ga.bx = ga_hx(from); g_ga.by = ga_hy(from) + 6; }
        else if (beat == 8) { from->frame = XF_ANIM(AN_CHEER, 0); ga_toss(g_ga.bx, g_ga.by, ga_hx(to), ga_hy(to) + 6, T, g); }
        else if (beat <= 8 + T) { if (beat < 14) from->frame = XF_ANIM(AN_CHEER, 0); ga_fly_ball(g); }
        else { g_ga.bx = ga_hx(to); g_ga.by = ga_hy(to) + 6; }
        return t < 6 * (T + 10);
    }
    case GX_SEESAW: {
        if (t == 1) { g_ga.a = 0.26; g_ga.av = 0; }
        g_ga.a += g_ga.av;
        if (g_ga.a >= 0.26) { g_ga.a = 0.26; g_ga.av = -0.038; } else if (g_ga.a <= -0.26) { g_ga.a = -0.26; g_ga.av = 0.038; }   /* the low one kicks off */
        g_ga.av *= 0.992;
        for (int i = 0; i < 2; i++) { Pet *p = ga_m(i); double side = i ? 1 : -1; p->px = g_ga.cx + side * 62 * cos(g_ga.a) * s; p->hop = -(20 - side * 62 * sin(g_ga.a)) * s; p->frame = F_SIT; }
        if (t == sec || t == 4 * sec) say(t == sec ? a : b, L"wheee", 30);
        return t < 7 * sec;
    }
    case GX_PILLOW: {
        int beat = t % 24, turn = (t / 24) % 2; Pet *hit = turn ? b : a, *got = turn ? a : b;
        for (int i = 0; i < 2; i++) { Pet *p = ga_m(i); p->frame = XF_ANIM(AN_HOLD, 1); }
        hit->frame = beat < 12 ? XF_ANIM(AN_CHEER, 0) : XF_ANIM(AN_HOLD, 0);
        double want = beat < 12 ? -2.2 : 1.5;                /* the pillow swings on the end of the arm */
        g_ga.av += (want - g_ga.a) * 0.09 - g_ga.av * 0.28; g_ga.a += g_ga.av;
        if (beat >= 14 && beat < 18) got->px += (got->px < g_ga.cx ? -1 : 1) * 1.6 * s;
        else got->px += (g_ga.cx + (got == a ? -35 : 35) * s - got->px) * 0.2;
        if (beat == 14) for (int i = 0; i < 4; i++) uq_bit(hit, 8, uq_hx(hit, hit->frame) + 24, uq_hy(hit, hit->frame), 0.25 * rnd(-8, 8), 0.3 * rnd(2, 10));
        if (t == 24 * 7) say(b, L"feathers everywhere", 45);
        return t < 24 * 8;
    }
    case GX_ARM: {                                      /* across a table, elbows down, hands locked: g_ga.a is how far it leans to b's side */
        int over = t > 4 * sec + sec / 2; if (t == 1) g_ga.flag = rnd(0, 1) ? 1 : -1;
        if (!over) {
            double want = t < sec ? 0 : t < 4 * sec ? 0.62 * sin((t - sec) * 0.075) * (1 - 0.35 * g_ga.flag * (sin((t - sec) * 0.075) > 0 ? -1 : 1)) + 0.07 * sin(t * 1.9) : 1.25 * g_ga.flag;
            g_ga.a = clampd(g_ga.a + (want - g_ga.a) * (t < 4 * sec ? 0.14 : 0.22), -1, 1);
        }
        for (int i = 0; i < 2; i++) { Pet *p = ga_m(i); double f = i ? -1 : 1; p->facing = i ? -1 : 1; arm_place(p, f); }
        if (t == sec) say(rnd(0, 1) ? a : b, L"GO!!", 30);
        if (t == 2 * sec + sec / 2) say(g_ga.flag > 0 ? b : a, L"hnnnnng", 35);
        if (t == 4 * sec + sec / 4) for (int i = 0; i < 4; i++) uq_bit(a, 8, uq_hx(a, a->frame) + g_ga.flag * 10, uq_hy(a, a->frame), 0.25 * rnd(-8, 8), 0.3 * rnd(3, 9));
        if (over) { Pet *w = g_ga.flag > 0 ? a : b, *lo = g_ga.flag > 0 ? b : a; w->frame = XF_ANIM(AN_CHEER, (t / 6) % 2); if (t == 4 * sec + sec / 2 + 1) { say(w, L"I WIN", 40); say(lo, L"my arm...", 40); } }
        return t < 6 * sec;
    }
    case GX_ROPE: {                                     /* two turn, one jumps */
        g_ga.a += 2 * M_PI / (1.1 * sec);
        a->frame = b->frame = XF_ANIM(AN_HOLD, sin(g_ga.a) > 0);
        double bottom = -cos(g_ga.a);                   /* +1 when the rope is at the floor */
        if (cos(g_ga.a) < -0.4) { double u = (-cos(g_ga.a) - 0.4) / 0.6; c->hop = -u * 34 * s; c->frame = XF_LEAP; }
        else c->frame = bottom > -0.2 ? F_LAND : F_STAND;
        if (t % (3 * sec) == 2 * sec) say(c, L"faster!", 30);
        return t < 8 * sec;
    }
    case GX_MONKEY: {
        int T = 28, beat = (t - 1) % (T + 12), turn = ((t - 1) / (T + 12)) % 2;
        Pet *from = turn ? b : a, *to = turn ? a : b;
        a->frame = b->frame = XF_ANIM(AN_HOLD, 1);
        c->facing = from->px < g_ga.cx ? -1 : 1;
        if (beat < 8) { from->frame = XF_ANIM(AN_HOLD, 0); g_ga.bx = ga_hx(from); g_ga.by = ga_hy(from) + 6; }
        else if (beat == 8) { from->frame = XF_ANIM(AN_CHEER, 0); ga_toss(g_ga.bx, g_ga.by, ga_hx(to), ga_hy(to) + 6, T, g); }
        else if (beat <= 8 + T) ga_fly_ball(g);
        double u = (beat - 14) / 20.0;
        if (u > 0 && u < 1) { c->hop = -4 * u * (1 - u) * 34 * s; c->frame = XF_ANIM(AN_CHEER, 1); }
        if (beat == 30 && (t / (T + 12)) % 2 == 0) say(c, L"gimme!!", 30);
        return t < 6 * (T + 12);
    }
    case GX_BAND:
        a->facing = b->facing = c->facing = 1;
        a->frame = F_SIT; b->frame = XF_ANIM(AN_GUITAR, (t / 6) % 2); c->frame = XF_ANIM(AN_SIP, (t / 14) % 2);
        b->hop = -fabs(sin(t * 0.2)) * 7 * s; c->px += sin(t * 0.1) * 0.6 * s;
        if (t % 9 == 0) uq_bit(ga_m((t / 9) % 3), 9, rnd(-12, 24), uq_heady(ga_m((t / 9) % 3), F_STAND) - 10, 0.1 * rnd(-6, 6), 0.1 * rnd(34, 46));
        if (t == sec) say(c, L"\x266a one two three \x266a", 45);
        return t < 9 * sec;
    case GX_RPS: {
        if (t == 1) { int lose = rnd(0, 2), win = rnd(0, 2); g_ga.flag = win; g_ga.shots = lose; }
        for (int i = 0; i < 3; i++) { Pet *p = ga_m(i); p->frame = t < 2 * sec ? XF_ANIM(AN_PUNCH, (t / (sec / 3)) % 2) : XF_ANIM(AN_HOLD, 0); }
        if (t == 1) say(b, L"rock... paper...", 50);
        if (t > 3 * sec) { ga_m(g_ga.flag)->frame = XF_ANIM(AN_CHEER, (t / 6) % 2); ga_m(g_ga.flag)->hop = -fabs(sin(t * 0.25)) * 18 * s; if (t == 3 * sec + 1) say(ga_m(g_ga.flag), L"LETS GOOO", 40); }
        return t < 5 * sec;
    }
    case GX_FIRE:
        a->frame = b->frame = c->frame = F_SIT;
        a->facing = c->facing = 1; b->facing = -1;
        if (t % 4 == 0) uq_bit(a, 10, -ga_x(a) * a->facing + rnd(-8, 8), 20, 0.1 * rnd(-4, 4), 0.1 * rnd(20, 34));
        if (t == 2 * sec) say(b, L"mine is on fire", 40);
        if (t == 6 * sec) say(c, L"tell a story", 40);
        return t < 10 * sec;
    case GX_TUG: {
        if (t == 1) { g_ga.a = 0; g_ga.av = 0; g_ga.flag = 0; }
        g_ga.av += 0.05 * rnd(-10, 10) * 0.1 + (t > 3 * sec ? (g_ga.a >= 0 ? 0.03 : -0.03) : -g_ga.a * 0.002); g_ga.av *= 0.93; g_ga.a += g_ga.av;
        const double *sl = ga_slot[GX_TUG - GX_HIGHFIVE];
        for (int i = 0; i < 4; i++) { Pet *p = ga_m(i); p->px = g_ga.cx + (sl[i] + g_ga.a) * s; p->frame = XF_ANIM(AN_PULL, ((t + i * 5) / 8) % 2); p->facing = i < 2 ? 1 : -1; }
        if (t == sec) say(a, L"HEAVE", 30);
        if (fabs(g_ga.a) > 26 || t > 9 * sec) { g_ga.flag = g_ga.a >= 0 ? 1 : -1; return 0; }
        return 1;
    }
    case GX_VOLLEY: {
        int T = 30, beat = (t - 1) % T, hit = (t - 1) / T;
        const int order[] = { 0, 2, 1, 3, 0, 3, 1, 2 };
        Pet *from = ga_m(order[hit % 8]), *to = ga_m(order[(hit + 1) % 8]);
        for (int i = 0; i < 4; i++) ga_m(i)->facing = i < 2 ? 1 : -1;
        if (hit < 7) {
            if (beat == 0) ga_toss(ga_x(from), 122, ga_x(to), 122, T, g); else ga_fly_ball(g);
            if (beat > T - 12) { double u = (beat - (T - 12)) / 12.0; to->hop = -sin(u * M_PI / 2) * 22 * s; to->frame = XF_ANIM(AN_CHEER, 1); }
            if (beat < 8 && hit) { double u = 0.5 + beat / 16.0; from->hop = -sin(u * M_PI) * 22 * s; from->frame = XF_ANIM(AN_CHEER, 0); }
        } else { ga_fly_ball(g); if (hit == 7 && beat == 8) say(ga_m(3), L"MINE... not mine", 40); }
        return t < 10 * T;
    }
    case GX_BLANKET: {                                  /* the blanket is a spring; the passenger is a weight */
        if (t == 1) { g_ga.by = 70; g_ga.bvy = 0; }
        a->frame = b->frame = XF_ANIM(AN_HOLD, 0);
        double rest = (ga_hy(a) + ga_hy(b)) / 2 - 8;
        g_ga.bvy -= g;
        if (g_ga.by < rest) { g_ga.bvy += (rest - g_ga.by) * 0.11; if (g_ga.bvy > 0 && g_ga.bvy < 6.2) g_ga.bvy += 0.45; }   /* they heave together */
        if (g_ga.bvy > 6.2) g_ga.bvy = 6.2;
        g_ga.by += g_ga.bvy;
        c->hop = -g_ga.by * s; c->frame = g_ga.bvy > 0 ? XF_ANIM(AN_CHEER, 0) : F_SIT; c->facing = 1;
        a->facing = 1; b->facing = -1;
        d->facing = -1; d->frame = XF_ANIM(AN_CLAP, (t / 7) % 2);
        if (t == sec) say(d, L"HIGHER!!", 40);
        if (t == 4 * sec) say(c, L"i can see my house", 45);
        return t < 7 * sec;
    }
    case GX_CARDS: {
        for (int i = 0; i < 4; i++) { Pet *p = ga_m(i); p->frame = F_SIT; p->facing = i < 2 ? 1 : -1; }
        int turn = (t / sec) % 4;
        if (t % sec == 1 && t < 7 * sec) { Pet *p = ga_m(turn); ga_toss(ga_x(p) + uq_hx(p, F_SIT) * p->facing, uq_hy(p, F_SIT) + 8, rnd(-10, 10), 44, 14, g); }
        if (g_ga.by > 44 || g_ga.bvy > 0) { g_ga.bvy -= g; g_ga.bx += g_ga.bvx; g_ga.by += g_ga.bvy; if (g_ga.by <= 44 && g_ga.bvy < 0) { g_ga.by = 44; g_ga.bvy = 0; g_ga.shots++; } }
        if (t == 7 * sec) say(ga_m(2), L"+4. ez.", 45);
        if (t > 7 * sec) { ga_m(2)->frame = XF_ANIM(AN_CHEER, (t / 6) % 2); if (t == 7 * sec + sec / 2) say(a, L"you CHEATED", 45); }
        return t < 9 * sec;
    }
    case GX_PONG: {                                     /* table tennis: faster and faster, until somebody misses */
        int T = g_ga.shots < 4 ? 26 : g_ga.shots < 8 ? 20 : 15; if (t == 1) { g_ga.flag = 1; g_ga.k = 0; }
        if (g_ga.phase == 1) {
            double u = ++g_ga.k / (double)T; if (u >= 1) { u = 0; g_ga.k = 0; g_ga.flag = -g_ga.flag; if (++g_ga.shots >= 13) { g_ga.phase = 2; g_ga.t = 0; g_ga.bvx = -g_ga.flag * 2.6; g_ga.bvy = 2; } }
            if (g_ga.phase == 1) { g_ga.bx = g_ga.flag * (-60 + 120 * u); g_ga.by = u < 0.68 ? 62 + 14 * sin(u / 0.68 * M_PI * 0.6) - 20 * (u / 0.68) * (u / 0.68) - 13 * (u / 0.68) : 43 + 19 * sin((u - 0.68) / 0.32 * M_PI * 0.5); }
        } else { ga_fly_ball(g); if (t == sec / 3) say(g_ga.flag > 0 ? b : a, L"YES. 11 to 9!!", 45); if (t == sec) say(g_ga.flag > 0 ? a : b, L"the ball was OUT", 45); }
        for (int i = 0; i < 2; i++) { Pet *p = ga_m(i); int mine = (i ? 1 : -1) * g_ga.flag; p->frame = g_ga.phase == 2 ? (mine > 0 ? F_SURPRISED : XF_ANIM(AN_CHEER, (t / 6) % 2)) : XF_ANIM(AN_HOLD, mine < 0 ? g_ga.k > 7 : g_ga.k < T - 5); }
        if (g_ga.phase == 1 && g_ga.shots == 8 && g_ga.k == 1) say(a, L"faster!!", 30);
        return g_ga.phase == 1 || t < 2.4 * sec;
    }
    case GX_DISCO: {                                    /* a mirror ball comes down and they dance round each other */
        double u = fmin(1, t / (0.8 * sec)); g_ga.by = 236 - 60 * u * (2 - u);
        for (int i = 0; i < 2; i++) { Pet *p = ga_m(i); double w = t < sec ? 0 : (t - sec) / (double)sec * 1.1; p->px = g_ga.cx + (i ? 1 : -1) * 46 * cos(w * M_PI * 0.5) * s; p->facing = i ? -1 : 1; p->frame = XF_ANIM((t / (2 * sec)) & 1 ? AN_BOP : AN_DISCO, (t / 7 + i) % ((t / (2 * sec)) & 1 ? 4 : 2)); p->hop = -fabs(sin(t * 0.26 + i)) * 5 * s; }
        int el = -1; for (int i = 0; i < 2; i++) if (ga_m(i)->who == WHO_ELENA) el = i;
        if (el >= 0) {                                  /* Elena has a move of her own: the hand across her body down to the other leg, then all the way up */
            Pet *p = ga_m(el); if (t > sec / 2 && t < 9 * sec - sec / 2 && t % (sec * 6 / 5) == sec * 6 / 5 - 1) { static const wchar_t *const O[] = { L"oh yeah disco", L"oh yeah disco", L"OH YEAH DISCO", L"oh yeah disco!!" }; say(p, O[rnd(0, 3)], sec); }
            if (t >= sec) { int half = sec * 3 / 5, q = t % half, up = (t / half) & 1, k = q < 2 ? 1 : q < 4 ? 2 : 3; p->frame = XF_ANIM(AN_FEVER, up ? k : 3 - k); p->hop = up && k == 3 ? -2 * s : 0; }
        }
        if (t == sec && el != 0) say(a, L"is that a disco ball", 40);
        if (t == 5 * sec && el != 1) say(b, L"best party ever", 45);
        return t < 8 * sec;
    }
    case GX_PIZZA: {                                    /* eight slices for three: that cannot end well */
        if (t % (sec * 3 / 4) == 0 && g_ga.shots < 8) { g_ga.shots++; g_ga.k = (g_ga.k + 1) % 3; }
        for (int i = 0; i < 3; i++) ga_m(i)->frame = t < sec / 2 ? F_STAND : g_ga.shots < 8 ? XF_ANIM(AN_SIP, ((t + i * 9) / 11) % 2) : i == g_ga.k ? XF_ANIM(AN_CHEER, (t / 6) % 2) : XF_ANIM(AN_SHRUG, (t / 8) % 2);
        if (t == sec / 3) say(c, L"PIZZA", 40);
        if (g_ga.shots == 7 && t % (sec * 3 / 4) == 4) say(a, L"who gets the last one", 40);
        if (g_ga.shots == 8 && t % (sec * 3 / 4) == 4 && !g_ga.flag) { g_ga.flag = t; say(ga_m(g_ga.k), L"mine!! too slow", 45); }
        if (g_ga.flag && t == g_ga.flag + sec) say(ga_m((g_ga.k + 1) % 3), L"we had a DEAL", 45);
        return !g_ga.flag || t < g_ga.flag + 2 * sec + sec / 2;
    }
    case GX_KARAOKE: {
        a->facing = 1; c->facing = -1; b->facing = (t / (2 * sec)) & 1 ? 1 : -1;
        b->frame = XF_ANIM(AN_SIP, (t / 10) % 2); b->hop = -fabs(sin(t * 0.2)) * 4 * s; a->frame = XF_ANIM(t < 5 * sec ? AN_CLAP : AN_CHEER, (t / 6) % 2); c->frame = t > 3 * sec ? XF_ANIM(AN_CHEER, (t / 6) % 2) : F_STAND;
        if (t == sec / 3) say(b, L"LA LA LAAAAA", 50);
        if (t == 2 * sec + sec / 2) say(c, L"my ears", 40);
        if (t == 4 * sec) say(b, L"EVERYBODY NOW", 50);
        if (t == 6 * sec) say(a, L"ENCORE", 45);
        return t < 8 * sec;
    }
    case GX_STADIUM: {                                  /* the wave: it runs along the row, then back, quicker every time */
        double pos = 0, v = 4.2 + t / (double)sec * 1.1; g_ga.a += v / sec; pos = fmod(g_ga.a, 8); pos = pos < 4 ? pos - 0.5 : 7.5 - pos;
        for (int i = 0; i < 4; i++) { Pet *p = ga_m(i); int w = 0; for (int j = 0; j < 4; j++) w += ga_slot[GX_STADIUM - GX_HIGHFIVE][j] < ga_slot[GX_STADIUM - GX_HIGHFIVE][i]; double d = 1 - fabs(pos - w) / 0.9; int all = t > 7 * sec; if (all) d = fabs(sin(t * 0.24));
            p->facing = all || w < 2 ? 1 : -1; p->hop = d > 0 ? -d * 34 * s : 0; p->frame = d > 0.1 ? XF_ANIM(AN_CHEER, 0) : F_STAND; }
        if (t == sec / 3) say(a, L"here it comes", 35);
        if (t == 7 * sec) say(d, L"WOOOOO", 45);
        return t < 8.6 * sec;
    }
    case GX_LIMBO: {                                    /* two hold the stick, one goes under it. Every time it is lower */
        int T = 2 * sec, n = (t - 1) / T; double u = ((t - 1) % T) / (double)T, dir = n & 1 ? -1 : 1, x = -140 + 280 * clampd((u - 0.1) / 0.8, 0, 1); int under = fabs(x) < 58 && n < 4;
        g_ga.by = n < 4 ? 104 - 17 * n : 53;
        b->frame = c->frame = XF_ANIM(AN_HOLD, n < 2 ? 0 : 1); b->facing = 1; c->facing = -1; d->frame = XF_ANIM(AN_CLAP, (t / 6) % 2);
        a->facing = (int)dir; if (n < 4) { a->px = g_ga.cx + dir * x * s; a->frame = under ? (n > 1 ? F_SIT : F_LAND) : u < 0.1 || u > 0.9 ? F_STAND : F_WALK0 + (t / 4) % 4; } else a->frame = XF_ANIM(AN_CHEER, (t / 6) % 2);
        if (t == 4) say(d, L"how low can you go", 45);
        if (t == 2 * T + 3) say(b, L"lower!!", 35);
        if (t == 4 * T + 3) say(a, L"my back", 50);
        return t < 4 * T + 2 * sec;
    }
    case GX_DRAGON: {
        double l, r; int el, er; walk_bounds(a, &l, &r, &el, &er);
        if (t == 1) g_ga.flag = g_ga.cx - l > r - g_ga.cx ? -1 : 1;
        double nx = clampd(g_ga.cx + g_ga.flag * 1.1 * s, l + 90 * s, r - 90 * s);
        if (nx == g_ga.cx) g_ga.flag = -g_ga.flag;
        g_ga.cx = nx;
        for (int i = 0; i < 4; i++) { Pet *p = ga_m(i); p->px = g_ga.cx + ga_slot[GX_DRAGON - GX_HIGHFIVE][i] * s; p->facing = g_ga.flag; p->frame = XF_ANIM(AN_SIP, (t / 9 + i) % 2); p->hop = -fabs(sin((t + i * 7) * 0.18)) * 8 * s; }
        if (t == sec) say(a, L"rawr", 35);
        return t < 10 * sec;
    }
    }
    return 0;
}

/* Jumpline's shotgun: white with a thick black line, floating at her side. k: 0 put away .. 1 out, kick: 1 just fired */
static void ga_white_gun(Pic *c, Pet *a, double k, double kick)
{
    if (k <= 0.02) return;
    double d = a->facing, x = ga_x(a) + d * (15 + 29 * k - 9 * kick), y = 40 + 5 * k + 3 * kick, an = (1 - k) * -1.9 + kick * 0.5, z = 1.4 * k, ca = cos(an) * z, sa = sin(an) * z;
#define GP(u, v) x + d * ((u) * ca - (v) * sa), y + (u) * sa + (v) * ca
    for (int o = 1; o >= 0; o--) { uint32_t col = o ? INK : 0xffffffffu; double e = o ? 2.6 : 0;
        pic_blob(c, GP(-13, -9), GP(-2, 0), 3.2 * k + e, col); pic_blob(c, GP(-14, -4), GP(-2, 1), 3.2 * k + e, col); pic_blob(c, GP(-13.4, -8), GP(-13.8, -3), 3 * k + e, col);     /* the butt, a wedge */
        pic_blob(c, GP(-1, 1), GP(8, 1.6), 4.4 * k + e, col); pic_blob(c, GP(2, -5.6), GP(5, -4.4), 1 * k + e * 0.7, col); pic_blob(c, GP(8, 3), GP(35, 3), 2.8 * k + e, col); }
    for (int o = 1; o >= 0; o--) pic_blob(c, GP(15, -1.6), GP(24, -1.6), 2.4 * k + (o ? 2.2 : 0), o ? INK : 0xffffffffu);      /* the pump */
    pic_blob(c, GP(8, 3), GP(36, 3), 0.5, INK);
#undef GP
}
static int pads_all(Pet *p) { return p->uq < GX_HIGHFIVE || !g_ga.n || p->who == g_ga.m[0]; }      /* of a group only the first one gets the bigger canvas */
static void ga_draw(Pet *p, uint32_t *buf)
{
    double X = ga_x(p), Y = -p->hop / p->s;
    if (g_ga.kind >= GX_LAPTOP) X = (p->px - g_ga.cx) / p->s;
    if (g_ga.kind == GX_ARM) Y -= (p->py - ground_y(p)) / p->s;            /* (one table for both, whatever their feet are like) */
    Pic c = { buf, p->fw + p->pad[0] + p->pad[2], p->fh + p->pad[1] + p->pad[3], p->s, p->fw * 0.5 + p->pad[0] - X * p->s, CV_GROUND * p->s + p->pad[1] + Y * p->s, 1 };
    int t = g_ga.t, sec = TPS, k = g_ga.kind, lead = p->who == g_ga.m[0];
    int set = g_ga.phase;                                                  /* (still walking into place: no props yet) */
    Pet *a = ga_m(0), *b = g_ga.n > 1 ? ga_m(1) : 0;
    if (k == GX_WISH || (k == GX_SHOT && a->who == WHO_JUMPLINE)) {
        if (!lead) return;                                  /* (hers only: the other one stands a little higher or lower) */
        int bang = k == GX_WISH ? 6 : 4; double hd = a->facing, out = k == GX_SHOT ? (set == 3 ? t / (0.5 * sec) : set == 4 ? (t > 0.6 * sec ? (sec - t) / (0.4 * sec) : 1) : 0) : set == 5 ? (t - 0.15 * sec) / (0.45 * sec) : set == 6 ? 1 : set == 7 ? 1 - t / (0.6 * sec) : 0;
        double kick = set == bang ? clampd(1 - t / (0.35 * sec), 0, 1) : 0; ga_white_gun(&c, a, clampd(out, 0, 1), kick);
        if (set == bang && t < 6) { double x = ga_x(a) + hd * 104; pic_disc(&c, x, 48, 12, 0xffffb428u); pic_disc(&c, x, 48, 6.5, 0xfffff6c0u); for (int i = -2; i <= 2; i++) pic_blob(&c, x + hd * 8, 48 + i * 2, x + hd * 100, 48 + i * 11, 1.1, 0xfffff6c0u); }
        return;
    }
    if (k == GX_JUMPLINE) return;                                         /* (the laser is Evil Gotham's own beams, laser_beams in core.h) */
    if (k >= GX_LAPTOP) {
        double hx = ga_hx(a), hy = ga_hy(a), dir = a->facing;
        if (k == GX_SHOT) {
            pic_line(&c, hx - 10 * dir, hy - 2, hx + 22 * dir, hy + 3, 3, 0xff6a6e78u); pic_line(&c, hx - 14 * dir, hy - 8, hx - 6 * dir, hy - 1, 3.5, 0xff8a5a30u);
            if (set == 4 && t < 6) { pic_disc(&c, hx + 30 * dir, hy + 4, 8, 0xffffb428u); pic_blob(&c, hx + 30 * dir, hy + 4, hx + 110 * dir, hy + 4, 1, 0xfffff6c0u); }
            return;
        }
        if (k == GX_YAMS) {
            double x = hx, y = hy + 4, an = 0.5;
            if (set == 4) { x = g_ga.bx; y = g_ga.by; an = g_ga.a; }
            if (set >= 2) { pic_line(&c, x - 7 * cos(an), y - 7 * sin(an), x + 7 * cos(an), y + 7 * sin(an), 6, 0xffb8622eu); pic_disc(&c, x + 2 * cos(an), y + 2 * sin(an), 1.6, 0xffd98a4au); }
            if (lead && set < 3 && (t / 5) % 2) pic_text(&c, hx, hy + 30, "+", 2, 0xfffff2a0u);
            return;
        }
        double x = hx + 4 * dir, y = hy, an = 0;
        if (set == 0) { x = ga_x(a) + 16 * dir; y = 16; }
        if (set == 4) { x = g_ga.bx; y = g_ga.by; an = g_ga.a; }
        double ca = cos(an), sa = sin(an);
        pic_line(&c, x - 14 * ca, y - 14 * sa, x + 14 * ca, y + 14 * sa, 3, 0xffb8bcc8u);
        double sx = x + 14 * ca * dir, sy = y + 14 * sa * dir;
        pic_line(&c, sx, sy, sx + (10 * ca - 24 * sa) * dir, sy + 10 * sa + 24 * ca, 3.5, 0xffb8bcc8u);
        if (set == 0) { double bx = ga_x(a), by = fmin(uq_heady(a, F_STAND) + 26, 140); int fail = t > 2 * sec;
            pic_box(&c, bx - 32, by - 14, 64, 28, fail ? 0xff8a1c20u : 0xff1c4fb8u); pic_text(&c, bx, by + 6, "ROCKOS", 2, 0xffffffffu);
            if (fail) pic_text(&c, bx, by - 6, "x_x", 2, 0xffffffffu); else pic_fill(&c, bx - 24, by - 9, 48 * clampd(t / (2.0 * sec), 0, 0.93), 5, 0xffffffffu); }
        return;
    }
    if (!set || !b) return;
    double hax = ga_hx(a), hay = ga_hy(a), hbx = ga_hx(b), hby = ga_hy(b);
    switch (k) {
    case GX_HIGHFIVE: { double u = (t % sec) / (double)sec;
        if (u > 0.5 && u < 0.68) { double y = (hay + hby) / 2 + 6; for (int i = 0; i < 8; i++) { double q = i * M_PI / 4; pic_blob(&c, 7 * cos(q), y + 7 * sin(q), 18 * cos(q), y + 18 * sin(q), 1.6, 0xfffff2a0u); } }
        break; }
    case GX_CATCH: case GX_MONKEY: pic_disc(&c, g_ga.bx, g_ga.by, 8, 0xffe8483au); pic_blob(&c, g_ga.bx - 4, g_ga.by + 3, g_ga.bx - 2, g_ga.by + 4, 1.2, 0xffffffffu); break;
    case GX_SEESAW: { double ex = 80 * cos(g_ga.a), ey = 80 * sin(g_ga.a);
        pic_line(&c, -12, 1, 0, 18, 3, 0xff8a5a30u); pic_line(&c, 12, 1, 0, 18, 3, 0xff8a5a30u); pic_line(&c, -ex, 20 + ey, ex, 20 - ey, 3, 0xffc08a50u); break; }
    case GX_PILLOW:
        for (int i = 0; i < 2; i++) { Pet *m = ga_m(i); int swing = (t / 24) % 2 == i; double hx = ga_hx(m), hy = ga_hy(m), f = m->facing, th = swing ? g_ga.a : 0.6;
            double px = hx + f * 17 * sin(th), py = hy - 17 * cos(th);
            pic_line(&c, hx, hy, px, py, 2, 0xffe8e0f0u); pic_line(&c, px - 6 * cos(th), py - 6 * sin(th), px + 6 * cos(th), py + 6 * sin(th), 9, i ? 0xfff4c8d8u : 0xffcfe0f8u); }
        for (int i = 0; i < 2; i++) { Pet *m = ga_m(i); for (int j = 0; j < UQ_BITS; j++) if (m->bit[j].kind == 8) { double x = ga_x(m) + m->bit[j].x * m->facing; pic_blob(&c, x - 2, m->bit[j].y, x + 2, m->bit[j].y + 2, 1.3, 0xffffffffu); } }
        break;
    case GX_ARM: {
        double top = g_ga.by; int over = t > 4 * TPS + TPS / 2;
        for (int i = 0; i < 2; i++) { Pet *m = ga_m(i); if (m->hop < -1.5 * m->s) { double h = -m->hop / m->s; pic_box(&c, ga_x(m) - 20, 0, 40, h, 0xffc08a50u); pic_line(&c, ga_x(m) - 16, h * 0.5, ga_x(m) + 16, h * 0.5, 0.8, 0xff8a5a30u); } }      /* the short one stands on a crate */
        pic_line(&c, -22, top - 5, -25, 2, 2.6, 0xff6a4628u); pic_line(&c, 22, top - 5, 25, 2, 2.6, 0xff6a4628u); pic_box(&c, -32, top - 6, 64, 6, 0xff9a6434u);
        for (int i = 0; i < 2; i++) { Pet *m = ga_m(i); if (!arm_less(m)) continue;      /* who has no arms gets one for this */
            double f = m->facing, ex = -f * 15, k = over ? 0 : 1; uint32_t col = 0xff50545eu; pic_line(&c, ga_x(m) + f * FS(m)->half_w * 0.7, top + 14, ex, top + 3, 2.6, col); pic_line(&c, ex, top + 3, k ? g_ga.bx : ex + f * 14, k ? g_ga.bvy : top + 3, 2.6, col); pic_disc(&c, k ? g_ga.bx : ex + f * 14, k ? g_ga.bvy : top + 4, 4.6, col); }
        if (!over && t >= TPS) for (int i = 0; i < 3; i++) { double q = fmod(t * 0.05 + i / 3.0, 1), w = i - 1; pic_line(&c, g_ga.bx + w * (9 + 7 * q), g_ga.bvy + 10 + 5 * q, g_ga.bx + w * (12 + 9 * q), g_ga.bvy + 14 + 6 * q, 0.9, 0xfffff2a0u); }
        break; }
    case GX_ROPE: { double ph = cos(g_ga.a), px = hax, py = hay;
        for (int i = 1; i <= 14; i++) { double u = i / 14.0, arc = sin(M_PI * u), x = hax + (hbx - hax) * u, y = hay + (hby - hay) * u + arc * ph * (ph > 0 ? 88 : (hay + hby) / 2 - 2);
            pic_blob(&c, px, py, x, y, 1.6, 0xffe0a84au); px = x; py = y; }
        pic_disc(&c, hax, hay, 3, 0xffd03a3au); pic_disc(&c, hbx, hby, 3, 0xffd03a3au);
        break; }
    case GX_BAND: { Pet *m = ga_m(2); double dx = ga_x(a) + 22, gx = ga_x(b) + 6, gy = ga_hy(b) - 8;
        pic_disc(&c, dx + 6, 14, 13, 0xffd0404au); pic_disc(&c, dx + 6, 14, 8, 0xfff4f0e8u); pic_line(&c, ga_hx(a), ga_hy(a), dx, 30 + 8 * fabs(sin(t * 0.4)), 1.3, 0xffd9b256u); pic_line(&c, dx - 4, 34, dx + 12, 34, 1.2, 0xffd9b256u);
        pic_disc(&c, gx - 8, gy - 3, 10, 0xffc08a50u); pic_disc(&c, gx + 2, gy + 1, 7, 0xffc08a50u); pic_line(&c, gx, gy, ga_hx(b) + 12, ga_hy(b) + 6, 1.8, 0xff6a4628u); pic_disc(&c, gx - 7, gy - 3, 2.6, INK);
        pic_line(&c, ga_hx(m), ga_hy(m) - 8, ga_hx(m), ga_hy(m) + 3, 1.6, 0xff50545eu); pic_disc(&c, ga_hx(m), ga_hy(m) + 7, 5, 0xff9a9ea8u);
        for (int i = 0; i < 3; i++) { Pet *q = ga_m(i); for (int j = 0; j < UQ_BITS; j++) if (q->bit[j].kind == 9) { double x = ga_x(q) + q->bit[j].x, y = fmin(q->bit[j].y + q->bit[j].age * 1.4, 150); pic_disc(&c, x, y, 3, 0xfffff2a0u); pic_line(&c, x + 2, y, x + 2, y + 9, 0.8, 0xfffff2a0u); } }
        break; }
    case GX_RPS: if (t >= 2 * sec) for (int i = 0; i < 3; i++) { Pet *m = ga_m(i); int sym = i == g_ga.flag ? (g_ga.shots + 1) % 3 : g_ga.shots; double x = ga_x(m), y = fmin(uq_heady(m, F_STAND) + 26, 140);
            pic_box(&c, x - 13, y - 13, 26, 26, 0xfffafafau);
            if (sym == 0) { pic_disc(&c, x, y, 8, 0xff8a8e98u); pic_disc(&c, x - 3, y + 2, 2.5, 0xffb0b4bcu); }
            else if (sym == 1) { pic_box(&c, x - 7, y - 9, 14, 18, 0xffcfe0f8u); for (int j = -4; j <= 4; j += 4) pic_fill(&c, x - 5, y + j, 10, 1.4, 0xff50545eu); }
            else { pic_line(&c, x - 7, y + 8, x + 4, y - 4, 1.4, 0xff50545eu); pic_line(&c, x + 7, y + 8, x - 4, y - 4, 1.4, 0xff50545eu); pic_disc(&c, x - 6, y - 7, 3.2, 0xffe8483au); pic_disc(&c, x + 6, y - 7, 3.2, 0xffe8483au); } }
        break;
    case GX_FIRE:
        pic_line(&c, -16, 3, 14, 10, 3.5, 0xff6a4628u); pic_line(&c, -14, 10, 16, 3, 3.5, 0xff6a4628u);
        for (int i = -1; i <= 1; i++) { double h = 22 + 8 * sin(t * 0.55 + i * 2.1) + (i ? 0 : 10); pic_blob(&c, i * 8, 10, i * 5 + 3 * sin(t * 0.33 + i), h, 5, 0xffff8a28u); pic_blob(&c, i * 6, 9, i * 4, h * 0.65, 3, 0xffffd840u); }
        for (int i = 0; i < 3; i++) { Pet *m = ga_m(i); double hx = ga_hx(m), hy = ga_hy(m), tx = i == 0 ? -12 : i == 1 ? 12 : -4, ty = 44 + i * 5;
            pic_line(&c, hx, hy, tx, ty, 0.9, 0xff8a5a30u); pic_disc(&c, tx, ty, 4.5, i == 1 && t > 2 * sec && t < 4 * sec ? 0xffff6a20u : 0xfffaf4e8u); }
        for (int j = 0; j < UQ_BITS; j++) if (a->bit[j].kind == 10) { double x = ga_x(a) + a->bit[j].x * a->facing, y = fmin(a->bit[j].y + a->bit[j].age * 2.2, 140); if (a->bit[j].age < 30) pic_disc(&c, x, y, 1, 0xffffc040u); }
        break;
    case GX_TUG: {
        double y = (hay + hby) / 2; Pet *d = ga_m(3), *e = ga_m(2);
        pic_line(&c, hax - 12, y, ga_hx(d) + 12, ga_hy(d), 1.8, 0xffd9b256u);
        double mid = (ga_hx(b) + ga_hx(e)) / 2; pic_line(&c, mid, y, mid, y - 16, 2, 0xffd03a3au); pic_fill(&c, mid - 1, 0, 2, 10, 0xffffffffu);
        break; }
    case GX_VOLLEY:
        pic_line(&c, 0, 2, 0, 96, 2.2, 0xff9a9ea8u); pic_box(&c, -3, 70, 6, 28, 0xfffafafau); for (int j = 74; j < 96; j += 6) pic_fill(&c, -3, j, 6, 1, 0xff50545eu);
        pic_disc(&c, g_ga.bx, g_ga.by, 8.5, 0xfffafafau); pic_blob(&c, g_ga.bx - 6, g_ga.by, g_ga.bx + 6, g_ga.by, 0.8, 0xff3a78d0u);
        break;
    case GX_BLANKET: { double rest = (hay + hby) / 2, mid = g_ga.by < rest ? fmax(g_ga.by, 4) : rest - 6;
        pic_line(&c, hax, hay, -18, mid, 2.6, 0xff4a78d0u); pic_line(&c, -18, mid, 18, mid, 2.6, 0xff4a78d0u); pic_line(&c, 18, mid, hbx, hby, 2.6, 0xff4a78d0u);
        break; }
    case GX_CARDS:
        pic_box(&c, -34, 36, 68, 5, 0xff2f7a4au); pic_line(&c, -24, 35, -24, 3, 2.5, 0xff6a4628u); pic_line(&c, 24, 35, 24, 3, 2.5, 0xff6a4628u);
        for (int i = 0; i < g_ga.shots && i < 7; i++) pic_box(&c, -12 + (i * 7) % 20, 42 + i, 7, 3, 0xfffafafau);
        if (g_ga.by > 44.5) pic_box(&c, g_ga.bx - 3, g_ga.by - 4, 7, 9, 0xfffafafau);
        for (int i = 0; i < 4; i++) { Pet *m = ga_m(i); double hx = ga_x(m) + uq_hx(m, F_SIT) * m->facing, hy = uq_hy(m, F_SIT) + 6; for (int j = -1; j <= 1; j++) { pic_box(&c, hx + j * 5 - 3, hy + (j ? 0 : 2), 6, 9, j ? 0xfffafafau : 0xffd8485au); } }
        break;
    case GX_PONG:
        pic_box(&c, -44, 37, 88, 4, 0xff2f7f5au); pic_fill(&c, -44, 39.4, 88, 1.4, 0xfffafafau); pic_line(&c, -34, 36, -36, 3, 2, 0xff5a5f6au); pic_line(&c, 34, 36, 36, 3, 2, 0xff5a5f6au); pic_line(&c, 0, 41, 0, 49, 0.8, 0xfffafafau);
        for (int i = 0; i < 2; i++) { Pet *m = ga_m(i); double q = i ? -1 : 1, x = ga_hx(m) + 3 * q, y = ga_hy(m) + 2; pic_line(&c, x, y, x + 3 * q, y + 4, 1.4, 0xffb07a44u); pic_disc(&c, x + 5 * q, y + 10, 6.4, i ? 0xff3a6fd0u : 0xffd8404au); }
        pic_disc(&c, g_ga.bx, g_ga.by, 2.6, 0xfffafafau);
        break;
    case GX_DISCO: {
        static const uint32_t col[] = { 0xffff5a78u, 0xff4cc8ffu, 0xffffd84cu, 0xff8adf6au, 0xffc07cffu }; double y = g_ga.by;
        pic_blob(&c, 0, y + 13, 0, y + 60, 0.9, 0xff8c8c96u);
        if (t > 0.8 * sec) for (int i = 0; i < 7; i++) { double w = -M_PI / 2 + (i - 3) * 0.34 + 0.16 * sin(t * 0.05 + i), len = 62 + 14 * sin(i * 3 + t * 0.09); pic_blob(&c, 16 * cos(w), y + 16 * sin(w), len * cos(w) * 1.5, y + len * sin(w), 1.1, col[(i + t / 9) % 5]); pic_disc(&c, len * cos(w) * 1.5, y + len * sin(w), 3, col[(i + t / 9) % 5]); }
        pic_disc(&c, 0, y, 13, 0xffb8c0d0u);
        for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) if (i * i + j * j < 7) pic_fill(&c, i * 4.6 - 1.7, y + j * 4.6 - 1.7, 3.4, 3.4, (i * 3 + j * 5 + t / 5 + 40) % 4 ? 0xffe8eef8u : col[(i + j + t / 5 + 40) % 5]);
        break; }
    case GX_PIZZA: {
        int left = 8 - g_ga.shots; double cy = 60;
        pic_line(&c, -30, 34, -32, 3, 2.4, 0xff6a4628u); pic_line(&c, 30, 34, 32, 3, 2.4, 0xff6a4628u); pic_box(&c, -40, 33, 80, 5, 0xffa06a3cu); pic_box(&c, -24, 39.5, 48, 3, 0xffe8dcc4u);
        for (int i = 0; i < left; i++) { double w = M_PI / 2 + i * M_PI / 4, w2 = w + M_PI / 4; for (int o = 1; o >= 0; o--) for (int q = 0; q <= 6; q++) { double e = w + 0.06 + (w2 - w - 0.12) * q / 6; pic_blob(&c, 3 * cos(w + 0.39), cy + 3 * sin(w + 0.39), 18 * cos(e), cy + 18 * sin(e), o ? 2.2 : 1.1, o ? INK : 0xffffcf5au); }
            for (int q = 0; q <= 5; q++) { double e = w + 0.08 + (w2 - w - 0.16) * q / 5; pic_blob(&c, 18 * cos(e), cy + 18 * sin(e), 18 * cos(e), cy + 18 * sin(e), 1.7, 0xffc8873cu); } pic_blob(&c, 11 * cos(w + 0.4), cy + 11 * sin(w + 0.4), 11 * cos(w + 0.4), cy + 11 * sin(w + 0.4), 2.2, 0xffd0402eu); }
        for (int i = 0; i < 3; i++) { if (g_ga.shots <= i || (g_ga.shots >= 8 && i != g_ga.k)) continue; Pet *m = ga_m(i); double x = ga_hx(m) + 4 * m->facing, y = ga_hy(m) + 3; for (int o = 1; o >= 0; o--) for (int q = 0; q < 5; q++) pic_blob(&c, x - q * 1.1, y + 4 - q * 2, x + q * 1.1, y + 4 - q * 2 + 2, 1 + 1.4 * o, o ? INK : q == 0 ? 0xffffcf5au : 0xffffcf5au); pic_blob(&c, x, y - 1, x, y - 1, 1.7, 0xffd0402eu); }
        break; }
    case GX_KARAOKE: {
        double x = ga_hx(b), y = ga_hy(b) + 3, f = b->facing; pic_line(&c, x, y - 4, x - 2 * f, y + 7, 1.7, 0xff3a3a44u); pic_disc(&c, x - 3 * f, y + 10, 4, 0xffb8c0d0u);
        for (int i = 0; i < 6; i++) { double k = fmod(t * 1.0 + i * 13, 78), w = i & 1 ? 1 : -1, nx = w * (26 + k * 0.55) + 5 * sin(k * 0.16 + i), ny = 96 + k * 0.7; static const uint32_t col[] = { 0xffff5a78u, 0xff4cc8ffu, 0xffffd84cu }; pic_disc(&c, nx, ny, 3, col[i % 3]); pic_blob(&c, nx + 2.4, ny, nx + 2.4, ny + 11, 1, col[i % 3]); pic_blob(&c, nx + 2.4, ny + 11, nx + 7, ny + 8, 1, col[i % 3]); }
        break; }
    case GX_STADIUM:
        for (int i = 0; i < 4; i++) { static const uint32_t col[] = { 0xffd8404au, 0xff3a6fd0u, 0xffffc83cu, 0xff3fa65au }; Pet *m = ga_m(i); double x = ga_hx(m), y = ga_hy(m); pic_disc(&c, x, y + 6, 6, 0xffffffffu); for (int j = 0; j < 5; j++) pic_blob(&c, x, y + 6, x + 7 * cos(j * 1.257 + t * 0.4), y + 6 + 7 * sin(j * 1.257 + t * 0.4), 2, col[(i + j) % 4]); }
        break;
    case GX_LIMBO: {
        Pet *m = ga_m(2); double x1 = ga_hx(b), x2 = ga_hx(m), y = g_ga.by; pic_line(&c, x1, 2, x1, 112, 1.8, 0xff8a5a30u); pic_line(&c, x2, 2, x2, 112, 1.8, 0xff8a5a30u);
        for (int i = 0; i < 8; i++) pic_line(&c, x1 + (x2 - x1) * i / 8.0, y, x1 + (x2 - x1) * (i + 1) / 8.0, y, 2, i & 1 ? 0xfffafafau : 0xffff5a78u);
        break; }
    case GX_DRAGON: {
        double f = g_ga.flag, px = -108 * f, py = 140;
        for (int i = 1; i <= 16; i++) { double u = i / 16.0, x = (-108 + 208 * u) * f, y = 138 + 6 * sin(u * 9 - t * 0.25);
            pic_line(&c, px, py, x, y, 4 + 6 * u, i % 2 ? 0xffd03a3au : 0xffe8a23cu); px = x; py = y; }
        pic_disc(&c, px + 8 * f, py + 1, 12, 0xffd03a3au); pic_disc(&c, px + 12 * f, py + 5, 3.4, 0xfffafafau); pic_disc(&c, px + 13 * f, py + 5, 1.4, INK);
        pic_line(&c, px + 4 * f, py + 11, px - 2 * f, py + 19, 1.8, 0xfffff2a0u); pic_line(&c, px + 16 * f, py - 4, px + 26 * f, py - 2, 3, 0xffe8a23cu);
        for (int i = 0; i < 4; i++) { Pet *m = ga_m(i); double hx = ga_hx(m), u = clampd((hx * f + 108) / 208, 0, 1); pic_line(&c, hx, ga_hy(m) - 6, hx, 136 + 6 * sin(u * 9 - t * 0.25), 1.4, 0xff8a5a30u); }
        break; }
    }
}

static void ga_tick(void)
{
    if (g_ga.kind) {
        for (int i = 0; i < g_ga.n; i++) if (!ga_ok(ga_m(i))) { ga_end(); return; }
        Pet *a = ga_m(0);
        for (int i = 1; i < g_ga.n; i++) if (ga_m(i)->plat != a->plat) { ga_end(); return; }
        for (int i = 0; i < g_ga.n; i++) uq_bits_step(ga_m(i));
        if (g_ga.kind >= GX_LAPTOP) { if (!aimed_step(++g_ga.t)) { ga_end(); return; } }
        else if (!g_ga.phase) {                         /* walking into place */
            const double *slot = ga_slot[g_ga.kind - GX_HIGHFIVE];
            int here = 1;
            for (int i = 0; i < g_ga.n; i++) { Pet *p = ga_m(i); here &= ev_walk(p, g_ga.cx + slot[i] * p->s, ev_speed(p)); }
            if (here) { g_ga.phase = 1; g_ga.t = 0; }
            else if (++g_ga.t > 12 * TPS) { ga_end(); return; }
        } else if (!ga_step(++g_ga.t)) {
            int kind = g_ga.kind, win = g_ga.flag; int m[4]; memcpy(m, g_ga.m, sizeof m); int drop = -1;
            if (kind == GX_ARM) drop = win > 0 ? 1 : 0;
            ga_end();
            if (drop >= 0) { Pet *o = &g_pets[m[drop]]; pet_knock(o, (drop ? 160 : -160) * o->s, -160 * o->s, o->plat); }
            if (kind == GX_TUG && win) for (int i = 0; i < 2; i++) { Pet *o = &g_pets[m[(win > 0 ? 2 : 0) + i]]; pet_knock(o, -win * 300 * o->s, -220 * o->s, o->plat); }
            return;
        }
        for (int i = 0; i < g_ga.n; i++) ga_m(i)->gen++;
        return;
    }
    if (g_uq_hold_random || g_tick < g_ga.next) return;
    int first = !g_ga.next;
    g_ga.next = g_tick + (unsigned)(rnd(14, 30) * TPS);
    if (first || g_gun || g_ev.kind || g_sc.kind || g_br.on) return;
    if (rnd(0, 6) == 0 && rko_random()) return;
#ifdef CW_CURSOR_GRAB
    if (rnd(0, 3) == 0) {                                /* a double jump: two who stand near each other on the floor */
        for (int tries = 0; tries < 30; tries++) { Pet *u = &g_pets[rnd(0, WHO_COUNT - 1)], *b = &g_pets[rnd(0, WHO_COUNT - 1)];
            if (u != b && uq_free(u) && uq_free(b) && fabs(u->px - b->px) < 600 * u->s && aim_double_fun(u, b)) return; }
    }
#endif
    for (int tries = 0; tries < 6; tries++) if (start_gang(GX_HIGHFIVE + rnd(0, GX_LAPTOP - GX_HIGHFIVE - 1), -1)) return;
}
