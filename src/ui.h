/* The settings and character creator window (ui/studio.html) talks to the engine through this one function,
 * whatever the front end is. A request is one line ("state", "faces", "cmd ID WHO", "bringall", "launch",
 * "save SLOT", "delete SLOT", "get SLOT", "html"), for save followed by the file in base64 on the next line.
 * The answer is JSON (for "html" the page itself); the caller frees it. Include after core.h; call it from
 * the thread that runs the pets. */
#pragma once
#include <stdarg.h>
#include "ui_html.h"
#ifdef CW_AI
#include "tutorial_data.h"
#endif

typedef struct { char *s; size_t n, cap; } UiStr;
static void ui_raw(UiStr *u, const char *s, size_t len)
{
    if (u->n + len + 1 > u->cap) { u->cap = (u->n + len + 1) * 2; u->s = (char *)realloc(u->s, u->cap); }
    memcpy(u->s + u->n, s, len); u->n += len; u->s[u->n] = 0;
}
static void ui_add(UiStr *u, const char *fmt, ...)
{
    char b[512], *t = b; va_list a; va_start(a, fmt); int n = vsnprintf(b, sizeof b, fmt, a); va_end(a);
    if (n >= (int)sizeof b) { t = (char *)malloc((size_t)n + 1); va_start(a, fmt); vsnprintf(t, (size_t)n + 1, fmt, a); va_end(a); }      /* all of it, however long */
    ui_raw(u, t, strlen(t));
    if (t != b) free(t);
}
static void ui_wstr(UiStr *u, const wchar_t *w)      /* as a JSON string */
{
    ui_raw(u, "\"", 1);
    for (; w && *w; w++) {
        unsigned c = (unsigned)*w;
        if (c >= 0xD800 && c < 0xDC00 && w[1]) { c = 0x10000 + ((c - 0xD800) << 10) + ((unsigned)w[1] - 0xDC00); w++; }
        if (c == '"' || c == '\\') ui_add(u, "\\%c", (int)c);
        else if (c < 32) ui_add(u, "\\u%04x", c);
        else {
            char o[4]; int n = 0;
            if (c < 0x80) o[n++] = (char)c;
            else if (c < 0x800) { o[n++] = (char)(0xC0 | (c >> 6)); o[n++] = (char)(0x80 | (c & 63)); }
            else if (c < 0x10000) { o[n++] = (char)(0xE0 | (c >> 12)); o[n++] = (char)(0x80 | ((c >> 6) & 63)); o[n++] = (char)(0x80 | (c & 63)); }
            else { o[n++] = (char)(0xF0 | (c >> 18)); o[n++] = (char)(0x80 | ((c >> 12) & 63)); o[n++] = (char)(0x80 | ((c >> 6) & 63)); o[n++] = (char)(0x80 | (c & 63)); }
            ui_raw(u, o, (size_t)n);
        }
    }
    ui_raw(u, "\"", 1);
}
static const char UI_B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
static unsigned char *ui_unb64(const char *s, size_t *len)
{
    unsigned char *out = (unsigned char *)malloc(strlen(s) * 3 / 4 + 4);
    size_t n = 0; unsigned acc = 0; int bits = 0;
    for (; *s; s++) {
        const char *p = strchr(UI_B64, *s);
        if (!p) continue;
        acc = (acc << 6) | (unsigned)(p - UI_B64); bits += 6;
        if (bits >= 8) { bits -= 8; out[n++] = (unsigned char)(acc >> bits); }
    }
    *len = n;
    return out;
}

static const struct { int id; const char *name; } UI_ACTIONS[] = {
    { UQ_NONE, "None" }, { UQ_REWIND, "Rewind time" }, { UQ_FAST, "Yam time (fast forward)" }, { UQ_SWEEP, "Sweep up" }, { UQ_YOYO, "Yo-yo" },
    { UQ_CAN, "Energy drink" }, { UQ_MIRROR, "Check the mirror" }, { UQ_BOX, "Box time" }, { UQ_TEA, "Tea time" },
    { UQ_DIRT, "Disappear and come back" }, { UQ_LAPTOP, "Push code on a laptop" }, { UQ_SHOTGUN, "Free lunch (shotgun)" },
    { UQ_SANDWICH, "Make a sandwich" }, { UQ_REBOOT, "Reboot the laptop" }, { UQ_VISOR, "Visor test" }, { UQ_CAT, "Cat tree" },
    { UQ_CASTLE, "Build a castle (needs a friend)" }, { UQ_TRAIN, "Ride the train" }, { UQ_RAM, "RAM upgrade" },
    { UQ_FISH, "Go fishing" }, { UQ_MINES, "Play minesweeper" }, { UQ_PJSK, "Rhythm game (may throw the tablet)" }, { UQ_MILK, "Drink a whole milk carton" }, { UQ_IPOD, "Dance to an iPod" },
    { UQ_BOOK, "Read a book (may throw it)" }, { UQ_BOOM, "Explode" }, { UQ_GOLD, "Admire some gold" }, { UQ_SAW, "Saw a plank" }, { UQ_COCO, "Juggle coconuts" }, { UQ_CHEESE, "Eat some cheese" }, { UQ_ICE, "Freeze into an ice block" }, { UQ_VOLLEY, "Fire every cannon" }, { UQ_BOGO, "Bogo sort" }, { UQ_TV, "Watch TV" }, { UQ_BOP, "Bop dance" }, { UQ_SOULS, "Eat souls" }, { UQ_ROBUX, "Look for robux" }, { UQ_PRESS, "Press the button" }, { UQ_SWIRL, "Throw a rainbow swirl" }, { UQ_MANGOS, "Juggle mangos" }, { UQ_MONSTER, "Pick somebody up and throw them" }, { UQ_JUMPS, "Jump a lot" }, { UQ_LISTEN, "Review a song" },
    { UQ_BONES, "Throw bones at a friend" }, { UQ_GASTER, "Gaster blasters in green hats" }, { UQ_ORACLE, "Know the answer" }, { UQ_DOODLE, "Draw a friend" }, { UQ_SHRED, "Play a loud guitar" }, { UQ_STORM, "Make a thunderstorm" }, { UQ_SITE, "Build a website" }, { UQ_TOAST, "Jump into a toaster" }, { UQ_GADGET, "Run the duck machine" }, { UQ_CANDLES, "Light candles, call a ghost" }, { UQ_SAUCE, "Drink hot sauce" }, { UQ_TANTRUM, "Throw a tantrum, eat a donut" }, { UQ_RAVE, "Start a rave" }, { UQ_SONG, "Write a banger" }, { UQ_KAO, "Hug a bunny, make every face" }, { UQ_SUNDAE, "Make a sundae, call up bones" }, { UQ_SQUIRT, "Squirt ketchup" }, { UQ_SHRIMP, "Eat a bucket of shrimps" }, { UQ_PETALS, "Cookie, scythe and rose petals" }, { UQ_DOUGH, "Bake a baguette and swing it" }, { UQ_BURN, "Burn a computer mouse" }, { UQ_SPLASH, "Splash a glass of water" }, { UQ_OBBY, "Play a hard obby" }, { UQ_SLASH, "Cut the air until sparks cry" }, { UQ_SCAN, "Scan a friend" } };

static void ui_b64(UiStr *u, const unsigned char *d, size_t n)
{
    for (size_t i = 0; i < n; i += 3) {
        unsigned v = d[i] << 16 | (i + 1 < n ? d[i + 1] << 8 : 0) | (i + 2 < n ? d[i + 2] : 0);
        char o[4] = { UI_B64[v >> 18], UI_B64[v >> 12 & 63], i + 1 < n ? UI_B64[v >> 6 & 63] : '=', i + 2 < n ? UI_B64[v & 63] : '=' };
        ui_raw(u, o, 4);
    }
}
static const char *g_ui_goto = "";      /* the page it should show then ("" = whichever it is on) */
static int g_ui_front;      /* goes up each time the open settings window should come to the front */
#include "ai.h"
#ifdef CW_MODS
#include "mods.h"
#endif
/* a small picture of everyone: their first standing frame, cut to what is drawn, 64x80 straight RGBA */
#define UI_FW 64
#define UI_FH 80
static void ui_faces(UiStr *u)
{
    uint32_t *src = (uint32_t *)malloc((size_t)SRC_W * SRC_H * 4);
    unsigned char out[UI_FW * UI_FH * 4];
    int first = 1;
    ui_add(u, "{\"w\":%d,\"h\":%d,\"faces\":{", UI_FW, UI_FH);
    for (int who = 0; who < WHO_COUNT; who++) {
        if (!who_exists(who)) continue;
        int set = CHARS[who].set, had = set >= SET_COUNT || g_words[set] != NULL;
        const uint32_t *words = set_words(set);
        if (!words) continue;
        rle_decode(words + fs_of(set)->off[0][0], src, SRC_W * SRC_H);
        if (set == SET_CICI && !g_skin[set]) {          /* her ears are not in the picture */
            static const Ear still[2] = { { .len = 1 }, { .len = 1 } }; const short (*j)[2] = fs_of(set)->joint[0][F_STAND]; double k = 0.1 * CW_SS;
            fox_draw(still, 10 * k, src, SRC_W, SRC_H, SRC_W, j[J_H][0] * k - CW_PADX * CW_SS, j[J_H][1] * k - CW_PADT * CW_SS, atan2(j[J_H][0] - j[J_N][0], j[J_N][1] - j[J_H][1]), 0);
        }
        if (!had) { free(g_words[set]); g_words[set] = NULL; }        /* do not keep everyone's art in memory */
        int x0 = SRC_W, y0 = SRC_H, x1 = 0, y1 = 0;
        for (int y = 0; y < SRC_H; y++) for (int x = 0; x < SRC_W; x++) if (src[y * SRC_W + x] >> 24 > 40) {
            if (x < x0) x0 = x; if (x >= x1) x1 = x + 1; if (y < y0) y0 = y; if (y >= y1) y1 = y + 1;
        }
        if (x1 <= x0) continue;
        double step = (double)(x1 - x0) / UI_FW, sy = (double)(y1 - y0) / UI_FH;
        if (sy > step) step = sy;
        double ox = (x0 + x1) / 2.0 - step * UI_FW / 2, oy = y1 - step * UI_FH;
        for (int y = 0; y < UI_FH; y++) for (int x = 0; x < UI_FW; x++) {
            unsigned a = 0, r = 0, g = 0, b = 0, n = 0;
            for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) {
                int px = (int)(ox + (x + (i + 0.5) / 4) * step), py = (int)(oy + (y + (j + 0.5) / 4) * step);
                uint32_t c = px >= 0 && py >= 0 && px < SRC_W && py < SRC_H ? src[py * SRC_W + px] : 0;
                a += c >> 24; r += c >> 16 & 255; g += c >> 8 & 255; b += c & 255; n++;
            }
            unsigned char *o = out + (y * UI_FW + x) * 4;                /* the frames are premultiplied */
            o[0] = a ? (unsigned char)(r * 255 / a > 255 ? 255 : r * 255 / a) : 0;
            o[1] = a ? (unsigned char)(g * 255 / a > 255 ? 255 : g * 255 / a) : 0;
            o[2] = a ? (unsigned char)(b * 255 / a > 255 ? 255 : b * 255 / a) : 0;
            o[3] = (unsigned char)(a / n);
        }
        ui_add(u, "%s\"%d\":\"", first ? "" : ",", who);
        ui_b64(u, out, sizeof out);
        ui_add(u, "\"");
        first = 0;
    }
    ui_add(u, "}}");
    free(src);
}

#ifdef __APPLE__
static void mac_perms(UiStr *u);            /* ai_mac.h: "mac":{...}, what macOS allows us */
static void mac_perm(const char *what);
#endif
static void ui_state(UiStr *u)
{
    ui_add(u, "{\"front\":%d,\"goto\":\"%s\",", g_ui_front, g_ui_goto);
    g_ui_goto = "";
    ai_state(u);
    up_state(u);
#ifdef __APPLE__
    mac_perms(u);
#endif
    ui_add(u, "\"size\":%d,\"gun\":%d,\"gunSound\":%d,\"voice\":%d,\"cheese\":%d,\"zap\":%d,\"kill\":%d,\"thru\":%d,\"thruThrow\":%d,\"weapon\":%d,\"winmove\":%d,\"discord\":%d,\"launch\":%d,",
           g_size == SIZE_TINY ? 0 : g_size == SIZE_MEDIUM ? 1 : 2, g_gun, g_gun_sound, g_voice, g_cheese, g_zap, g_kill,
#if defined(__ANDROID__) || defined(__EMSCRIPTEN__) || defined(__HAIKU__)
           -1,                                          /* there is one screen */
#else
           g_thru,
#endif
           g_thru_throw, g_weapon, g_winmove,
#ifdef CW_DISCORD
           g_discord_on,
#else
           -1,
#endif
           ini_get(L"General", L"studio_open", 1));
#ifdef CW_TILT
    ui_add(u, "\"tilt\":%d,", g_tilt_on);
#endif
#ifdef CW_CURSOR_GRAB
    ui_add(u, "\"cgrab\":%d,", g_cgrab);
#endif
#ifdef CW_ROPE
    ui_add(u, "\"ropeLen\":%d,\"ropeLens\":[", g_rope_k);
    for (int i = 0; i < ROPE_LENS; i++) { if (i) ui_raw(u, ",", 1); ui_wstr(u, ROPE_LEN_NAME[i]); }
    ui_add(u, "],");
#endif
#ifdef CW_MODS
    mods_state(u);
#endif
    ui_add(u, "\"weapons\":[");
    for (int i = 0; i < GUN_COUNT; i++) { if (i) ui_raw(u, ",", 1); ui_wstr(u, WEAPONS[i].name); }
    ui_add(u, "],\"physics\":[");
    for (int g = 0; g < 5; g++) {
        ui_add(u, "%s{\"name\":", g ? "," : ""); ui_wstr(u, SET_NAME[g]); ui_add(u, ",\"sel\":%d,\"opts\":[", g_set_sel[g]);
        for (int o = 0; o < 5 && SET_OPT[g][o]; o++) { if (o) ui_raw(u, ",", 1); ui_wstr(u, SET_OPT[g][o]); }
        ui_add(u, "]}");
    }
    ui_add(u, "],\"actions\":[");
    for (int i = 0; i < (int)(sizeof UI_ACTIONS / sizeof UI_ACTIONS[0]); i++) ui_add(u, "%s{\"id\":%d,\"name\":\"%s\"}", i ? "," : "", UI_ACTIONS[i].id, UI_ACTIONS[i].name);
    ui_add(u, "],\"cats\":[");
    for (int i = 0; i < CW_CATS; i++) ui_add(u, "%s\"%s\"", i ? "," : "", CW_CAT_KEY[i]);
    ui_add(u, "],\"ids\":{\"tiny\":%d,\"medium\":%d,\"big\":%d,\"bring\":%d,\"bye\":%d,\"byeAll\":%d,\"def\":%d,\"say\":%d,\"wave\":%d,\"sit\":%d,\"follow\":%d,\"trick\":%d,",
           IDM_TINY, IDM_MEDIUM, IDM_BIG, IDM_BRING, IDM_BYE_ONE, IDM_BYE_ALL, IDM_MAKE_DEFAULT, IDM_SAY, IDM_WAVE, IDM_SIT, IDM_FOLLOW, IDM_TRICK);
    ui_add(u, "\"gun\":%d,\"talkAll\":%d,\"gunSound\":%d,\"voice\":%d,\"cheese\":%d,\"zap\":%d,\"kill\":%d,\"thru\":%d,\"thruThrow\":%d,\"weapon\":%d,\"clean\":%d,\"revive\":%d,\"winmove\":%d,\"set\":%d,\"discord\":%d,\"quit\":%d",
           IDM_GUN, IDM_TALKALL, IDM_GUNSND, IDM_VOICE, IDM_CHEESE, IDM_ZAP, IDM_KILL, IDM_THRU, IDM_THRUTHROW, IDM_WEAPON, IDM_CLEAN, IDM_REVIVE_ALL, IDM_WINMOVE, IDM_SET, IDM_DISCORD, IDM_QUIT);
#ifdef CW_CURSOR_GRAB
    ui_add(u, ",\"cgrab\":%d", IDM_CGRAB);
#endif
#ifdef CW_ROPE
    ui_add(u, ",\"rope\":%d,\"ropeLen\":%d,\"ropeClear\":%d", IDM_ROPE, IDM_ROPE_LEN, IDM_ROPE_CLEAR);
#endif
    ui_add(u, "},\"friends\":[");
    int first = 1;
    for (int k = 0; k < WHO_COUNT; k++) {
        int i = who_nth(k); if (!who_exists(i)) continue;
        ui_add(u, "%s{\"who\":%d,\"out\":%d,\"def\":%d,\"slot\":%d,\"rope\":%d,\"action\":%d,\"name\":", first ? "" : ",", i,
               g_pets[i].alive && g_pets[i].st != ST_BYE, is_starter(i), i >= WHO_CUSTOM0 ? i - WHO_CUSTOM0 : -1,
#ifdef CW_ROPE
               g_pets[i].alive && g_pets[i].rope != 0
#else
               0
#endif
               , i >= WHO_CUSTOM0 ? g_cust[i - WHO_CUSTOM0].action : 0);
        ui_wstr(u, CHARS[i].name); ui_add(u, "}");
        first = 0;
    }
    ui_add(u, "],\"slots\":[");
    for (int i = 0; i < CW_CUSTOM; i++) ui_add(u, "%s%d", i ? "," : "", g_cust[i].used);
    ui_add(u, "]}");
}

static char *cw_ui_call(const char *req)
{
    UiStr u = { NULL, 0, 0 };
    const char *body = strchr(req, '\n');
    body = body ? body + 1 : "";
    int a = 0, b = -1;
    if (!strncmp(req, "html", 4)) { ui_raw(&u, (const char *)UI_HTML, sizeof UI_HTML); return u.s; }
    if (!strncmp(req, "faces", 5)) { ui_faces(&u); return u.s; }
#ifdef CW_AI
    if (sscanf(req, "tut %d", &a) == 1 && a >= 1 && a <= CW_TUT_N) {      /* a page of the "free API" tutorial */
        ui_add(&u, "{\"n\":%d,\"title\":\"%s\",\"text\":\"%s\",\"data\":\"", CW_TUT_N, CW_TUT[a - 1].title, CW_TUT[a - 1].text);
        ui_b64(&u, CW_TUT[a - 1].d, CW_TUT[a - 1].n);
        ui_add(&u, "\"}");
        return u.s;
    }
#endif
    if (!strncmp(req, "ai", 2) || !strncmp(req, "up", 2)) {
        const char *err = req[0] == 'a' ? ai_request(req, body) : up_request(req);
        if (err) { ui_add(&u, "{\"error\":\"%s\"}", err); return u.s; }
    }
#ifdef CW_MODS
    else if (!strncmp(req, "mod", 3)) { const char *err = mods_request(req, body); if (err) { ui_add(&u, "{\"error\":\"%s\"}", err); return u.s; } }
#endif
    else if (sscanf(req, "cmd %d %d", &a, &b) >= 1) {
        Pet *p = b >= 0 && b < WHO_COUNT && g_pets[b].alive ? &g_pets[b] : NULL;
        if (a >= IDM_BRING && a < IDM_BRING + WHO_COUNT) handle_cmd(NULL, a);
        else if (b < 0 || p) handle_cmd(p, a);
    } else if (!strncmp(req, "bringall", 8)) { g_bring = 1; g_bring_left = 0; }
    else if (!strncmp(req, "bringhalf", 9)) bring_half();
#ifdef __APPLE__
    else if (!strncmp(req, "perm ", 5)) mac_perm(req + 5);
#endif
#ifdef CW_TILT
    else if (!strncmp(req, "tilt", 4)) { tilt_set(!g_tilt_on); ini_put(L"General", L"tilt", g_tilt_on); }
#endif
    else if (!strncmp(req, "launch", 6)) ini_put(L"General", L"studio_open", !ini_get(L"General", L"studio_open", 1));
    else if (sscanf(req, "save %d", &a) == 1 && a >= 0 && a < CW_CUSTOM) {
        size_t n; unsigned char *d = ui_unb64(body, &n);
        const char *err = cw_custom_set(a, d, n);
        free(d);
        if (err) { ui_add(&u, "{\"error\":\"%s\"}", err); return u.s; }
    } else if (sscanf(req, "delete %d", &a) == 1 && a >= 0 && a < CW_CUSTOM) cw_custom_set(a, NULL, 0);
    else if (sscanf(req, "get %d", &a) == 1 && a >= 0 && a < CW_CUSTOM && g_cust[a].used) {
        ui_add(&u, "{\"data\":\"");
        {      /* with what was written under "Edit personality", so it travels with the file */
            const char *own = persona_own(WHO_CUSTOM0 + a); size_t pn = 0; unsigned char *pd = own ? cw_with_persona(g_cust[a].raw, g_cust[a].raw_len, own, &pn) : NULL;
            ui_b64(&u, pd ? pd : g_cust[a].raw, pd ? pn : g_cust[a].raw_len); free(pd);
        }
        ui_add(&u, "\"}");
        return u.s;
    }
    ui_state(&u);
    return u.s;
}
