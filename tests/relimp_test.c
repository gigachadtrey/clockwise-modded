/* Held still he pulls himself up and hangs by his hands, steady. Swung about or thrown from there he is a rag again; let go gently he lands on his feet.
 * cc -g -O2 -w -Isrc tests/relimp_test.c src/frames_data.c src/art_blobs.c src/puff.c -lm */
#define main test_core_main
#include "test_core.c"
#undef main
static double g_ac;
static void frame(void) { int l = 0, r = 0; g_ac += FRAME_DT * 1000.0; if (g_ac >= TICK_MS) { g_ac -= TICK_MS; l = 1; } if (l) { r = (++g_tick % 2) == 0; if (r) refresh_plats(); } core_frame(l, r); }
/* how far his limbs turn against the body, all of them, over the next n frames */
static double flop(Pet *p, int n)
{
    double lo[RB_MAXJ], hi[RB_MAXJ], sum = 0; int nj = p->nrj; for (int j = 0; j < nj; j++) lo[j] = 1e9, hi[j] = -1e9;
    for (int f = 0; f < n && p->limbs && p->nrj == nj; f++) { frame(); for (int j = 0; j < nj; j++) { double a = p->rb[p->rj[j].b].phi - p->rb[p->rj[j].a].phi; lo[j] = fmin(lo[j], a); hi[j] = fmax(hi[j], a); } }
    for (int j = 0; j < nj; j++) if (hi[j] > lo[j]) sum += hi[j] - lo[j];
    return sum;
}
int main(int c, char **v_)       /* n: only every fourth of them, from n on */
{
    work_r = SW; work_b = WORK_B; nwins = 0; core_init(); g_size = SIZE_MEDIUM; bl_init(&g_blood, SW, WORK_B, 1.0f); refresh_plats(); g_cx = g_cy = 5; g_uq_hold_random = 1; srand(4);
    int bad = 0, seen = 0; for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) despawn(&g_pets[i]);
    for (int who = c > 1 ? atoi(v_[1]) : 0; who < WHO_CUSTOM0; who += c > 1 ? 4 : 1) for (int how = 0; how < 5; how++) {          /* 0 let go, 1 to 3 thrown at three speeds, 4 swung about */
        Pet *p = &g_pets[who]; spawn(who, NULL); for (int f = 0; f < 90; f++) frame();
        if (p->uq) uq_end(p); end_inter(p); p->rb_on = p->limbs = 0; p->px = 500; p->py = WORK_B; p->plat = 0; p->angle = p->hop = 0; set_state(p, ST_STAND, 4000); frame();
               g_cx = (int)p->px; g_cy = (int)(p->py - stand_height(p) * 0.8); p->down_x = g_cx; p->down_y = g_cy; p->pressed = 1; begin_drag(p);
        for (int f = 0; f < 30; f++) { g_cy -= 8; frame(); }
        int f = 0; for (; f < 60 * 14 && p->hang_phase != 2; f++) frame();
        if (p->hang_phase != 2) { printf("%ls does not hang\n", CHARS[who].name); p->pressed = 0; end_drag(p); despawn(p); continue; }
        for (f = 0; f < 90; f++) frame(); seen++;
        if (p->hang_phase != 2) { bad++; printf("FAIL %ls: does not stay up when held still\n", CHARS[who].name); }
        double v[] = { 0, 500, 800, 2000, 0 }, fl = 0; int ok;
        if (how == 4) {
            for (f = 0; f < 60; f++) { g_cx = 500 + (int)(180 * sin(f * 0.25)); frame(); }
            ok = p->limbs && !p->hang_phase; fl = flop(p, 60); ok = ok && fl > 1.0; int again = 0; for (f = 0; f < 60 * 14 && !again; f++) { frame(); again = p->hang_phase == 2; } if (!again) ok = 0;
            p->pressed = 0; end_drag(p);
        } else {
            double x = g_cx; for (f = 0; f < 10 && how; f++) { x += v[how] * FRAME_DT; g_cx = (int)x; frame(); }
            p->pressed = 0; end_drag(p); g_cx = g_cy = 5;
            if (!how) ok = p->st == ST_FALL && !p->limbs; else { ok = p->st == ST_RAGDOLL && p->limbs; fl = flop(p, 50); ok = ok && fl > 1.0; }
        }
        for (f = 0; f < 60 * 8; f++) frame(); if (!p->alive || p->dragging || !(p->py > WORK_B - 5)) ok = 0;
        if (!ok) { bad++; printf("FAIL %ls how %d: limbs turned %.2f, state %d, phase %d\n", CHARS[who].name, how, fl, p->st, p->hang_phase); }
        despawn(p); for (f = 0; f < 5; f++) frame();
    }
    printf("limp again: %d held, %d bad\n", seen, bad); return bad != 0 || !seen;
}
