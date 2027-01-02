/* Mods: the examples, every command on every pet in random states, and mods that try to hang, crash or get out. Is meant for
 * the sanitizers: cc -g -O1 -w -fsanitize=address,undefined -fno-sanitize=shift,alignment -DCW_AI -DCW_MODS -DCW_CURSOR_GRAB -Isrc tests/mods_test.c
 *   src/frames_data.c src/art_blobs.c src/puff.c src/lua_all.c -lm -o /tmp/mt && /tmp/mt FOLDER SEED SECONDS   (FOLDER: empty, its own) */
static char g_dir[400];
#define CW_NO_BUILTIN_CHAR
#include <wchar.h>
#define OWN_INI                        /* what is on and off is remembered here */
static struct { const wchar_t *s; wchar_t k[64]; int v; } g_ini[96]; static int g_inin;
static int ini_at(const wchar_t *s, const wchar_t *k) { for (int i = 0; i < g_inin; i++) if (!wcscmp(g_ini[i].s, s) && !wcscmp(g_ini[i].k, k)) return i; return -1; }
static int ini_get(const wchar_t *s, const wchar_t *k, int def) { int i = ini_at(s, k); return i < 0 ? def : g_ini[i].v; }
static void ini_put(const wchar_t *s, const wchar_t *k, int v) { int i = ini_at(s, k); if ((wcscmp(s, L"Mods") && wcscmp(s, L"ModsKeys")) || (i < 0 && g_inin == 96)) return; if (i < 0) g_ini[g_inin].s = s, wcscpy(g_ini[i = g_inin++].k, k); g_ini[i].v = v; }
#define STRESS_MAIN ai_stress_main
#include "ai_stress.c"
#include <sys/stat.h>
static void press_seen(void) { }
static int bad;
static void put(const char *name, const char *text) { char p[640], n[80]; snprintf(n, sizeof n, "%s.lua", name); mod_root(p, sizeof p, n); if (text) mod_write(p, text, strlen(text)); else remove(p); mods_scan(); }
static Mod *get(const char *id) { for (int i = 0; i < g_nmod; i++) if (!strcmp(g_mod[i].id, id)) return &g_mod[i]; return NULL; }
static void run(double s) { for (int f = 0; f < s / FRAME_DT; f++) frame(); }
#define OK(x) do { if (!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); bad++; } } while (0)
static void ready(int who) { for (int i = 0; i < 6000 && !uq_free(&g_pets[who]); i++) { if (!g_pets[who].alive) spawn(who, NULL); frame(); } }
static void hostile(const char *code, const char *want)            /* has to end quickly and with this message */
{
    Mod *m = NULL; if (strstr(code, "trey")) ready(WHO_TREY); clock_t t = clock(); if (getenv("V")) printf("%.70s\n", code); put("evil", code); run(0.2); m = get("evil"); double s = (double)(clock() - t) / CLOCKS_PER_SEC;
    if (getenv("V")) printf("   %.2f s\n", s); if (!m || (want ? !strstr(m->err, want) : m->err[0] != 0) || s > 8) { printf("FAIL: %.90s\n   -> \"%s\" after %.2f s, wanted \"%s\"\n", code, m ? m->err : "?", s, want ? want : ""); bad++; }
    put("evil", NULL); frame(); if (m && m->L) { printf("FAIL: still there\n"); bad++; }
}
/* ---- mods that are a folder or a zip: manifest, textures, and broken ones of each */
static char *tob64(const unsigned char *d, size_t n) { static const char A[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"; char *o = malloc(n * 4 / 3 + 8), *q = o; for (size_t i = 0; i < n; i += 3) { unsigned v = d[i] << 16 | (i + 1 < n ? d[i + 1] << 8 : 0) | (i + 2 < n ? d[i + 2] : 0); *q++ = A[v >> 18]; *q++ = A[v >> 12 & 63]; *q++ = i + 1 < n ? A[v >> 6 & 63] : '='; *q++ = i + 2 < n ? A[v & 63] : '='; } *q = 0; return o; }
static char *give(const char *file, const unsigned char *d, size_t n) { char *b = tob64(d, n), *q = malloc(strlen(b) + 200); sprintf(q, "modadd\n%s\n%s", file, b); free(b); char *u = cw_ui_call(q); free(q); return u; }
static void put32(unsigned char *p, unsigned v) { p[0] = v; p[1] = v >> 8; p[2] = v >> 16; p[3] = v >> 24; }
static size_t zip_of(unsigned char *o, int n, const char *const *name, const unsigned char *const *d, const size_t *len)       /* not squeezed */
{
    size_t p = 0, at[16], cd; for (int i = 0; i < n; i++) { size_t l = strlen(name[i]); at[i] = p; memset(o + p, 0, 30); put32(o + p, 0x04034b50); put32(o + p + 18, len[i]); put32(o + p + 22, len[i]); o[p + 26] = l; memcpy(o + p + 30, name[i], l); memcpy(o + p + 30 + l, d[i], len[i]); p += 30 + l + len[i]; }
    cd = p; for (int i = 0; i < n; i++) { size_t l = strlen(name[i]); memset(o + p, 0, 46); put32(o + p, 0x02014b50); put32(o + p + 20, len[i]); put32(o + p + 24, len[i]); o[p + 28] = l; put32(o + p + 42, at[i]); memcpy(o + p + 46, name[i], l); p += 46 + l; }
    memset(o + p, 0, 22); put32(o + p, 0x06054b50); o[p + 8] = o[p + 10] = n; put32(o + p + 12, p - cd); put32(o + p + 16, cd); return p + 22;
}
static char *slurp(const char *f, size_t *n) { FILE *h = fopen(f, "rb"); char *o = malloc(1 << 20); *n = h ? fread(o, 1, 1 << 20, h) : 0; if (h) fclose(h); return o; }
#define TXT(s) (const unsigned char *)(s), sizeof(s) - 1
static int logged(const char *s) { int n = 0; for (int i = 0; i < g_mod_logn; i++) n += strstr(g_mod_log[i].t, s) != NULL; return n; }
static int wears(int who, const char *id) { for (int k = 0; k < 6; k++) if (g_mworn[who][k].m && !strcmp(g_mworn[who][k].m->id, id)) return 1; return 0; }
/* a mod that fails: one notification that says what, and a log for each mod */
static void blames(const char *code, const char *fn, const char *what)
{
    int n = g_notes; put("Bad one", code); run(2.5); ModLog *l = NULL; for (int i = 0; i < g_mod_logn; i++) if (!strcmp(g_mod_log[i].mod, "Bad one") && g_mod_log[i].err) l = &g_mod_log[i];
    if (!l || strcmp(l->fn, fn) || !strstr(l->t, what) || g_notes != n + 1 || !strstr(g_note[1], what) || strcmp(g_note[2], "Bad one")) { printf("FAIL: %.80s\n   -> \"%s\" / \"%s\", %d told, wanted \"%s\"\n", code, l ? l->fn : "-", l ? l->t : "-", g_notes - n, fn); bad++; }
    put("Bad one", NULL); frame();
}
/* hands, weapons, blood and dying */
static int drops(void) { int n = 0; for (int i = 0; i < BL_MAXD; i++) n += g_blood.d[i].alive; for (int i = 0; i < BL_MAXS; i++) n += g_blood.sp[i].used; return n; }
/* the built-in gunfight: on their feet until they are dead, nobody flies about, and the dead stay down */
static void gunfight(void)
{
    static const int W[] = { WHO_TREY, WHO_KAI, WHO_BREAD, WHO_WEBSIM, WHO_CICI, WHO_CLOCKWISE }; for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) despawn(&g_pets[i]);
    for (int i = 0; i < 6; i++) spawn(W[i], NULL); for (int i = 0; i < g_nmod; i++) if (g_mod[i].on && strcmp(g_mod[i].id, "guns-for-everyone")) { char q[100]; snprintf(q, sizeof q, "modtog\n%s", g_mod[i].id); free(cw_ui_call(q)); }
    run(8); int limp = 0, died = 0, up = 0, was[WHO_COUNT] = { 0 }; double high = 0; if (!get("guns-for-everyone")->L) free(cw_ui_call("modtog\nguns-for-everyone"));
    for (int i = 0; i < 6; i++) { Pet *p = &g_pets[W[i]]; for (int k = 0; k < 60 && !(sc_free(p) && p->st == ST_STAND); k++) run(0.2); }
    mod_tool(WHO_TREY, "spawn_guns", "");
    for (int f = 0; f < 60 * 5; f++) {
        run(0.2);
#ifdef FIGHTPIC
        FIGHTPIC
#endif
        int left = 0; for (int i = 0; i < 6; i++) left += !g_pets[W[i]].dead;      /* (the last one standing goes back to climbing and falling off things) */
        for (int i = 0; i < 6; i++) { Pet *p = &g_pets[W[i]]; if (!p->alive) continue; if (getenv("V") && !p->dead && (p->st == ST_RAGDOLL || p->hop < -40)) printf("  %.1f %ls st %d hop %.0f hp %.0f\n", f * 0.2, CHARS[W[i]].name, p->st, p->hop, p->hp); if (p->dead && !was[W[i]]) died++; if (!p->dead && was[W[i]]) up++; was[W[i]] = p->dead;
            if (left > 1 && !p->dead && p->hp < HP_MAX && p->st == ST_RAGDOLL) limp++; double h = ground_y(p) - frame_low(p, F_STAND) - p->py; if (left > 1 && !p->plat && p->hp < HP_MAX && h > high) high = h; }
    }
    printf("gunfight: %d died, %d got up again, limp %d, %.0f px high\n", died, up, limp, high);
    /* "Spawn gun": one gun, for one of them, who shoots at the others. Put away, it is quiet */
    { Mod *m = get("guns-for-everyone"); int n = mod_menu_build(&g_pets[WHO_KAI]), one = -1, away = -1; for (int i = 0; i < n; i++) { if (!wcscmp(g_mline[i].t, L"Spawn gun")) one = g_mline[i].cmd; if (!wcscmp(g_mline[i].t, L"Put the guns away")) away = g_mline[i].cmd; } OK(one >= 0 && away >= 0);
      handle_cmd(&g_pets[WHO_KAI], away); run(1); handle_cmd(NULL, IDM_REVIVE_ALL); run(6); for (int i = 0; i < 6; i++) g_pets[W[i]].hp = HP_MAX;
      mod_menu_build(&g_pets[WHO_KAI]); handle_cmd(&g_pets[WHO_KAI], one); int most = 0, kai = 0, dead = 0; double hurt = 0;
      for (int f = 0; f < 300; f++) { run(0.2); int g = 0; for (int i = 0; i < MOD_THINGS; i++) if (g_thing[i].m == m && g_thing[i].who) { g++; kai |= g_thing[i].who == WHO_KAI + 1; } if (g > most) most = g; }
      for (int i = 0; i < 6; i++) { dead += g_pets[W[i]].dead; hurt += HP_MAX - g_pets[W[i]].hp; } printf("one gun: %d at most, Kai %d, %d dead, %.0f hurt\n", most, kai, dead, hurt); OK(most == 1 && kai && dead >= 1 && !g_pets[WHO_KAI].dead); OK(!m->err[0]); }
    OK(died >= 3); OK(up == 0); OK(limp < 60);      /* (a fifth of a second each, of six pets in five minutes) */
}
/* cw.api 5: copies, sizes, clicks, beams, their own moves, waiting, sub-menus */
static void api5(int seed)
{
    static const char *const code =
        "local function T(x) if type(x) ~= 'string' then x = tostring(x) end cw.store[x] = (cw.store[x] or 0) + 1 end\n"
        "for i = 1, 3 do cw.menu('g' .. i, function() end, { group = 'Things' }) end cw.menu('only', function() end, { only = 'Kai' }) for i = 1, 5 do cw.menu('m' .. i, function() end) end\n"
        "local box = cw.thing{ x = 300, y = 300, radius = 20, life = 60, reach = 40, draw = function(g) g.fill(-20, -20, 40, 40, 'red') end, click = function(it, x, y, b) if x > 5 and x < 15 and y > 5 and y < 15 then T('click ' .. b) end if b == 'right' then return false end end }\n"
        "cw.run(function() local k, t = cw.pet('Kai'), cw.pet('Trey') local two = k:duplicate() assert(two and two ~= k and tostring(two) == 'Kai 2' and two.copy_of == 'Kai' and k.copy_of == nil and cw.pet('Kai 2') == two, 'copy')\n"
        " cw.wait_until(function() return two.on_ground and not two.busy and k.on_ground and not k.busy end, 20) assert(two:say('hi')) T('copy')\n"
        " local h = two.height assert(cw.wait_until(function() return two:resize(0.5) end, 20), 'resize') assert(math.abs(two.height / h - 0.5) < 0.1 and two.scale == 0.5) T('small')\n"
        " assert(cw.wait_until(function() return two:free() or not two.busy end, 9)) assert(cw.wait_until(function() local r = two:perform{ pose = 'point', seconds = 0.5 } return r end, 30), 'perform') T('perform')\n"
        " assert(cw.wait_until(function() return t:is('Trey') and t:evil(true) end, 30), 'evil at all') cw.wait(0.2) assert(t.is_evil == true, 'evil') t:evil(false) cw.wait(0.2) assert(t.is_evil == false) T('evil')\n"
        " assert(cw.wait_until(function() if not t.on_ground and not t.dead then t:free() end return t.on_ground and not t.dead end, 60), 'down') local hp assert(cw.wait_until(function() hp = t.hp return t.on_ground and not t.dead and k:beam(t, { color = 'purple', damage = 20 }) end, 30), 'beam at all') cw.wait(0.5) assert(t.hp < hp and not t.on_ground, 'beam') T('beam')\n"
        " assert(cw.wait_until(function() return k:beam() end, 30)) assert(k:beam({ x = 100, y = 100 }, { through = true, from = 'hand' })) assert(cw.beam(0, 0, 1500, 700)) cw.wait(1)\n"
        " assert(k:ask('Play?', { 'Yes', 'No' }, function(a) T('said ' .. tostring(a)) end, { seconds = 3 })) cw.ask('Who?', { 'A', 'B' }, function(a) T('who ' .. a) end, { x = 700, y = 200, size = 1 })\n"
        " assert(cw.wait_until(function() return cw.pet('Kai'):rko(t) end, 30), 'rko') cw.wait(12) T('rko') two:bye() end)\n";
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) despawn(&g_pets[i]); for (int i = 0; i < g_nmod; i++) if (g_mod[i].on) { char q[100]; snprintf(q, sizeof q, "modtog\n%s", g_mod[i].id); free(cw_ui_call(q)); }
    ready(WHO_KAI); ready(WHO_TREY); put("five", code); run(0.5); Mod *m = get("five"); if (m->err[0]) printf("api5: %s\n", m->err); OK(!m->err[0]);
    { int n = mod_menu_build(&g_pets[WHO_KAI]), t = mod_menu_build(&g_pets[WHO_TREY]), th = 0, own = 0; OK(n == 9 && t == 8); for (int i = 0; i < t; i++) { th += !wcscmp(g_mline_g[g_mline[i].g], L"Things") && g_mline[i].g; own += g_mline[i].g && !wcscmp(g_mline_g[g_mline[i].g], L"five"); } OK(th == 3 && own == 5); }
    int k = -1; for (int i = 0; i < MOD_THINGS; i++) if (g_thing[i].m == m && g_thing[i].tap) k = i; OK(k >= 0 && !thing_click(GHOST0 + MOD_THINGS - 1, 0, 0, 1) && !thing_click(3, 0, 0, 1));
    if (k >= 0) { int d = (int)lround(10 * g_thing[k].s); OK(thing_click(GHOST0 + k, 300 + d, 300 - d, 1)); run(0.2); thing_click(GHOST0 + k, 300 + d, 300 - d, 2); run(0.2); OK(!g_thing[k].m); }
    {   /* dragging, by mouse or finger, and typing */
        const char *six = "local function T(s) cw.log('T ' .. s) end\n"
            "bed = cw.thing{ x = 900, y = 300, wide = 60, high = 30, reach = 70, life = 1e9, draw = function(g) g.fill(-55, -10, 110, 14, 'white') end, catch = function(it, who) T('bed ' .. tostring(who.name or 'thing')) end }\n"
            "pill = cw.thing{ x = 300, y = 300, radius = 10, life = 2, gravity = 1, stays = true, reach = 20, throw = true, drag = function(it, x, y) moved = (moved or 0) + 1 end, draw = function(g) g.fill(-10, -10, 20, 20, 'red') end,\n"
            " step = function(it) if not it.held and not it.free then it.vy = 0 it.y = 300 end end, grab = function() T('grab') end, click = function() T('tap') end, drop = function(it, x, y, pet, on) it.free = false T('drop ' .. math.floor(x + 0.5) .. ' ' .. math.floor(y + 0.5) .. ' ' .. tostring(pet) .. ' ' .. tostring(on == bed)) end }\n"
            "cw.on('second', function() if not asked then asked = cw.pet('Kai'):input('Name?', function(t, p) T('typed ' .. tostring(t) .. ' ' .. tostring(p)) if t then asked = false end end) assert(not cw.input('Again?', print)) end end)\n";
        put("six", six); run(0.3); Mod *q = get("six"); if (q->err[0]) printf("api6: %s\n", q->err); OK(!q->err[0]); int h = -1; for (int i = 0; i < MOD_THINGS; i++) if (g_thing[i].m == q && g_thing[i].drag) h = i; OK(h >= 0 && thing_drags(GHOST0 + h));
        if (h >= 0) {
            g_button = 1; g_cx = 302; g_cy = 301; OK(thing_click(GHOST0 + h, 302, 301, 1)); run(0.2); g_button = 0; run(0.2); OK(logged("T tap") && !logged("T grab"));
            g_button = 1; OK(thing_click(GHOST0 + h, 302, 301, 1)); run(0.1); for (int i = 1; i <= 10; i++) { g_cx = 302 + 60 * i; run(0.08); } run(3); OK(logged("T grab") && g_thing[h].m == q && abs(g_thing[h].x + g_thing[h].n / 2 - 900) < 3); g_button = 0; run(0.2); OK((logged("T drop 900 300 nil true") || logged("T drop 900 300 Kai true") || logged("T drop 900 300 Trey true") || logged("T drop 900 300 Bread true")) && logged("T bed thing"));      /* (whoever flies by just then) */ OK(!g_thing_hold.on);
        }
        for (int i = 0; i < 40 && !g_ask.m; i++) run(0.5); OK(g_ask.m == q && g_ai.writing == WHO_KAI + 1 && strstr(mod_hint(), "Name?")); { char b[200]; box_hint(&g_pets[WHO_KAI], b, sizeof b); OK(strstr(b, "Name?")); } ai_talk(WHO_KAI, "Bob \"x\""); run(0.2); OK(logged("T typed Bob \"x\" Kai") && !g_ai.writing && !g_ask.m);
        for (int i = 0; i < 40 && !g_ask.m; i++) run(0.5); OK(g_ask.m == q); ai_talk(WHO_KAI, ""); run(0.2); OK(logged("T typed nil Kai"));
        OK(!q->err[0]); if (q->err[0]) printf("api6: %s\n", q->err); free(cw_ui_call("modtog\nsix")); run(0.3); g_cx = g_cy = 5;
    }
    int twin = -1, asked = 0; for (int s = 0; s < 900 && m->L && !m->err[0]; s++) {
        run(0.2); for (int i = WHO_CUSTOM0; i < WHO_COUNT; i++) if (g_pets[i].alive && g_copy[i]) twin = i; for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && g_pets[i].dead) revive(&g_pets[i]);
        for (int i = 0; i < MOD_THINGS && !asked; i++) if (g_thing[i].m == m && g_thing[i].tap && abs(g_thing[i].x + g_thing[i].n / 2 - 700) < 3) { asked = 1; thing_click(GHOST0 + i, 700 + 15, 200 + 8, 1); }
        if (twin >= 0 && !g_pets[twin].alive) break;
    }
    if (m->err[0]) printf("api5: %s\n", m->err); OK(!m->err[0]); OK(twin >= 0 && !g_pets[twin].alive && !who_exists(twin)); { Pet *k = &g_pets[WHO_KAI]; OK(k->alive); }
    if (mod_begin(m, "save")) mod_run(m, 0, 0, MOD_FUEL);
    { char p[640]; size_t n; mod_data(m, p, sizeof p); char *t = mod_read(p, &n); static const char *const W[] = { "click left", "click right", "copy", "small", "perform", "evil", "beam", "said nil", "who B", "rko" }; for (int i = 0; i < 10; i++) if (!t || !strstr(t, W[i])) { printf("FAIL api5: no \"%s\"\n", W[i]); bad++; } free(t); }
    put("five", NULL);
    /* one more of everybody, doing what they do */
    int most = 0, all = 0; for (int w = seed % 4; w < WHO_CUSTOM0; w += 4) { all++;
        for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) despawn(&g_pets[i]); spawn(w, NULL); spawn(w == WHO_KAI ? WHO_TREY : WHO_KAI, NULL); run(1.5); Pet *a = copy_of(&g_pets[w]), *b = copy_of(a ? a : &g_pets[w]); OK(a && b && a != b); if (!a || !b) continue; OK(!wcsncmp(CHARS[b->who].name, CHARS[w].name, wcslen(CHARS[w].name)));
        run(1.5); int did = 0; for (int i = 0; i < 30 && !did; i++) { did = start_unique(a); run(0.2); } most += did; run(2.5); if (b->alive) begin_bye(b); if (w % 3 == 0) despawn(&g_pets[w]); run(1);
    }
    printf("copies: %d of %d did their own thing\n", most, all); OK(most > all / 2);
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) despawn(&g_pets[i]); spawn(WHO_KAI, NULL); run(1); int n = 0; while (n < 12 && copy_of(&g_pets[WHO_KAI])) n++; OK(n == CW_CUSTOM); run(3); for (int i = WHO_CUSTOM0; i < WHO_COUNT; i++) despawn(&g_pets[i]);
}
static void arms(void)
{
#define T3 "local function must(n,v) if not v then error('check '..n) end end local t,k,b=cw.pet('trey'),cw.pet('kai'),cw.pet('bread') cw.store.n=0 "
#define GOOD(s) do { run(s); if (get("t2")->err[0]) printf("t2: %s\n", get("t2")->err); OK(!get("t2")->err[0]); } while (0)
    Pet *t = &g_pets[WHO_TREY], *k = &g_pets[WHO_KAI], *b = &g_pets[WHO_BREAD];
    ready(WHO_TREY); ready(WHO_KAI); ready(WHO_BREAD);
    for (int f = 0; f < 6000 && !(uq_free(t) && uq_free(k) && uq_free(b) && !t->rb_on && !k->rb_on && !b->rb_on); f++) frame(); t->hp = k->hp = b->hp = HP_MAX;      /* all at once: while one gets ready, another can be knocked over or hurt */
    put("t2", T3 "for _,p in ipairs{t,k,b} do local dx,dy=p.hand_x-p.x,p.y-p.hand_y must(1,math.abs(dx)<120*p.size and dy>-60 and dy<220*p.size and p.hand_angle>=-180 and p.hp==100) end must(2,not pcall(function() t.hp=3 end))"
        "local g=t:hold('pistol') must(3,g and t:holding()==g and g.weapon=='pistol') local x,y=g:tip() must(4,math.abs(x-t.x)<100 and t.y-y<160) must(5,not pcall(t.hold,t,'banana')) must(6,b:hold(function(q) q.dot(0,0,5,'red') end) and k:hold(cw.sprite('ab',{a='red',b='blue'})))"
        "local far,n=0,0 cw.every(0.03,function() n=n+1 end) cw.after(0.3,function() t:push(700,900) end) cw.after(5,function() must(7,n>100) end)");
    { double far = 0; for (int f = 0; f < 6 / FRAME_DT; f++) { frame(); for (int i = 0; i < MOD_THINGS; i++) if (f > 5 && g_thing[i].m && g_thing[i].who == WHO_TREY + 1 && !t->dragging) { double x, y, a; mod_hand(t, &x, &y, &a); Shot *q = &g_ghost_img[i]; x = hypot(q->x + q->w * 0.5 - x, q->y + q->h * 0.5 - y); if (x > far) far = x; } } printf("gun at most %.1f px from the hand\n", far); OK(far < 12); }
    GOOD(0.1); int n = 0; for (int i = 0; i < MOD_THINGS; i++) n += g_thing[i].m != NULL && g_thing[i].who; if (n != 3) printf("%d held\n", n); OK(n == 3); put("t2", NULL); n = 0; for (int i = 0; i < MOD_THINGS; i++) n += g_thing[i].m != NULL; OK(n == 0);
    /* a pose of its own points the arm there, whichever way he looks */
    for (int q = 0; q < 10; q++) { ready(WHO_TREY); put("t2", T3 "local at={0,40,-40} local function go(i,f) if not at[i] then if f>0 then return go(1,-1) end cw.store.n=99 return end must(8,t:act{seconds=0.4,step=function(p,s) p.facing=f if s>0.2 and not (math.abs(p.hand_angle-at[i])<14 and (p.hand_x-p.x)*f>8) then error('at '..at[i]..' f '..f..' is '..p.hand_angle..' x '..p.hand_x-p.x) end return 'aim',at[i] end,done=function() if t.state=='ragdoll' then error('knocked over') end cw.after(0.05,function() go(i+1,f) end) end}) end go(1,1)"
        "cw.after(8,function() must(10,cw.store.n==99) end)"); run(9); if (!get("t2")->err[0] || q == 9) break; put("t2", NULL); run(3); }      /* (somebody may have run him over in the middle of it: once more, a real mistake fails every time) */
    GOOD(0.1);
    ready(WHO_TREY); put("t2", T3 "local i=0 t:act{seconds=6,step=function(p,s) i=i+1 return {arm=(i*5)%360,forearm=30,lean=5,nod=0/0,reach=1.5,leg=20} end}"); GOOD(6);      /* more poses than there is room for */
    /* the real thing */
    handle_cmd(NULL, IDM_REVIVE_ALL); handle_cmd(NULL, IDM_CLEAN); for (int i = 0; i < 20; i++) { ready(WHO_KAI); ready(WHO_TREY); if (!k->rb_on && !t->rb_on && k->st != ST_RAGDOLL && uq_free(k) && uq_free(t)) break; run(1); } patch_up(k); patch_up(t); k->hp = t->hp = HP_MAX; OK(!drops()); int w = k->nwounds;
    put("t2", T3 "cw.on('shot',function(p,n,by) if p==k and cw.store.n==0 then cw.store.n=1 must(11,by==t and n>9 and n<11) end end) must(12,k:shot{weapon='pistol',damage=10,from=t,stand=true}) must(13,k.hp>89 and k.hp<91 and k.wounds>0 and k.bleeding and k.state~='ragdoll') cw.after(0.5,function() must(14,cw.store.n==1) end)");
    GOOD(0.1); OK(k->nwounds == w + 1 && drops() > 5); GOOD(1);
    put("t2", T3 "cw.on('die',function(p,by) must(15,p==k and by==t) cw.store.n=2 end) t:hold('shotgun') k:hold('knife') must(16,k:kill(t) and k.dead and k.hp==0) cw.after(1,function() must(17,cw.store.n==2 and not k:holding() and not k:kill()) must(18,k:shot()) k:revive() end) cw.after(1.5,function() must(19,not k.dead and k.hp==100) end)"); GOOD(3); OK(!k->dead);
    ready(WHO_TREY); ready(WHO_KAI); g_weapon = GUN_MACHINE; put("t2", T3 "local ok=k:damage(30,t) must(20,ok and k.hp>69 and k.hp<71) must(21,k:shot{weapon='shotgun',damage=5}) must(22,k:bleed(30) and b:bleed{count=5,angle=90} and cw.blood(400,300,{count=9,oil=true})) cw.clean() k:patch() must(23,k.hp==100)"); GOOD(0.2); OK(g_weapon == GUN_MACHINE && g_shot_dmg < 0); g_weapon = 0;
    /* alive again at once, and a picture the pets stand in front of */
    ready(WHO_TREY); ready(WHO_KAI); put("t2", T3 "k:kill() cw.after(3,function() must(30,k.dead) must(31,k:revive(true) and not k.dead and k.hp==100 and k.state=='stand') cw.store.n=30 end) cw.thing{x=300,y=300,behind=true,life=9,draw=function(g) g.disc(0,0,20,'red') end}"); GOOD(4); OK(!k->dead);
    { int u = 0; for (int i = 0; i < MOD_THINGS; i++) u += g_thing[i].m && g_thing[i].behind && g_thing[i].under; OK(u == 1); } put("t2", NULL);
    /* a whole fight: aims, fires, and it hits */
    for (int q = 0, again = 0; q < 3; q++) {
        static const char *const W[] = { "pistol", "machine gun", "knife" }; char c[700]; handle_cmd(NULL, IDM_REVIVE_ALL); run(3); for (int i = 0; i < 9000 && !(uq_free(t) && uq_free(k) && uq_free(b)); i++) frame(); OK(uq_free(t) && uq_free(k)); t->plat = k->plat = 0; t->px = 500; k->px = 760; t->py = k->py = ground_y(t); set_state(k, ST_STAND, 400); set_state(t, ST_STAND, 400); patch_up(k); b->px = 1200; b->plat = 0; b->py = ground_y(b); set_state(b, ST_STAND, 400); frame();
        snprintf(c, sizeof c, T3 "t:hold('%s') local hit=0 cw.on('shot',function(p,n,by) if by==t then hit=hit+n end end) if t.busy then error('busy '..t.state) end must(24,t:shoot_at(k,{shots=%d,damage=20,spread=1,stand=true})) cw.after(7,function() must(25,hit>=19) end) must(26,#cw.near(k.x,k.y,60)==1 and cw.near(k.x,k.y,5000)[1]==k) must(27,cw.ray(t.x,t.y-50,k.x+300,k.y-50,t)==k)", W[q], q == 1 ? 4 : 1); put("t2", c); frame(); frame(); if (strstr(get("t2")->err, "busy") && again++ < 20) { q--; put("t2", NULL); run(2); continue; } run(8); if (get("t2")->err[0] && again++ < 20) { q--; put("t2", NULL); run(2); continue; } GOOD(0.1);      /* (somebody got busy or in the way: once more) */
    }
    /* messages, windows, things that meet */
    put("t2", T3 "local got cw.on('message',function(n,x,from) got=n..x..from end) cw.after(1,function() must(28,got=='hi5t3') end) local a=cw.thing{x=300,y=100,vx=200,draw=function() end,touch=function(o,q) cw.store.n=7 return false end} cw.thing{x=380,y=100,draw=function() end} cw.after(1,function() must(29,cw.store.n==7 and not a.id) end)"); put("t3", "cw.send('hi',5) cw.on('message',function() error('its own') end)"); GOOD(1.5); OK(!get("t3")->err[0]);
    put("t3", NULL); put("t2", NULL); handle_cmd(NULL, IDM_REVIVE_ALL); handle_cmd(NULL, IDM_CLEAN); run(3);
}
static void fails(void)
{
    blames("local function wobble(p) local x = nil + 1 end\ncw.on('tick', function(dt) wobble() end)", "wobble()", "arithmetic");
    blames("cw.on('second', function() local t = nil; t.x = 1 end)", "cw.on('second')", "index");
    blames("cw.every(1, function() error('oh no') end)", "cw.every(1)", "oh no");
    blames("local film = function() cw.wait(0.2) error('cut') end\ncw.run(film)", "film()", "cut");
    blames("local t = {}\nfunction t.jump(p) cw.pet('trey'):walk_to('x') end\ncw.after(0.5, function() t.jump() end)", "t.jump()", "number");
    blames("cw.every(0.5, function() local x = cw.option(5) end)", "cw.every(0.5), calling option,", "table");
    blames("local x = = 1", "", "unexpected symbol"); blames("cw.nothing()", "the main part", "nothing");
    blames("cw.every(0.1, function() while true do end end)", "cw.every(0.1)", "took too long");
    put("Bad one", "cw.mod{name='Bad mod'} print('hello') cw.every(0.1, function() error({}) end)"); put("Good one", "print('good', 1)"); run(1);
    OK(!strcmp(g_note[0], "Bad mod"));
    int a = 0, b = 0, many = 0; for (int i = 0; i < g_mod_logn; i++) { a += !strcmp(g_mod_log[i].mod, "Bad one"); b += !strcmp(g_mod_log[i].mod, "Good one"); if (g_mod_log[i].n > 3) many = 1; } OK(a && b && many);
    char *u = cw_ui_call("state"); OK(strstr(u, "\"modlog\":[{\"m\":")); OK(js_get(js_root(u), "modlog")); free(u);
    mods_see("Bad one"); OK(g_pages == 1); u = cw_ui_call("state"); OK(strstr(u, "\"goto\":\"modlog:Bad one\"")); free(u);
    u = cw_ui_call("modunlog\nBad one"); free(u); a = b = 0; for (int i = 0; i < g_mod_logn; i++) { a += !strcmp(g_mod_log[i].mod, "Bad one") && strstr(g_mod_log[i].t, "hello"); b += !strcmp(g_mod_log[i].mod, "Good one"); } OK(!a && b);
    for (int i = 0; i < 600; i++) { char t[500]; int k = i % 90; memset(t, 'x', k); t[k] = 0; for (int q = 0; q < 95; q++) strcat(t, q % 3 ? "\xe2\x82\xac" : "\xf0\x9f\x98\x80"); mod_logs("long", t); }
    OK(g_mod_logn == MOD_LOGS); u = cw_ui_call("state"); OK(!strstr(u, "\\ufffd")); free(u); u = cw_ui_call("modunlog"); free(u); OK(!g_mod_logn);
    put("Bad one", NULL); put("Good one", NULL); frame();
}
/* more pictures than fit into memory: the ones nobody draws make room and come back; all at once, they come in smaller */
static void crowd(void)
{
    static unsigned char z[1 << 21]; size_t un, an; char *png = slurp("mods/ufo/textures/ufo.png", &un), home[256];
    static const char CODE[] = "h={} for i=1,6 do h[i]=cw.image('t/'..i..'.png',{columns=4}) end which=0 cw.every(0.01,function() end)"
        "cw.menu('crowd',function(q) q:act{seconds=60,draw=function(g,t) if t<15 then local i=1+t*2//1%6 if t*2%1<0.9 then g.image(h[i],0,60,40,{frame=t*9//1}) end else for i=1,6 do g.image(h[i],0,20*i,40) end end end} end)";
    const char *name[7] = { "main.lua", "t/1.png", "t/2.png", "t/3.png", "t/4.png", "t/5.png", "t/6.png" }; const unsigned char *d[7]; size_t len[7]; d[0] = TXT(CODE); len[0] = sizeof CODE - 1; for (int i = 1; i < 7; i++) { d[i] = (unsigned char *)png; len[i] = un; }
    int w, h; const char *why; uint32_t *px = png_read((unsigned char *)png, un, &w, &h, &why); free(px); size_t one = (size_t)w * h * 6, was = g_img_most; g_img_most = one * 5 / 2;
    ready(WHO_TREY); free(give("crowd.zip", z, zip_of(z, 7, name, d, len))); Mod *m = get("crowd"); OK(m && m->L && !m->err[0] && m->nimg == 6); if (!m || !m->L) { g_img_most = was; return; }
    int on, cmd, back = 0, small = 0, seen[6] = { 0 }; size_t most = 0; static unsigned char out[WHO_COUNT]; for (int i = 0; i < WHO_COUNT; i++) if ((out[i] = i != WHO_TREY && g_pets[i].alive)) despawn(&g_pets[i]);      /* (nobody who runs him over in the middle of it) */
    run(2.5); ready(WHO_TREY); for (int i = 0; i < mod_menus(); i++) if (!wcscmp(mod_menu_line(i, &cmd, &on), L"crowd")) break; handle_cmd(&g_pets[WHO_TREY], cmd);
    for (int f = 0; f < 20 / FRAME_DT; f++) {
        int had[6]; for (int i = 0; i < 6; i++) had[i] = m->img[i]->n && !m->img[i]->lo; frame(); size_t sum = 0;
        for (int i = 0; i < 6; i++) { ModImg *q = m->img[i]; if (q->n) sum += img_mem(q, q->lo); if (!had[i] && q->n && !q->lo) back++; if (q->n && q->lo) small++; seen[i] |= q->n > 0; OK(!q->n || q->px[q->lo]); if (bad > 5) return; }
        OK(sum == m->imgmem); if (sum > most) most = sum; if (bad > 5) return;
    }
    OK(!m->err[0]); if (m->err[0]) printf("%s\n", m->err); for (int i = 0; i < 6; i++) OK(seen[i]); OK(back >= 2 && small > 0 && most <= g_img_most + one); for (int i = 0; i < WHO_COUNT; i++) if (out[i] && !g_pets[i].alive) spawn(i, NULL);
    printf("crowd: %d came back, at most %.1f pictures in memory\n", back, (double)most / one); g_img_most = was; free(png); free(cw_ui_call("moddel\ncrowd")); run(0.2); OK(!get("crowd")->L);
}
static void packs(int seed)
{
    static unsigned char z[1 << 21]; size_t un, an, n; char *png = slurp("mods/ufo/textures/ufo.png", &un), *ant = slurp("mods/ufo/textures/antennas.png", &an), *u; OK(un > 1000 && an > 300); (void)seed;
    static const char MAN[] = "\xef\xbb\xbf{\"name\": \"My \\\"hat\\\"\", \"description\": \"what it does\", \"author\": \"Bob\", \"version\": \"1.2\"}";
    static const char CODE[] = "local m = require 'more' assert(m.x == 5) local h = cw.image('textures/hat.png', {columns=4}) assert(h.width==160 and h.height==88 and h.frames==4) assert(cw.image('textures/a b.png'))"
        "assert(not pcall(cw.image,'nope.png')) assert(not pcall(cw.image,'../../settings.ini')) assert(not pcall(cw.image,'/etc/passwd')) assert(not pcall(cw.image,'main.lua')) assert(not pcall(require,'../x'))"
        "local p=cw.pet('trey') local w=p:carry(h,{at='head',y=30,height=30}) assert(w) w:change{frame=2,angle=30,flip=true,alpha=0.5} cw.after(2,function() w:remove() assert(w:change{}==false)"
        "local t={} for i=1,6 do t[i]=p:carry(h,{at=({'body','hand','head'})[i%3+1],x=i*60-200,y=i*30,width=50}) assert(t[i]) end assert(p:carry(h)==nil) cw.store.six=true end)"
        "cw.menu('hat',function(q) assert(q:act{seconds=2,draw=function(g,t) g.image(h,0,200,{width=300,frame=t*9//1,angle=t*100}) g.image(h,g.head_x,g.head_y,9) assert(not pcall(g.image,{width=1},0,0)) cw.store.drawn=true end}) end)";
    const char *name[] = { "my hat/", "__MACOSX/my hat/main.lua", "my hat/manifest.json", "my hat/main.lua", "my hat/more.lua", "my hat/textures/hat.png", "my hat/textures/a b.png" };
    const unsigned char *d[] = { (const unsigned char *)"", (const unsigned char *)"junk", (const unsigned char *)MAN, (const unsigned char *)CODE, (const unsigned char *)"return {x=5}", (const unsigned char *)png, (const unsigned char *)ant };
    size_t len[] = { 0, 4, sizeof MAN - 1, sizeof CODE - 1, 12, un, an };
    ready(WHO_TREY); n = zip_of(z, 7, name, d, len); u = give("my hat (1).zip", z, n); OK(strstr(u, "My \\\"hat\\\"") && strstr(u, "\"dir\":2") && strstr(u, "\"author\":\"Bob\"")); OK(js_get(js_root(u), "modprompt") != NULL); free(u);
    Mod *m = get("my hat (1)"); OK(m); if (!m) return; if (m->err[0]) printf("zip: %s\n", m->err); OK(m->L && !m->err[0] && m->nimg == 2); OK(wears(WHO_TREY, "my hat (1)") && !wears(WHO_KAI, "my hat (1)"));
    run(4); if (m->err[0]) printf("zip: %s\n", m->err); OK(!m->err[0]); if (g_pets[WHO_TREY].alive) { ready(WHO_TREY); int on, cmd; mod_menu_line(mod_menus() - 1, &cmd, &on); handle_cmd(&g_pets[WHO_TREY], cmd); run(3); } if (m->err[0]) printf("zip: %s\n", m->err); OK(!m->err[0]);
    free(cw_ui_call("modtog\nmy hat (1)")); OK(!m->L && !m->nimg && !m->zip && !wears(WHO_TREY, "my hat (1)")); u = cw_ui_call("state"); OK(strstr(u, "\"version\":\"1.2\"")); free(u); free(cw_ui_call("modtog\nmy hat (1)")); OK(m->L);
    free(cw_ui_call("moddel\nmy hat (1)")); run(0.2); OK(!get("my hat (1)")->L); { char p[700]; mod_root(p, sizeof p, "my hat (1).zip"); OK(!mod_stamp(p)); }
    /* cut off and shuffled ones: whatever is in them, no crash and no hang */
    char home[256], e[256]; unsigned at[4]; size_t k; static unsigned char y[1 << 21];
    for (int i = 0; i < 3000; i++) {
        size_t c = n; memcpy(y, z, n); if (i % 3 == 0) c = (size_t)rnd(0, (int)n); for (int j = rnd(0, 8); j > 0 && c; j--) y[rnd(0, 1) && c > 700 ? c - 1 - rnd(0, 690) : rnd(0, (int)c - 1)] = (unsigned char)rnd(0, 255);
        unsigned char *q = malloc(c + 1); memcpy(q, y, c); if (zip_home(q, c, home)) for (int j = 0; j < 7; j++) { char *f = zip_file(q, c, home, j ? name[j] + 7 : "main.lua", MOD_FILE, &k); if (f) OK(f[k] == 0); free(f); } for (unsigned j = 0; j < 9; j++) zip_entry(q, c, j, e, at); free(q);
    }
    for (int i = 0; i < 1500; i++) {
        const char *s = i & 1 ? png : ant; size_t c = i & 1 ? un : an; unsigned char *q = malloc(c); memcpy(q, s, c); for (int j = rnd(1, 6); j > 0; j--) q[rnd(0, 2) ? rnd(8, 40) : rnd(8, (int)c - 1)] = (unsigned char)rnd(0, 255); if (i % 5 == 0) c = (size_t)rnd(0, (int)c);
        int w, h; const char *why; uint32_t *px = png_read(q, c, &w, &h, &why); OK(!px == !!why); free(px); free(q);
    }
    /* the ones that are not mods */
    u = give("x.zip", TXT("PK\3\4 not really")); OK(strstr(u, "no main.lua")); free(u); u = give("..\\x.zip", z, n); OK(!strstr(u, "\"id\":\"..")); free(u); u = give("x.exe", TXT("MZ")); OK(!get("x")); free(u);
    /* folders */
    char p[700]; const char *F[] = { "fold/fold/main.lua", "fold/fold/manifest.json", "fold/fold/t/p.png" };
#ifdef _WIN32
#define mkdir(a, b) _mkdir(a)
#endif
    mod_root(p, sizeof p, "fold"); mkdir(p, 0755); mod_root(p, sizeof p, "fold/fold"); mkdir(p, 0755); mod_root(p, sizeof p, "fold/fold/t"); mkdir(p, 0755);
    mod_root(p, sizeof p, F[1]); mod_write(p, TXT("{\"name\":\"Folder\"}")); mod_root(p, sizeof p, F[2]); mod_write(p, ant, an); mod_root(p, sizeof p, F[0]); mod_write(p, TXT("local h=cw.image('t/p.png') cw.pet('trey'):carry(h)")); mods_scan();
    m = get("fold"); OK(m && m->L && m->dir == 1 && !m->err[0] && m->nimg == 1 && !strcmp(m->name, "Folder")); if (m && m->err[0]) printf("folder: %s\n", m->err);
    lua_State *was = m ? m->L : NULL; (void)was; mod_root(p, sizeof p, F[2]); mod_write(p, png, un); mods_scan(); OK(m && m->nimg && m->img[0]->w == 640);        /* a new texture: it started again */
    mod_root(p, sizeof p, F[1]); mod_write(p, TXT("{\"name\" \"Folder\"")); mods_scan(); OK(m && strstr(m->err, "manifest.json") && m->L);
    for (int i = 0; i < 3; i++) { mod_root(p, sizeof p, F[i]); remove(p); } mods_scan(); OK(!m->L); free(png); free(ant);
}
/* switched off stays off, whatever is added; deleted is deleted, a folder too; and a menu line works on somebody who is busy */
static void managing(void)
{
    static const char A[] = "cw.mod{ name = 'Twin', version = '1' }\ncw.menu('Do it', function(p) cw.log(p.busy and 'was busy' or 'was free') end)";
    static const char MA[] = "{\"name\":\"Twin\",\"version\":\"1\"}"; const char *N[] = { "main.lua", "manifest.json" }; const unsigned char *D[] = { (const unsigned char *)A, (const unsigned char *)MA }; size_t L[] = { sizeof A - 1, sizeof MA - 1 };
    unsigned char z[4000]; size_t n = zip_of(z, 2, N, D, L); char p[700], q[700];
    free(give("twin.zip", z, n)); run(0.2); OK(get("twin") && get("twin")->L); free(cw_ui_call("modtog\ntwin")); OK(!get("twin")->L);
    free(give("other.lua", (const unsigned char *)"local x = 1", 11)); run(5); OK(get("other")->L && !get("twin")->L && !get("twin")->on);
    free(give("twin.zip", z, n)); run(3); OK(!get("twin")->L);                               /* the same again: still off */
    free(cw_ui_call("modtog\ntwin")); OK(get("twin")->L); free(give("twin (1).zip", z, n)); run(3); OK(get("twin (1)")->L && !get("twin")->on && !get("twin")->L);      /* a second copy: one of them at a time */
    char *u = cw_ui_call("moddel\ntwin (1)"); OK(!strstr(u, "\"error\"")); free(u); run(3); OK(!get("twin (1)")->stamp && !get("twin")->L);
    /* a zip and a folder of the same name: the other one does not take over */
    mod_root(p, sizeof p, "twin"); mod_mkdir(p); mod_root(p, sizeof p, "twin/main.lua"); mod_write(p, A, sizeof A - 1); mod_root(p, sizeof p, "twin/manifest.json"); mod_write(p, MA, sizeof MA - 1);
    if (!get("twin")->on) free(cw_ui_call("modtog\ntwin")); run(3); u = cw_ui_call("moddel\ntwin"); OK(strstr(u, "second copy")); free(u); run(3); OK(!get("twin")->L && !get("twin")->on && get("twin")->stamp);
    u = cw_ui_call("moddel\ntwin"); OK(!strstr(u, "\"error\"")); free(u); run(3); OK(!get("twin")->stamp); mod_root(p, sizeof p, "twin/main.lua"); mod_root(q, sizeof q, "deleted/twin/main.lua"); mod_root(p, sizeof p, "twin.zip"); OK(!mod_stamp(p)); mod_root(p, sizeof p, "twin/main.lua"); OK(!mod_stamp(p) && mod_stamp(q));
    free(give("twin.zip", z, n)); run(0.2); OK(get("twin")->L);                               /* deleted and added again: it works */
    /* asked in the middle of anything */
    Mod *m = get("twin"); int id = -1; for (int i = 0; i < 48; i++) if (g_mmenu[i].m == m) id = IDM_MOD + i; OK(id >= 0); int asked = 0;
    for (int i = 0; i < 60; i++) { run(rnd(5, 40) / 10.0); Pet *t = &g_pets[(int[]){ WHO_TREY, WHO_KAI, WHO_BREAD }[i % 3]]; if (!t->alive || t->dead || uq_free(t)) continue; int s = t->st, uq = t->uq; handle_cmd(t, id); run(7); asked++; if (getenv("V")) printf("asked in state %s uq %d\n", st_names[s], uq); }
    int fr = 0, bu = 0; for (int i = 0; i < g_mod_logn; i++) if (!strcmp(g_mod_log[i].mod, "twin")) { if (strstr(g_mod_log[i].t, "was free")) fr += g_mod_log[i].n; if (strstr(g_mod_log[i].t, "was busy")) bu += g_mod_log[i].n; }
    printf("managing: asked %d times in the middle of something, %d did it, %d were busy\n", asked, fr, bu); OK(asked > 10 && fr + bu > 10 && bu * 5 <= fr);
    free(cw_ui_call("moddel\nother")); free(cw_ui_call("moddel\ntwin")); run(0.2);
}
/* sounds that stop and repeat, the nearest pet, standing still; and every C.U.C.E device used once */
static void newer(void)
{
    static const char CODE[] = "cw.menu('newapi', function(p) local o = p:nearest() assert(o and o.id ~= p.id and p:others()[1].id == o.id and #p:others(0) == 0) "
        "local ok, long = cw.sound('s.wav') assert(long > 0.4 and long < 0.6, tostring(long)) local stop = cw.loop('s.wav') stop() cw.sound_stop() assert(p:freeze(1)) cw.save('fine', true) end) "
        "cw.menu('cucetry', function(p) cw.send('cuce', 'give yamato Trey; use yamato Trey; wait 1; use yamato Trey; give turret Trey; use turret Trey; wait 1; give grapple Trey; use grapple Trey; wait 1; give sparkcoil Trey; spark Trey; speakers Trey') end)";
    static unsigned char wav[44 + 4000] = "RIFF\xc4\x0f\0\0WAVEfmt \x10\0\0\0\1\0\1\0\x40\x1f\0\0\x40\x1f\0\0\1\0\x08\0" "data\xa0\x0f\0\0";
    static unsigned char z[1 << 16]; const char *name[2] = { "main.lua", "s.wav" }; const unsigned char *d[2] = { (const unsigned char *)CODE, wav }; size_t len[2] = { sizeof CODE - 1, sizeof wav };
    ready(WHO_TREY); if (get("cuce") && !get("cuce")->on) free(cw_ui_call("modtog\ncuce")); free(give("newer.zip", z, zip_of(z, 2, name, d, len))); Mod *m = get("newer"); OK(m && m->L && !m->err[0]); if (!m || !m->L) return;
    const char *want[2] = { "newapi", "cucetry" };
    for (int w = 0; w < 2; w++) { run(2); ready(WHO_TREY); int on, cmd = 0, i; for (i = 0; i < mod_menus(); i++) if (!wcsstr(mod_menu_line(i, &cmd, &on), L"newapi") == w && wcsstr(mod_menu_line(i, &cmd, &on), w ? L"cucetry" : L"newapi")) break; handle_cmd(&g_pets[WHO_TREY], cmd); run(w ? 15 : 3); (void)want; }
    { Mod *c = get("cuce"); m = get("newer"); OK(m && !m->err[0] && c && c->L && !c->err[0]); if (m && m->err[0]) printf("%s\n", m->err); if (c && c->err[0]) printf("%s\n", c->err); }      /* (others are broken on purpose) */
}
/* a sprite pack: on with the mod, off with it */
static void packs_of_sprites(void)
{
    static const char CODE[] = "assert(cw.skin('Kai', 'x.clockchar')) assert(not pcall(cw.skin, 'Nobody', 'x.clockchar'))";
    static unsigned char z[1 << 16]; const char *name[2] = { "main.lua", "x.clockchar" }; const unsigned char *d[2] = { (const unsigned char *)CODE, CW_SATURN }; size_t len[2] = { sizeof CODE - 1, sizeof CW_SATURN };
    ready(WHO_KAI); int set = CHARS[WHO_KAI].set; const uint32_t *was = set_words(set); free(give("skin.zip", z, zip_of(z, 2, name, d, len)));
    Mod *m = get("skin"); OK(m && m->L && !m->err[0]); if (m && m->err[0]) printf("%s\n", m->err);
    OK(g_skin[set] && set_words(set) != was); run(5); pet_knock(&g_pets[WHO_KAI], 300, -300, 0); run(5);
    free(cw_ui_call("modtog\nskin")); OK(!g_skin[set] && set_words(set) == was); run(2); free(cw_ui_call("moddel\nskin"));
}
/* volume, see-through drawing, shaking, and a character to unlock */
static void boss_mod(void)
{
    static const char CODE[] = "assert(not cw.has_character('Mr. Saturn')) cw.shake(12, 2)\n"
        "local n, new = cw.import_character('x.clockchar') assert(new and cw.has_character(n))\n"
        "local again = select(2, cw.import_character('x.clockchar')) assert(again == false) assert(cw.unlock_character('x.clockchar') == false)\n"
        "cw.sound('a.wav', 0.5) cw.loop('a.wav', 0.7) cw.volume('a.wav', 0.3)\n"
        "cw.thing{ x = 300, y = 300, life = 9, draw = function(g) g.fill(-9, -9, 18, 18, 'red') g.alpha(0.5) g.disc(0, 0, 8, 'blue') g.text(0, 0, 'hi') end }\n"
        "cw.spawn(n)";
    static unsigned char z[1 << 16], wav[44 + 16000]; memcpy(wav, "RIFF", 4); memcpy(wav + 8, "WAVEfmt ", 8); wav[4] = 0xa4; wav[5] = 0x3e; wav[16] = 16; wav[20] = 1; wav[22] = 1; wav[24] = 0x40; wav[25] = 0x1f; wav[28] = 0x80; wav[29] = 0x3e; wav[32] = 2; wav[34] = 16; memcpy(wav + 36, "data", 4); wav[40] = 0x80; wav[41] = 0x3e;
    const char *name[3] = { "main.lua", "x.clockchar", "a.wav" }; const unsigned char *d[3] = { (const unsigned char *)CODE, CW_SATURN, wav }; size_t len[3] = { sizeof CODE - 1, sizeof CW_SATURN, sizeof wav };
    ready(WHO_KAI); free(give("boss.zip", z, zip_of(z, 3, name, d, len)));
    Mod *m = get("boss"); if (!m || !m->L) printf("boss: m=%d n=%d\n", !!m, g_nmod); OK(m && m->L && !m->err[0]); if (m && m->err[0]) printf("%s\n", m->err);
    run(1); OK(g_shake_x || g_shake_y); run(3); OK(!g_shake_x && !g_shake_y); OK(!m->err[0]); if (m->err[0]) printf("%s\n", m->err);
    OK(!m->keys); free(cw_ui_call("modkeys\nboss")); OK(m->keys == 1); { wchar_t key[64]; mod_key(m, key); OK(ini_get(L"ModsKeys", key, 0) == 1);       /* the whole keyboard: off at first, kept, and gone with the mod */
    free(cw_ui_call("modtog\nboss")); run(1); free(cw_ui_call("moddel\nboss")); OK(!m->keys && !ini_get(L"ModsKeys", key, 0)); }
}
static unsigned tkeys(void) { return 1u | 1u << 4 | 1u << 8; }        /* left, W and space */
int main(int c, char **v)
{
    setvbuf(stdout, NULL, _IOLBF, 0); snprintf(g_dir, sizeof g_dir, "%s", c > 1 ? v[1] : "/tmp/cw-mods"); int seed = c > 2 ? atoi(v[2]) : 1, secs = c > 3 ? atoi(v[3]) : 20; char *u;
    srand(seed); work_r = SW; work_b = WORK_B; nwins = 0; core_init(); g_size = SIZE_MEDIUM; bl_init(&g_blood, SW, WORK_B, 1.0f); refresh_plats(); g_cx = 5; g_cy = 5; ai_load();
    spawn(WHO_TREY, NULL); spawn(WHO_KAI, NULL); spawn(WHO_BREAD, NULL); run(6);
    OK(g_mod_ready);
    { g_plat_keys = tkeys; lua_State *L = luaL_newstate(); luaL_requiref(L, "_G", luaopen_base, 1); lua_pushcfunction(L, mc_keys); lua_setglobal(L, "K");
      OK(!luaL_dostring(L, "local k=K(); assert(k.left and k.space and k.w and not k.right and not k.up and not k.a and k.LEFT and k.W and k.SPACE and not k.A); local n=0; for _ in pairs(k) do n=n+1 end assert(n==12)")); g_plat_keys = NULL; OK(!luaL_dostring(L, "for _,v in pairs(K()) do assert(v==false) end")); lua_close(L); }
    /* the built-in one is there from the start and switched off. Deleted, it stays away until it is asked for; an old one of ours is replaced, a changed one is not */
    { Mod *b = get("p80"); char q[400]; size_t k; OK(g_nmod == 3 && b && !b->on && !b->L && strstr(b->name, "P-80")); mod_root(q, sizeof q, "p80.zip"); OK(mod_stamp(q));
      free(cw_ui_call("moddel\np80")); mods_builtin(); mods_scan(); OK(!mod_stamp(q)); int x = -1, n = 0; for (int i = 0; i < MOD_EXAMPLES; i++) if (MOD_EXAMPLE[i].built) { x = i; n++; } OK(n == 3);
      ini_put(L"Mods", L"builtin_p80", mod_crc((const unsigned char *)"old", 3)); mod_write(q, "old", 3); mods_builtin(); char *f = mod_readn(q, MOD_ZIP, &k); OK(f && k == MOD_EXAMPLE[x].n && !memcmp(f, MOD_EXAMPLE[x].d, k) && mod_crc((unsigned char *)f, k) == MOD_EXAMPLE[x].built); free(f);
      ini_put(L"Mods", L"builtin_p80", 77); mod_write(q, "mine", 4); mods_builtin(); f = mod_readn(q, MOD_ZIP, &k); OK(f && k == 4); free(f); OK(ini_get(L"Mods", L"builtin_p80", 0) == MOD_EXAMPLE[x].built);
      remove(q); mods_scan(); }
    /* the settings window's side */
    for (int i = 0; i < MOD_EXAMPLES; i++) { char q[20]; snprintf(q, sizeof q, "modex %d", i); u = cw_ui_call(q); OK(js_get(js_root(u), "mods") != NULL); free(u); }
    OK(!get("p80")->on); OK(get("guns-for-everyone") && !get("guns-for-everyone")->on); int planes = -mod_menus(); free(cw_ui_call("modtog\np80")); free(cw_ui_call("modtog\nguns-for-everyone")); OK(get("cuce") && !get("cuce")->on); free(cw_ui_call("modtog\ncuce")); planes += mod_menus(); OK(planes > 0);
    if (getenv("ONLYFIGHT")) { gunfight(); printf("%d bad\n", bad); return bad != 0; }
    if (getenv("ONLYAPI")) { api5(c > 2 ? atoi(v[2]) : 1); printf("%d bad\n", bad); return bad != 0; }
    if (getenv("ONLYNEW")) { run(1); newer(); packs_of_sprites(); boss_mod(); printf("%d bad\n", bad); return bad != 0; }
    if (getenv("ONLYMAN")) { managing(); printf("%d bad\n", bad); return bad != 0; }
    run(1); for (int i = 0; i < g_nmod; i++) { if (g_mod[i].err[0]) printf("%s: %s\n", g_mod[i].id, g_mod[i].err); OK(g_mod[i].L && !g_mod[i].err[0]); }
    OK(g_nmod == MOD_EXAMPLES && mod_menus() == 6 + planes);
    { int had = mod_menus(); free(cw_ui_call("modtog\ncuce")); planes -= had - mod_menus(); }       /* (it was on to see that it loads; off again until newer()) */
    u = cw_ui_call("modset\njuggler\nballs\n6"); OK(strstr(u, "\"value\":6")); free(u);
    u = cw_ui_call("modfold\njuggler"); OK(strstr(u, "\"fold\":1") && get("juggler")->fold && get("juggler")->L && !get("party")->fold); free(u); u = cw_ui_call("modfold\njuggler"); OK(!strstr(u, "\"fold\":1")); free(u); free(cw_ui_call("modfold\nnobody"));      /* its settings, collapsed */
    u = cw_ui_call("modtog\nparty"); OK(!get("party")->L && mod_menus() == 5 + planes); free(u); free(cw_ui_call("modtog\nparty")); OK(get("party")->L && mod_menus() == 6 + planes);
    OK(mod_talk(WHO_TREY, "hello, my name is Bob")); OK(!mod_talk(WHO_TREY, "what do you think about bread"));
    free(cw_ui_call("modreload")); u = NULL; OK(mod_talk(WHO_TREY, "who am i")); 
    { int on, cmd; for (int i = 0; i < mod_menus(); i++) { mod_menu_line(i, &cmd, &on); handle_cmd(&g_pets[WHO_KAI], cmd); run(2); } } run(8);
    for (int i = 0; i < g_nmod; i++) { if (g_mod[i].err[0]) printf("%s: %s\n", g_mod[i].id, g_mod[i].err); OK(!g_mod[i].err[0]); }
    free(cw_ui_call("moddel\nguns")); free(cw_ui_call("moddel\nguns-for-everyone")); handle_cmd(NULL, IDM_REVIVE_ALL); run(6);
    free(cw_ui_call("modtog\np80")); OK(!get("p80")->L); /* (nobody in a plane for this) */
    for (int i = 0; i < 6 && g_pets[WHO_BREAD].uq != UQ_MOD; i++) { ready(WHO_BREAD); mod_tool(WHO_BREAD, "juggle", ""); run(0.2); } OK(g_pets[WHO_BREAD].uq == UQ_MOD); free(cw_ui_call("moddel\njuggler")); OK(g_pets[WHO_BREAD].uq != UQ_MOD); run(1); free(cw_ui_call("modtog\np80")); OK(get("p80")->L);
    /* what the README promises (Trey has nothing else to do: a pet in the middle of something is left alone, without an error) */
    ready(WHO_TREY); put("t1", "local function must(n,v) if not v then error('check '..n) end end local p=cw.pet('trey') must(1,p==cw.pet('Trey') and p.name=='Trey' and p.out) must(2,cw.pet('nobody at all')==nil)"
              "must(3,io==nil and os==nil and debug==nil and package==nil and dofile==nil and string.dump==nil)"
              "local s=cw.screen() must(4,s.width>100 and #cw.pets()==3 and #cw.everyone()>30) must(5,cw.clock().year>2024)"
              "cw.store.a={1,2,{b='x\\ny\"'}} cw.save() p.mine=5 must(6,p.mine==5) must(7,not pcall(function() p.y=3 end)) must(8,not pcall(function() p.x=3 end))"
              "must(9,not pcall(cw.on,'nonsense',print)) local n=0 cw.every(0.1,function() n=n+1 end) cw.after(1,function() must(10,n>5 and n<15) cw.store.timer=true end)"
              "cw.run(function() cw.wait(0.5) cw.store.film=true end) p:wear('crown') must(11,p:wearing('Crown')) p:take_off('Crown') must(12,not p:wearing('Crown'))"
              "must(13,not pcall(p.wear,p,'nothing')) cw.log('hi',1,nil) cw.on('spawn',function(q) cw.store.spawned=q.name end) cw.on('leave',function(q) cw.store.left=q.name end)"
              "cw.on('click',function(q) cw.store.click=q.name end) p:walk_to(s.left+300) cw.after(9,function() cw.store.x=p.x end)");
    run(2); poke(&g_pets[WHO_KAI]); spawn(WHO_MINA, NULL); run(3); begin_bye(&g_pets[WHO_MINA]); run(6);
    { Mod *m = get("t1"); if (m->err[0]) printf("t1: %s\n", m->err); OK(!m->err[0]);
      put("t1", "local function must(n,v) if not v then error('check '..n) end end local s=cw.store must(14,s.a[3].b=='x\\ny\"' and s.timer and s.film and s.spawned=='Mina' and s.left=='Mina' and s.click=='Kai') must(15,cw.api==7 and type(cw.keys())=='table')"); if (get("t1")->err[0]) printf("t1: %s\n", get("t1")->err); OK(!get("t1")->err[0]); }
    put("t1", "local i=0 cw.on('say',function(p,t) i=i+1 if t=='abc' then return 'changed' end if t=='quiet' then return false end end) cw.after(0.1,function() assert(i>=2) end)");
    { wchar_t b[300]; OK(!wcscmp(mod_say(&g_pets[0], L"abc", b, 300), L"changed")); OK(!mod_say(&g_pets[0], L"quiet", b, 300)); OK(!wcscmp(mod_say(&g_pets[0], L"other", b, 300), L"other")); } run(0.5); OK(!get("t1")->err[0]); put("t1", NULL);
    arms(); api5(seed); packs(seed); crowd(); newer(); packs_of_sprites(); boss_mod(); fails();
    /* mods that misbehave */
    hostile("while true do end", "took too long");
    hostile("while true do pcall(function() while true do end end) end", "took too long");
    hostile("while true do coroutine.resume(coroutine.create(function() while true do end end)) end", "took too long");
    hostile("local function f() xpcall(function() while true do end end, function() while true do end end) end while true do f() end", "took too long");
    hostile("cw.run(function() while true do end end)", "took too long");
    hostile("table.move({},1,math.maxinteger-2,2)", "took too long");
    hostile("table.insert(setmetatable({},{__len=function() return 1<<60 end}),1,1)", "took too long");
    hostile("table.sort(setmetatable({},{__len=function() return (1<<31)-2 end,__index=function() return 1 end}))", "");
    hostile("string.rep('',1<<60)", "took too long");
    hostile("string.find(('a'):rep(5000),('.-'):rep(20)..'b')", "took too long");
    hostile("string.find(('a'):rep(8000000),('a'):rep(4000000)..'b',1,true) while true do end", "took too long");
    hostile("local t={} while true do t[#t+1]=('x'):rep(100000)..#t end", "not enough memory");
    hostile("local s='x' while true do s=s..s end", "not enough memory");
    hostile("setmetatable({},{__gc=function() end})", "__gc");
    hostile("load('\\27Lua')()", ""); hostile("assert(load('\\27Lua'))", "binary");
    hostile("local function f() return f() + 1 end f()", "");
    /* every piece of code in the README */
    char *rd = calloc(1, sizeof MOD_README + 1); memcpy(rd, MOD_README, sizeof MOD_README); int blocks = 0;
    for (char *q = rd; (q = strstr(q, "```lua\n")) != NULL; blocks++) {
        char *e = strstr(q += 7, "```"); static char code[9000];
        snprintf(code, sizeof code, "local p = cw.pet('Trey') %.*s", (int)(e - q), q); put("readme", code); for (int i = 0; i < 80; i++) frame();
        if (!get("readme") || get("readme")->err[0]) { printf("FAIL: README block %d: %s\n", blocks, get("readme") ? get("readme")->err : "not there"); bad++; }
        put("readme", NULL); frame();
    }
    free(rd); OK(blocks >= 7);
    { /* things in the air, health, the other half at the edge */
        int boom = g_mod_played; ready(WHO_TREY); ready(WHO_KAI); int ghosts = 0, twins = 0;
        put("air", "local t,k=cw.pet('trey'),cw.pet('kai') cw.store.hit=0 cw.on('hurt',function() cw.store.hit=cw.store.hit+1 end) cw.on('knocked_out',function() cw.store.out=true end)"
            "local s=cw.screen() for i=1,60 do cw.thing{x=s.left+100+i*9,y=s.top+50,gravity=1,bounce=0.7,spin=90,life=2,draw=function(g) g.disc(0,0,8,'red') g.bar(0,0,30,i/60) end} end "
            "cw.after(2.2,function() cw.thing{x=k.x-300,y=k.y-55*k.size,vx=9000,vy=0,life=1,draw=function(g) g.dot(0,0,5,'gold') end,hit=function(it,p) p:hurt(30) end} cw.burst(k.x,k.y,{gravity=1}) end)"
            "cw.after(3,function() cw.explode(k.x+30,k.y,{damage=200}) cw.sound('laser') end)");
        for (int f = 0; f < 5 / FRAME_DT; f++) { frame(); int n = 0; for (int i = 0; i < MOD_THINGS; i++) n += g_thing[i].m != NULL; if (n > ghosts) ghosts = n; }
        Mod *m = get("air"); OK(m && !m->err[0]); if (m && m->err[0]) printf("%s\n", m->err); OK(ghosts > 40 && ghosts <= MOD_THINGS);
        put("air2", "local s=cw.store cw.log('x')"); frame(); if (m && mod_begin(m, "save")) mod_run(m, 0, 0, MOD_FUEL); char p[640]; size_t n; char *x = mod_data(m, p, sizeof p) ? mod_read(p, &n) : NULL; OK(x && strstr(x, "[\"hit\"]=") && !strstr(x, "[\"hit\"]=0") && strstr(x, "\"out\"")); free(x);
        put("air", NULL); put("air2", NULL); frame(); for (int i = 0; i < MOD_THINGS; i++) OK(!g_thing[i].m); (void)boom;
        ready(WHO_TREY); put("wrap", "local t=cw.pet('trey') local x=t.x cw.on('tick',function() if not t.busy then t:act{seconds=20,wrap=true,steady=true,step=function(p) local s=cw.screen() x=x+30 if x>s.right then x=x-s.width end p.x=x p.lift=300 p.angle=x end} end end)");
        for (int f = 0; f < 8 / FRAME_DT; f++) { frame(); for (int i = 0; i < 4; i++) twins += g_twin[i].who == WHO_TREY + 1; } OK(twins > 10); OK(get("wrap") && !get("wrap")->err[0]);
        put("wrap", NULL); frame(); frame(); for (int i = 0; i < 4; i++) OK(!g_twin[i].who); }
    { put("readme", "local p=cw.pet('trey') cw.log('HIGH', p.height/p.size)"); for (int i = 0; i < 80; i++) frame(); put("readme", NULL); }
    hostile("this is not lua", "syntax error");
    hostile("cw.on('tick', function() error('oops') end)", "oops");
    hostile("cw.on('say', function(p) p:say('again') end) cw.pets()[1]:say('one')", NULL);
    hostile("string.gsub=nil string.format=nil table.concat=nil ipairs=nil pairs=nil type=nil cw.log=nil", NULL);
    hostile("cw.mod{name='\"}]<script>\\1\\255'} cw.option{id='\"',default='\\\\'} cw.option{id='n',default=0/0,min=-1/0,max=1/0}", NULL);
    hostile("local t={} t.t=t cw.store.t=t cw.save()", "too deep");
    hostile("cw.pet('trey'):act{seconds=1e9,draw=function(g) for i=1,1e9 do g.disc(0,0,200,'red') end end}", "took too long");
    hostile("cw.pet('trey'):act{draw=function(g) g.disc(0/0,1/0,-1/0,'red') g.text(0,0,('x'):rep(9999),1e9) g.sprite(cw.sprite('a',{a=1}),1e300,0,1e300) end}", NULL);
    hostile("for i=1,1e4 do cw.every(0.03,function() end) end", NULL); hostile("for i=1,100 do cw.menu('x',print) end", "too many menu lines");
    hostile("cw.gravity(-5) cw.speed(0) cw.bounce(1e9)", NULL); OK(g_tscale > 0 && g_gscale >= 0);
    u = NULL;
    /* everything on everybody, at random */
    put("t2", "local all={} for k in ('wave follow jump sit hang edge climb_up climb_down boost ceiling underside shake pull stretch group trick unique dance ragdoll shoot revive patch undress sleep wake stand bye chatter evil poke stop'):gmatch('%S+') do all[#all+1]=k end "
              "local two={'talk','hug','tag','greet','laser','walk_to'} local pose={'stand','walk','run','conga','sit','sleep','wave','fall','leap','clap','cheer','point','dab','bop','think','sip'} local r=math.random "
              "local function any(p) local k=r(12) local s=cw.screen() if k<=4 then p[all[r(#all)]](p) elseif k==5 then p:throw(r(-3000,3000),r(-3000,3000)) elseif k==6 then p:teleport(r(-500,3000),r(-500,3000)) elseif k==7 then p:leap(r(0,2000),r(0,1500)) "
              "elseif k==8 then local o=cw.random_pet() if o and o~=p then p[two[r(#two)]](p,o) end elseif k==9 then p:walk_to(r(-100,2500),r(2)==1) elseif k==10 then local o=cw.random_pet() if o then p:chat(o,{'a','b','c'}) end "
              "else local q=pose[r(#pose)] p:act{seconds=r(4),say='x',step=function(p,t) p.lift=r(80) p.angle=r(360) p.x=p.x+r(-9,9) p.hidden=r(9)==1 p.facing=r(2)*2-3 if r(60)==1 then any(cw.random_pet() or p) end return q,t*5 end,"
              "draw=function(g,t) g.line(g.hand_x,g.hand_y,r(-300,300),r(-50,400),'red',r(9)) g.sprite(cw.sprite('ab\\nba',{a='red',b='#00ff00'}),r(-90,90),r(200),3) g.text(0,150,'HI 42') g.box(r(90),r(90),r(90),r(90),1) end,done=function(p) if r(3)==1 then any(p) end end} end end "
              "cw.on('tick',function() local p=cw.random_pet() if p and r(4)==1 then any(p) end if #cw.pets()<5 or r(200)==1 then local l=cw.everyone() cw.spawn(l[r(#l)].name) end if r(300)==1 then cw.gravity(r(0,3)) end end) "
              "for _,e in ipairs{'state','land','die','grab','leave','window','thrown'} do cw.on(e,function(p) if r(20)==1 then any(p) end end) end cw.on('say',function(p,t) if r(30)==1 then any(p) end if r(5)==1 then return t:upper() end end)");
    if (get("t2")->err[0]) { printf("t2: %s\n", get("t2")->err); bad++; }
    time_t end = time(NULL) + secs; int n = 0;
    while (time(NULL) < end) { for (int i = 0; i < 200; i++) frame(); n += 200; int k = rnd(0, 400);
        if (k < 5) { char o[2000]; snprintf(o, sizeof o, "-- %d", n); free(cw_ui_call("modtog\nt2")); free(cw_ui_call("modtog\nt2")); }
        else if (k < 20) uq_begin(&g_pets[WHO_TREY], UQ_YOYO), g_pets[WHO_TREY].alive ? 0 : (g_pets[WHO_TREY].uq = 0);
        else if (k < 40) { for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && rnd(0, 1)) { despawn(&g_pets[i]); } }
        if (get("t2")->err[0]) { printf("t2: %s\n", get("t2")->err); bad++; break; } }
    for (int i = 0; i < g_nmod; i++) mod_close(&g_mod[i]);
    printf("%d frames, %d bad\n", n, bad); return bad != 0;
}
