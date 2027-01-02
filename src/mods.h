/* Mods: small Lua programs from the mods folder (next to the settings), see mods/README.md. Shared by every front end that
 * defines CW_MODS. Included by ui.h, after ai.h.
 *
 * A mod can do a lot with the pets and nothing at all with the computer: it gets no files, no network, no clicking or typing and no
 * window titles (and no keys but the nine for games, unless the user lets it: mc_keys). Each has its own Lua state with a limit on memory and on how long it may think at a time, so a broken one is
 * stopped and shown as broken instead of taking everybody down. src/mods.lua is the friendly side (the `cw` table), this is what
 * it is built on. Changed files are read again by themselves. */
#pragma once
#include "lua/lua.h"
#include "lua/lauxlib.h"
#include "lua/lualib.h"
#include "mods_files.h"                 /* mods.lua, the README and the examples: tools/embed_mods.py */
#include <sys/stat.h>
#ifndef _WIN32
#include <dirent.h>
#endif

#include "modpack.h"

#define MOD_MAX 32
#define MOD_MEM (32u << 20)
#define MOD_FILE (1 << 20)              /* the biggest file */
#define MOD_FUEL 3000                   /* thousands of Lua steps for one call (a few hundredths of a second)... */
#define MOD_FUEL_START 40000            /* ...and for starting up */
#define MOD_FUEL_IN 300                 /* ...and inside of something the program is doing */
extern int cw_lua_fuel;                 /* lua_all.c */
typedef struct { char id[64], path[640], err[300]; unsigned long long stamp; int dir, on, fold /* its settings are collapsed */, keys /* may read all of them */, keyed /* wants some */, stop, errs, seen; unsigned told[8]; int ntold; lua_State *L; int H; size_t mem; unsigned wants; unsigned noted;
    unsigned char *zip; size_t zipn; char home[256];                /* dir: 1 a folder, 2 a zip (kept here while it runs; home: the folder in it) */
    char name[80], about[300], author[80], version[24], file[80];    /* from its manifest.json; file: what lies in the mods folder */
    ModImg *img[MOD_IMGS]; int nimg; size_t imgmem; } Mod;
static struct { Mod *m; int img, at, cols, rows, cell, flip, behind; double x, y, w, h, deg, alpha; } g_mworn[WHO_COUNT][6];       /* pictures the pets carry around */
static void mod_unwear(int who, int k) { if (g_mworn[who][k].m) { g_mworn[who][k].m = NULL; g_pets[who].gen++; } }
static Mod g_mod[MOD_MAX]; static int g_nmod, g_mod_depth, g_mod_sync, g_mod_wants;
static Mod *g_mod_cur;
static struct { Mod *m; int id, on, only; wchar_t t[64], grp[40]; } g_mmenu[48];       /* only: who + 1, 0 for everybody. grp: the sub-menu it is in */ static int g_mmenu_id;
static struct { Mod *m; char name[32], about[200]; } g_mtool[16];
/* the log: what the mods print, what went wrong and when they start and stop. The same thing again only counts up */
#define MOD_LOGS 240
typedef struct { char mod[64], t[340], fn[100], trace[900], at[20]; int err, n; } ModLog;
static ModLog g_mod_log[MOD_LOGS]; static int g_mod_logn;
static char g_mod_fn[100], g_mod_tb[900];                           /* which function of the mod failed, and how it got there */
#define MOD_THINGS 96
static struct { Mod *m; Pet w; uint32_t *px; int n, who, x, y, tap, drag, behind, under; double s, hx, hy; } g_thing[MOD_THINGS];     /* free pictures in the air, each in a window of its own */
static void plat_ghost_touch(Pet *w, int on);                       /* clicks on its picture reach us from now on: thing_click */
static void plat_ghost_top(Pet *w);                                 /* it comes in front of the others */
static int plat_button(void);                                      /* is the left button (or the finger) still down */
static struct { int on, k, x0, y0, x, y, lx, ly, moved; double dx, dy; } g_thing_hold;         /* the one the user holds: where the pointer was at first and just now */
static struct { Mod *m; int who; char t[160]; unsigned next; } g_ask;                          /* a mod asked for some words: the box above a pet is for it */
static struct { int k, x, y, b; } g_thing_clicks[16]; static int g_thing_nclicks;
static struct { Pet w; int who; } g_twin[4];                        /* who + 1, 0: free */
#define MOD_SOUNDS 24
static struct { Mod *m; char name[80]; unsigned char *d; size_t n; unsigned char *cut; float vol; unsigned began; } g_msound[MOD_SOUNDS]; static unsigned g_msound_at; static int g_msound_n;
static void plat_mod_sound(int slot, const unsigned char *wav, size_t n);     /* plays it; the bytes stay until plat_mod_sound(slot, NULL, 0) */
static Mod *g_mod_of[WHO_COUNT];                                    /* whose performance he is doing */
static double g_mod_goal[WHO_COUNT]; static char g_mod_going[WHO_COUNT];
static Pic *g_mod_pic; static Pet *g_mod_picp;
static unsigned g_mod_scan; static int g_mod_ready;
static double g_mod_phys[3] = { -1, -1, -1 };                       /* gravity, bounce, speed as a mod wants them */
static struct { int who, prev; } g_mod_click[16]; static int g_mod_clicks;

/* ------------------------------------------------------------------ files */
static int mod_root(char *p, int cap, const char *more)
{
    if (!plat_custom_file(0, p, cap)) return 0;
    char *cut = strrchr(p, '/'), *back = strrchr(p, '\\'); if (back > cut) cut = back;
    if (!cut || cut - p + (int)strlen(more) + 8 > cap) return 0;
    snprintf(cut + 1, (size_t)(cap - (cut + 1 - p)), "mods%s%s", more[0] ? "/" : "", more);
    return 1;
}
static void mod_mkdir(const char *p)
{
#ifdef _WIN32
    wchar_t w[700]; if (MultiByteToWideChar(CP_UTF8, 0, p, -1, w, 700)) CreateDirectoryW(w, NULL);
#else
    mkdir(p, 0755);
#endif
}
static unsigned long long mod_stamp(const char *p)                  /* changes when the file does; 0 = there is none */
{
#ifdef _WIN32
    wchar_t w[700]; WIN32_FILE_ATTRIBUTE_DATA d;
    if (!MultiByteToWideChar(CP_UTF8, 0, p, -1, w, 700) || !GetFileAttributesExW(w, GetFileExInfoStandard, &d) || (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return 0;
    return ((unsigned long long)d.ftLastWriteTime.dwHighDateTime << 32 | d.ftLastWriteTime.dwLowDateTime) * 31 + d.nFileSizeLow + 1;
#else
    struct stat s; if (stat(p, &s) || !S_ISREG(s.st_mode)) return 0;
#ifdef __APPLE__
    long ns = s.st_mtimespec.tv_nsec;
#else
    long ns = s.st_mtim.tv_nsec;
#endif
    return ((unsigned long long)s.st_mtime * 1000000007ull + (unsigned long long)ns) * 31 + (unsigned long long)s.st_size + 1;
#endif
}
static int mod_list(const char *dir, void (*f)(const char *name, void *), void *u)
{
#ifdef _WIN32
    wchar_t w[700]; char n[600]; WIN32_FIND_DATAW d;
    snprintf(n, sizeof n, "%s/*", dir);
    if (!MultiByteToWideChar(CP_UTF8, 0, n, -1, w, 700)) return 0;
    HANDLE h = FindFirstFileW(w, &d); if (h == INVALID_HANDLE_VALUE) return 0;
    do { if (WideCharToMultiByte(CP_UTF8, 0, d.cFileName, -1, n, sizeof n, NULL, NULL) && n[0] != '.') f(n, u); } while (FindNextFileW(h, &d));
    FindClose(h);
#else
    DIR *d = opendir(dir); struct dirent *e; if (!d) return 0;
    while ((e = readdir(d)) != NULL) if (e->d_name[0] != '.') f(e->d_name, u);
    closedir(d);
#endif
    return 1;
}
static char *mod_readn(const char *p, size_t most, size_t *n)
{
    FILE *f = plat_fopen(p, "rb"); if (!f) return NULL;
    size_t cap = 65536, k; char *s = (char *)malloc(cap + 1); *n = 0;
    while (s && (k = fread(s + *n, 1, cap - *n, f)) > 0) { *n += k; if (*n >= most) { free(s); s = NULL; } else if (*n == cap) { char *q = (char *)realloc(s, (cap *= 2) + 1); if (!q) free(s); s = q; } }
    if (s) s[*n] = 0;
    fclose(f); return s;
}
static char *mod_read(const char *p, size_t *n) { return mod_readn(p, MOD_FILE, n); }
static int mod_write(const char *p, const char *s, size_t n)
{
    FILE *f = plat_fopen(p, "wb"); if (!f) return 0;
    int ok = fwrite(s, 1, n, f) == n; return !fclose(f) && ok;
}
static int mod_ends(const char *n, const char *e) { size_t a = strlen(n), b = strlen(e); if (a <= b) return 0; for (n += a - b; *e; n++, e++) if ((*n >= 'A' && *n <= 'Z' ? *n + 32 : *n) != *e) return 0; return 1; }
/* a name that is safe to make a file of: letters, digits, space, - _ . ( and ) */
static int mod_plain(const char *n) { size_t k = strlen(n); if (!k || k > 48 || n[0] == ' ' || n[0] == '.' || n[k - 1] == ' ' || n[k - 1] == '.') return 0; for (; *n; n++) if (!((*n >= 'a' && *n <= 'z') || (*n >= 'A' && *n <= 'Z') || (*n >= '0' && *n <= '9') || strchr(" -_.()", *n))) return 0; return 1; }

/* ------------------------------------------------------------------ running Lua, safely */
static void mod_cut(char *o, size_t cap, const char *t)             /* a copy that does not end in the middle of a letter */
{
    int n = snprintf(o, cap, "%s", t); if (n < (int)cap) return;
    n = (int)cap - 1; while (n > 0 && ((unsigned char)o[n - 1] & 0xC0) == 0x80) n--;
    if (n > 0 && (unsigned char)o[n - 1] >= 0xC0) n--;
    o[n] = 0;
    { const char *full = t + n; unsigned char c = (unsigned char)*full; int len = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 0; if (len && n + len < (int)cap) { memcpy(o + n, full, (size_t)len); o[n + len] = 0; } }
}
static void mod_log_add(const char *who, const char *t, int err)
{
    char x[sizeof g_mod_log[0].t]; mod_cut(x, sizeof x, t); ModLog *l = NULL;
    for (int i = g_mod_logn - 1; i >= 0 && !l; i--) if (!strcmp(g_mod_log[i].mod, who)) { l = &g_mod_log[i]; if (l->err != err || strcmp(l->t, x) || (err && strcmp(l->fn, g_mod_fn))) l = NULL; break; }
    if (l) l->n++;
    else {
        if (g_mod_logn == MOD_LOGS) { memmove(g_mod_log, g_mod_log + 1, sizeof *g_mod_log * (MOD_LOGS - 1)); g_mod_logn--; }
        l = &g_mod_log[g_mod_logn++]; memset(l, 0, sizeof *l); snprintf(l->mod, sizeof l->mod, "%s", who); strcpy(l->t, x); l->err = err; l->n = 1;
        if (err) { strcpy(l->fn, g_mod_fn); mod_cut(l->trace, sizeof l->trace, g_mod_tb); }
    }
    time_t now = time(NULL); struct tm *q = localtime(&now); if (q) snprintf(l->at, sizeof l->at, "%02d:%02d:%02d", q->tm_hour, q->tm_min, q->tm_sec);
}
static void mod_logs(const char *who, const char *t) { mod_log_add(who, t, 0); }
static void plat_mod_notice(const char *title, const char *text, const char *id);      /* a notification with a button "See more", which calls mods_see(id) */
static void plat_mod_page(void);                                    /* the settings window to the front (it asks for the state, and g_ui_goto says where to go) */
static void mods_see(const char *id) { static char go[80]; snprintf(go, sizeof go, "modlog:%.60s", id); g_ui_goto = go; plat_mod_page(); }
/* a failure: into the log, and the user is told, once for each thing that goes wrong until the mod is started again */
static void mod_failed(Mod *m, const char *t)
{
    mod_log_add(m->id, t, 1);
    char k[440]; snprintf(k, sizeof k, "%s|%s", g_mod_fn, t); unsigned h = 2166136261u; for (const char *c = k; *c; c++) h = (h ^ (unsigned char)*c) * 16777619u;
    for (int i = 0; i < 8; i++) if (m->told[i] == h) return;
    if (m->ntold >= 8) return;
    m->told[m->ntold++] = h;
    char x[260], title[120]; mod_cut(title, sizeof title, m->name[0] ? m->name : m->id);
    if (g_mod_fn[0]) { snprintf(k, sizeof k, "%s failed: %s", g_mod_fn, t); mod_cut(x, sizeof x, k); } else mod_cut(x, sizeof x, t);
    plat_mod_notice(title, x, m->id);
}
static void *mod_alloc(void *ud, void *ptr, size_t old, size_t n)
{
    Mod *m = (Mod *)ud; if (!ptr) old = 0;
    if (!n) { m->mem -= old; free(ptr); return NULL; }
    if (n > old && m->mem + (n - old) > MOD_MEM) return NULL;
    void *q = realloc(ptr, n); if (q) m->mem = m->mem - old + n;
    return q;
}
static void mod_hook(lua_State *L, lua_Debug *a)
{
    (void)a;
    if (--cw_lua_fuel < 0) { lua_sethook(L, mod_hook, LUA_MASKCOUNT, 1); luaL_error(L, "took too long"); }      /* and again at the next step: a pcall does not save it */
}
static char *mod_res(Mod *m, const char *name, size_t most, size_t *n);
/* a line of one of the mod's files, for the name of a function that has none when it is called: local function jump(...), cw.menu("hat", function(... */
static int mod_line(Mod *m, const char *src, int line, char *o, size_t cap)
{
    size_t n; char *s = m->dir ? mod_res(m, src, MOD_FILE, &n) : mod_read(m->path, &n), *p = s; if (!s) return 0;
    while (p && --line > 0) { p = strchr(p, '\n'); if (p) p++; }
    if (p) { while (*p == ' ' || *p == '\t') p++; char *e = p + strcspn(p, "\r\n"); *e = 0; mod_cut(o, cap, p); }
    free(s); return p != NULL && *o;
}
/* who failed: the first function of the mod itself on the way up from the error, and what it had called */
static void mod_blame(lua_State *L, int level)
{
    lua_Debug a; char call[60] = "", line[140] = "", fn[60] = "", src[80] = ""; if (g_mod_fn[0]) return;
    for (; lua_getstack(L, level, &a); level++) {
        lua_getinfo(L, "Snl", &a);
        if (a.source[0] != '@') { snprintf(call, sizeof call, "%.50s", a.name && a.namewhat[0] && strcmp(a.name, "error") ? a.name : ""); continue; }       /* cw's own: the last one is what the mod called, if Lua still knows its name */
        snprintf(src, sizeof src, "%.70s", a.source + 1);
        if (!strcmp(a.what, "main")) snprintf(fn, sizeof fn, "the main part");
        else if (g_mod_cur && mod_line(g_mod_cur, src, a.linedefined, line, sizeof line)) {
            char *f = strstr(line, "function"), *b = f ? f + 8 : NULL; size_t k;
            if (b) { b += strspn(b, " "); k = strcspn(b, "( "); if (k) snprintf(fn, sizeof fn, "%.*s()", (int)(k > 50 ? 50 : k), b); }
            if (!fn[0] && f && f > line) {                /* name = function(    cw.on("tick", function( */
                *f = 0; char *q = line + strlen(line); while (q > line && (q[-1] == ' ' || q[-1] == ',' || q[-1] == '=')) *--q = 0;
                q = !strncmp(line, "local ", 6) ? line + 6 : line; char *eq = strchr(q, '('); int open = eq != NULL && !strchr(eq, ')'); snprintf(fn, sizeof fn, "%.50s%s", q, open ? ")" : eq ? "" : "()");
            }
        }
        if (!fn[0]) { if (a.name && a.namewhat[0]) snprintf(fn, sizeof fn, "%.50s()", a.name); else snprintf(fn, sizeof fn, "the function in line %d", a.linedefined); }
        break;
    }
    if (!fn[0]) return;
    if (call[0]) snprintf(g_mod_fn, sizeof g_mod_fn, "%.55s, calling %.30s,", fn, call); else snprintf(g_mod_fn, sizeof g_mod_fn, "%.90s", fn);
}
static void mod_keep(lua_State *L, lua_State *of, int level)        /* the way to the error, without cw's own part of it */
{
    if (g_mod_tb[0]) return;
    luaL_traceback(L, of, NULL, level); const char *s = lua_tostring(L, -1); size_t n = 0;
    while (s && *s) { size_t k = strcspn(s, "\n"); if (!strstr(s, "[C]") || strstr(s, "[C]") > s + k) { char l[200]; snprintf(l, sizeof l, "%.*s", (int)(k > 190 ? 190 : k), s); if (strncmp(l, "\tcw:", 4) && n + strlen(l) + 2 < sizeof g_mod_tb) n += (size_t)snprintf(g_mod_tb + n, sizeof g_mod_tb - n, "%s%s", n ? "\n" : "", l); } s += k; if (*s) s++; }
    lua_pop(L, 1);
}
static int mod_trace(lua_State *L) { int left = cw_lua_fuel; if (cw_lua_fuel < 2000) { cw_lua_fuel = 2000; } mod_blame(L, 1); mod_keep(L, L, 1); cw_lua_fuel = left; if (!lua_tostring(L, 1)) { lua_pushfstring(L, "(an error that is a %s)", luaL_typename(L, 1)); lua_replace(L, 1); } lua_settop(L, 1); return 1; }
static int mc_failed(lua_State *L) { lua_State *co = lua_tothread(L, 1); if (co) { g_mod_fn[0] = g_mod_tb[0] = 0; mod_blame(co, 0); mod_keep(L, co, 0); } return 0; }       /* (a film of cw.run: its own stack is still there) */
static void mod_bad(Mod *m, const char *e)
{
    char t[300]; snprintf(t, sizeof t, "%.290s", e ? e : "?"); char *nl = strchr(t, '\n'); if (nl) *nl = 0;
    mod_failed(m, t); snprintf(m->err, sizeof m->err, "%s", t);
    if (cw_lua_fuel < 0) m->stop = 1;
    if (strstr(t, "not enough memory") || ++m->errs >= 25) m->stop = 1;
    if (m->stop & 1) mod_logs(m->id, "stopped. Switch it off and on again, or change its file, to start it once more");
}
/* H.<fn> is pushed; push the arguments, then mod_run. Leaves nr results on the stack when it returns 1, nothing otherwise */
static int mod_begin(Mod *m, const char *fn)
{
    if (!m->L || m->stop || g_mod_depth >= 4) return 0;
    if (!lua_checkstack(m->L, 20)) return 0;
    lua_rawgeti(m->L, LUA_REGISTRYINDEX, m->H); lua_getfield(m->L, -1, fn); lua_remove(m->L, -2);
    return 1;
}
static int mod_run(Mod *m, int na, int nr, int fuel)
{
    lua_State *L = m->L; Mod *was = g_mod_cur; int left = cw_lua_fuel, give = fuel;
    int base = lua_gettop(L) - na;
    if (g_mod_depth && left < fuel) { lua_settop(L, base - 1); return 0; }         /* another mod has used up its time: not this one's fault */
    lua_pushcfunction(L, mod_trace); lua_insert(L, base);
    g_mod_cur = m; g_mod_depth++; cw_lua_fuel = give;
    lua_sethook(L, mod_hook, LUA_MASKCOUNT, 1000);
    if (g_mod_depth == 1) g_mod_fn[0] = g_mod_tb[0] = 0;
    int ok = lua_pcall(L, na, nr, base) == LUA_OK;
    if (!ok) { const char *e = lua_tostring(L, -1); mod_bad(m, e); g_mod_fn[0] = g_mod_tb[0] = 0; lua_settop(L, base - 1); }
    else lua_remove(L, base);
    int used = give - cw_lua_fuel;
    g_mod_depth--; g_mod_cur = was; cw_lua_fuel = left - (g_mod_depth ? used + 1 : 0);
    return ok;
}

/* ------------------------------------------------------------------ what a mod can reach (C.xxx in mods.lua) */
static void mod_w8(lua_State *L, const wchar_t *w) { UiStr u = { NULL, 0, 0 }; ai_w8(&u, w ? w : L""); lua_pushstring(L, u.s ? u.s : ""); free(u.s); }
static int mod_who(lua_State *L, int i) { lua_Integer w = luaL_checkinteger(L, i); luaL_argcheck(L, w >= 0 && w < WHO_COUNT, i, "no such pet"); return (int)w; }
static double mod_num(lua_State *L, int i, double lo, double hi) { double v = luaL_checknumber(L, i); if (!(v == v)) v = 0; return clampd(v, lo, hi); }
static int mod_here(Pet *p) { return p->alive && p->st != ST_BYE; }
/* he can be told to do something physical: nobody holds him, carries him, or is in the middle of something with him */
static int mod_can(Pet *p) { return mod_here(p) && !p->dragging && !p->pressed && p->st != ST_DRAG && p->st != ST_BRIDGE && p->st != ST_CARRY && p->uq < GX_HIGHFIVE && !p->popping; }

static int mc_count(lua_State *L) { lua_pushinteger(L, WHO_COUNT); return 1; }
static int mc_name(lua_State *L) { mod_w8(L, CHARS[mod_who(L, 1)].name); return 1; }
static int mc_id(lua_State *L) { lua_pushstring(L, g_mod_cur->id); return 1; }
static int mc_busy(lua_State *L) { lua_pushboolean(L, g_mod_sync > 0); return 1; }
static int mc_version(lua_State *L) { lua_pushstring(L, up_version()); return 1; }
static int mc_who(lua_State *L)                                     /* a name, however it is written; the start of one will do */
{
    const char *s = luaL_checkstring(L, 1); int part = -1; char a[64]; int n = 0;
    for (; *s && n < 63; s++) { int c = *s >= 'A' && *s <= 'Z' ? *s + 32 : (unsigned char)*s; if (c != ' ' && c != '-' && c != '_') a[n++] = (char)c; }
    a[n] = 0; if (!n) return 0;
    for (int i = 0; i < WHO_COUNT; i++) {
        if (!who_exists(i) && !(g_copy[i] && g_pets[i].alive)) continue;
        UiStr u = { NULL, 0, 0 }; ai_w8(&u, CHARS[i].name); int k = 0, same = 1;
        for (const char *c = u.s; c && *c; c++) { int q = *c >= 'A' && *c <= 'Z' ? *c + 32 : (unsigned char)*c; if (q == ' ' || q == '-' || q == '_') continue; if (k < n && (char)q != a[k]) { same = 0; break; } k++; }
        free(u.s);
        if (same && k == n) { lua_pushinteger(L, i); return 1; }
        if (same && k > n && part < 0) part = i;
    }
    if (part < 0) return 0;
    lua_pushinteger(L, part); return 1;
}
static int mc_list(lua_State *L)
{
    int out = lua_toboolean(L, 1), n = 0; lua_newtable(L);
    for (int i = 0; i < WHO_COUNT; i++) if (out ? mod_here(&g_pets[i]) : who_exists(i)) { lua_pushinteger(L, i); lua_rawseti(L, -2, ++n); }
    return 1;
}
static const char *const MOD_KEYS[] = { "name", "out", "dead", "x", "y", "vx", "vy", "state", "facing", "size", "width", "height", "on_ground", "on_window", "floating", "sleeping", "held", "busy",
    "left", "right", "saying", "wounds", "evil", "partner", "head_x", "head_y", "slot", "hidden", "lift", "angle", "wrap", "steady", "hp", "bleeding", "hand_x", "hand_y", "hand_angle", NULL };
static int mc_known(lua_State *L) { const char *k = lua_tostring(L, 1); for (int i = 0; k && MOD_KEYS[i]; i++) if (!strcmp(k, MOD_KEYS[i])) { lua_pushboolean(L, 1); return 1; } return 0; }
static int mod_settable(const char *k) { static const char *const S[] = { "x", "facing", "hidden", "lift", "angle", "wrap", "steady" }; for (int i = 0; k && i < 7; i++) if (!strcmp(k, S[i])) return 1; return 0; }
static int mc_settable(lua_State *L) { lua_pushboolean(L, lua_type(L, 1) == LUA_TSTRING && mod_settable(lua_tostring(L, 1))); return 1; }
static void mod_state(char *o, int st) { const char *s = st_names[st]; while ((*o++ = (char)(*s >= 'A' && *s <= 'Z' ? *s + 32 : *s)) != 0) s++; }
/* the hand on the side he looks to, wherever he is: standing, in any pose or tumbling about. deg: which way the arm points, 0 ahead, 90 up */
static void mod_hand(Pet *p, double *x, double *y, double *deg)
{
    float t[11][2]; double x0, y0; int fi = p->facing > 0, fr = p->frame, rigid;
    if (!p->rb_on && fr >= F_COUNT && !FS(p)->rigid && p->lay[4 + fi][L_TORSO]) {
        need_frame(p, fi, fr); const float *h = p->xfar[fi][fr - F_COUNT]; sprite_to_world(p, h[0], h[1], x, y); sprite_to_world(p, h[0] - 20 * cos(h[2]), h[1] - 20 * sin(h[2]), &x0, &y0);
    } else if ((rigid = world_pts(p, t)) != 0) {        /* nobody's arms: at his side */
        double mx = (t[0][0] + t[1][0]) * 0.5, my = (t[0][1] + t[1][1]) * 0.5, dx = t[1][0] - t[0][0], dy = t[1][1] - t[0][1], d = hypot(dx, dy); if (d < 1) { dx = 0; dy = d = 1; }
        double sx = dy / d * p->facing, sy = -dx / d * p->facing, w = half_w(p); *x = mx + sx * w; *y = my + sy * w; x0 = mx; y0 = my; if (!p->rb_on && p->frame >= F_COUNT + XF_MODPOSE0) { double a = g_mposes[p->frame - F_COUNT - XF_MODPOSE0].v[2] * 5 + g_mposes[p->frame - F_COUNT - XF_MODPOSE0].v[3] * 5 - 90; a *= M_PI / 180; x0 = *x - cos(a) * p->facing * 9; y0 = *y + sin(a) * 9; }
    } else { *x = t[J_WF][0]; *y = t[J_WF][1]; x0 = t[J_EF][0]; y0 = t[J_EF][1]; }
    *deg = atan2(-(*y - y0), (*x - x0) * p->facing) * 180 / M_PI;
}
static int mc_get(lua_State *L)
{
    int who = mod_who(L, 1); Pet *p = &g_pets[who]; const char *k = lua_type(L, 2) == LUA_TSTRING ? lua_tostring(L, 2) : ""; int out = mod_here(p);
#define K(s) !strcmp(k, s)
    if (K("name")) mod_w8(L, CHARS[who].name);
    else if (K("out")) lua_pushboolean(L, out);
    else if (K("slot")) { if (who < WHO_CUSTOM0) return 0; lua_pushinteger(L, who - WHO_CUSTOM0 + 1); }
    else if (!p->alive) { if (K("x") || K("y") || K("vx") || K("vy") || K("facing")) lua_pushnumber(L, 0); else if (K("state")) lua_pushstring(L, "away"); else return 0; }
    else if (K("x")) lua_pushnumber(L, p->px);
    else if (K("y")) lua_pushnumber(L, p->py + p->hop);
    else if (K("vx")) lua_pushnumber(L, p->rb_on && p->nrb ? p->rb[0].vx : 0);
    else if (K("vy")) lua_pushnumber(L, p->rb_on && p->nrb ? -p->rb[0].vy : 0);
    else if (K("dead")) lua_pushboolean(L, p->dead);
    else if (K("state")) { char s[16]; mod_state(s, p->st); lua_pushstring(L, p->dead ? "dead" : p->st == ST_SIT && p->sit_sleep ? "sleep" : p->uq == UQ_MOD ? "mod" : s); }
    else if (K("facing")) lua_pushinteger(L, p->facing);
    else if (K("size")) lua_pushnumber(L, p->s);
    else if (K("width")) lua_pushnumber(L, 2 * half_w(p));
    else if (K("height")) lua_pushnumber(L, stand_height(p));
    else if (K("on_ground")) lua_pushboolean(L, on_ground(p) && !p->rb_on);
    else if (K("on_window")) lua_pushboolean(L, on_ground(p) && !p->rb_on && p->plat != 0);
    else if (K("floating")) lua_pushboolean(L, !on_ground(p));
    else if (K("sleeping")) lua_pushboolean(L, p->st == ST_SIT && p->sit_sleep);
    else if (K("held")) lua_pushboolean(L, p->dragging || p->st == ST_DRAG);
    else if (K("busy")) lua_pushboolean(L, !uq_free(p));
    else if (K("left") || K("right")) { double l, r; int a, b; walk_bounds(p, &l, &r, &a, &b); lua_pushnumber(L, K("left") ? l : r); }
    else if (K("saying")) lua_pushboolean(L, p->b_life > 0);
    else if (K("wounds")) lua_pushinteger(L, p->nwounds);
    else if (K("evil") || K("is_evil")) lua_pushboolean(L, p->evil);
    else if (K("transformed")) lua_pushboolean(L, zd_on(p) || p->set == SET_VERITYM || p->set == SET_CENB);
    else if (K("copy_of")) { if (!g_copy[who]) return 0; mod_w8(L, CHARS[g_copy[who] - 1].name); }
    else if (K("scale")) lua_pushnumber(L, g_big[who] > 0 ? g_big[who] : 1);
    else if (K("wearing_now")) { lua_newtable(L); int n = 0; for (int i = 0; i < SLOT_COUNT; i++) if (p->acc[i] >= 0) { mod_w8(L, cw_acc[p->acc[i]].name); lua_rawseti(L, -2, ++n); } }
    else if (K("partner")) { if (p->partner < 0) return 0; mod_w8(L, CHARS[p->partner].name); }
    else if (K("head_x") || K("head_y")) { double x, y; head_center(p, &x, &y); lua_pushnumber(L, K("head_x") ? x : y); }
    else if (K("hidden")) lua_pushboolean(L, p->alpha == 0);
    else if (K("lift")) lua_pushnumber(L, -p->hop / p->s);
    else if (K("wrap")) lua_pushboolean(L, g_wrap[p->who]);
    else if (K("steady")) lua_pushboolean(L, steady(p));
    else if (K("hp")) lua_pushnumber(L, clampd(p->hp / HP_MAX, 0, 1) * 100);
    else if (K("bleeding")) lua_pushboolean(L, p->nwounds > 0 && (p->dead || p->bleed_left > 0));
    else if (k[0] == 'h' && k[1] == 'a' && (K("hand_x") || K("hand_y") || K("hand_angle"))) { double x, y, a; mod_hand(p, &x, &y, &a); lua_pushnumber(L, k[5] == 'x' ? x : k[5] == 'y' ? y : a); }
    else if (K("angle")) lua_pushnumber(L, p->angle * 57.29577951);
    else return 0;
    return 1;
}
static int mc_set(lua_State *L)
{
    Pet *p = &g_pets[mod_who(L, 1)]; const char *k = luaL_checkstring(L, 2); int mine = p->alive && p->uq == UQ_MOD && g_mod_of[p->who] == g_mod_cur;
    if (!mod_can(p)) return 0;
    if (K("facing")) { p->facing = mod_num(L, 3, -1, 1) < 0 ? -1 : 1; p->gen++; }
    else if (!mine) { if (K("x")) return luaL_error(L, "pet.x can only be set inside a performance (pet:act); use pet:walk_to or pet:teleport"); return luaL_error(L, "pet.%s can only be set inside a performance (pet:act)", k); }
    else if (K("x")) { double l, r; int a, b; walk_bounds(p, &l, &r, &a, &b); if (soaring(p)) { l = p->work_l - 500 * p->s; r = p->work_r + 500 * p->s; } p->px = clampd(mod_num(L, 3, -1e6, 1e6), l, r); }
    else if (K("lift")) p->hop = -mod_num(L, 3, 0, 2400) * p->s;
    else if (K("wrap")) g_wrap[p->who] = lua_toboolean(L, 3);
    else if (K("steady")) g_steady[p->who] = lua_toboolean(L, 3);
    else if (K("angle")) p->angle = mod_num(L, 3, -36000, 36000) / 57.29577951;
    else if (K("hidden")) p->alpha = lua_toboolean(L, 3) ? 0 : 255;
    return 0;
}
static int mc_say(lua_State *L)
{
    Pet *p = &g_pets[mod_who(L, 1)]; const char *t = luaL_checkstring(L, 2); double s = mod_num(L, 3, 0.3, 60); wchar_t w[300];
    if (!mod_here(p) || p->dead || !t[0]) return 0;
    ai_u2w(t, w, 300); say(p, w, (int)(s * TPS)); lua_pushboolean(L, 1); return 1;
}
static void mod_free(Pet *p)                                        /* out of whatever he was doing by himself */
{
    if (p->uq) uq_end(p);
    end_inter(p); p->walk_to = -1; p->walk_follow = 0; p->pending = 0; g_mod_going[p->who] = 0;
}
static int mod_loose(Pet *p)                                       /* out of whatever it is, a game with others too */
{
    if (p->dragging || p->pressed || p->st == ST_DRAG || p->popping) return 0;
    if (g_sp.on && g_sp.who == p->who) sp_stop();
    if (p->uq >= GX_HIGHFIVE) ga_end();
    sp_free(p, p); mod_free(p); if (p->st == ST_SIT) set_state(p, ST_STAND, 40);
    return 1;
}
static int g_mod_gen[WHO_COUNT];                                    /* which performance of his this is */
static int mod_act(lua_State *L, Pet *p, const char *k)
{
    static const struct { const char *n; int cmd; } CMD[] = { { "wave", IDM_WAVE }, { "follow", IDM_FOLLOW }, { "jump", IDM_JUMP }, { "sit", IDM_SIT }, { "hang", IDM_HANG }, { "edge", IDM_EDGE },
        { "climb_up", IDM_CLIMB_UP }, { "climb_down", IDM_CLIMB_DOWN }, { "boost", IDM_BOOST }, { "ceiling", IDM_CEIL }, { "underside", IDM_BOTTOM }, { "shake", IDM_SHAKE }, { "pull", IDM_PULL },
        { "stretch", IDM_STRETCH }, { "group", IDM_GROUP }, { "trick", IDM_TRICK }, { "chatter", IDM_SAY }, { "evil", IDM_EVIL }, { "transform", IDM_ZANDRO } };
    if (K("spawn")) { if (p->alive) return 1; if (g_mod_depth > 1) return 0; spawn((int)(p - g_pets), NULL); return p->alive; }
    if (!mod_here(p)) return 0;
    if (K("evil")) { handle_cmd(p, IDM_EVIL); return 1; }           /* (only how he looks: also in the middle of a game) */
    if (K("bye")) { begin_bye(p); return 1; }
    if (K("revive")) { revive(p); return 1; }
    if (K("revive_now")) { revive_now(p); return 1; }
    if (K("patch")) { patch_up(p); return 1; }
    if (p->dead) return 0;
    if (K("poke")) { poke(p); return 1; }
    if (K("kill") || K("damage")) {                                 /* for real: he lies there till somebody revives him, and the others are sorry */
        if (p->dragging || p->st == ST_DRAG || p->popping || p->cut) return 0;
        if (K("damage")) { p->hp -= (float)mod_num(L, 3, 0, 1e4) * HP_MAX / 100; if (p->hp > 0) return 1; }
        mod_free(p); force_ragdoll(p); if (!p->rb_on) return 0; go_down(p); return 1;
    }
    if (K("push")) {                                                /* a shove: whoever is flying already goes on with that much more */
        double vx = mod_num(L, 3, -4000, 4000), vy = mod_num(L, 4, -4000, 4000); if (!mod_can(p) || steady(p)) return 0;
        if (!p->rb_on) { mod_free(p); force_ragdoll(p); } if (!p->rb_on) return 0;
        for (int i = 0; i < p->nrb; i++) { p->rb[i].vx += vx; p->rb[i].vy -= vy; } return 1;
    }
    if (K("free")) return p->uq != UQ_MOD && mod_loose(p);
    if (K("shoot")) { double x, y; if (!mod_can(p)) return 0; mod_free(p); head_center(p, &x, &y); shoot_pet(p, x, y + 30 * p->s); return 1; }
    if (!mod_can(p)) return 0;
    if (K("transform") && !alter_item(p)) return 0;
    for (int i = 0; i < (int)(sizeof CMD / sizeof CMD[0]); i++) if (K(CMD[i].n)) { if (p->uq) uq_end(p); g_mod_going[p->who] = 0; if (p->st == ST_SIT) set_state(p, ST_STAND, 40); handle_cmd(p, CMD[i].cmd); return 1; }
    if (K("undress")) { for (int i = 0; i < SLOT_COUNT; i++) p->acc[i] = -1; p->cworn = 0; acc_rebuild(p); return 1; }
    if (K("ragdoll")) { mod_free(p); force_ragdoll(p); return 1; }
    if (K("throw")) {
        double vx = mod_num(L, 3, -4000, 4000), vy = mod_num(L, 4, -4000, 4000); mod_free(p); force_ragdoll(p); if (!p->rb_on) return 0;
        for (int i = 0; i < p->nrb; i++) { p->rb[i].vx += vx; p->rb[i].vy -= vy; }
        p->rb[0].w += vx * 0.002; p->was_thrown = 1; return 1;
    }
    if (K("teleport")) {
        double hw = half_w(p), x = clampd(mod_num(L, 3, -1e6, 1e6), p->work_l + hw, p->work_r - hw), y = mod_num(L, 4, -1e9, 1e6);
        y = y < -1e8 ? p->py : clampd(y, p->work_t + stand_height(p), p->work_b);
        mod_free(p); if (p->st == ST_WHANG || p->st == ST_EDGE) force_ragdoll(p);
        if (p->rb_on) { double dx = x - p->px, dy = y - p->py; for (int i = 0; i < p->nrb; i++) { p->rb[i].x += dx; p->rb[i].y += dy; } p->px = x; p->py = y; return 1; }
        p->px = x; p->py = y; p->plat = 0; p->leave_win = 0; p->jumping = 0; p->vx = p->vy = 0; p->flight = FLIGHT_ANY; p->tgt_kind = TGT_NONE; set_state(p, ST_FALL, 0); return 1;
    }
    if (p->rb_on || !on_ground(p)) return 0;                        /* the rest needs his feet on something */
    if (K("leap")) { double x = mod_num(L, 3, p->work_l, p->work_r), y = mod_num(L, 4, p->work_t, p->work_b); mod_free(p); launch_to(p, x, y); return 1; }
    if (K("perform")) {
        if (p->uq == UQ_MOD && g_mod_of[p->who] != g_mod_cur) return 0;
        mod_free(p); if (p->st != ST_STAND) set_state(p, ST_STAND, 40);
        uq_begin(p, UQ_MOD); g_mod_of[p->who] = g_mod_cur; g_mod_gen[p->who]++; return 1;
    }
    if (K("walk_to") || K("run_to")) {
        double l, r, x = mod_num(L, 3, -1e6, 1e6); int a, b; walk_bounds(p, &l, &r, &a, &b); x = clampd(x, l, r);
        mod_free(p); if (fabs(x - p->px) < 6 * p->s) return 1;
        p->facing = x > p->px ? 1 : -1; set_state(p, ST_WALK, 4000); p->run_t = k[0] == 'r' ? 4000 : 0;
        g_mod_goal[p->who] = x; g_mod_going[p->who] = 1; return 1;
    }
    if (K("visit") || K("talk") || K("hug") || K("tag") || K("greet") || K("laser")) {
        Pet *o = &g_pets[mod_who(L, 3)]; if (o == p || !mod_here(o) || o->dead) return 0;
        if (K("laser")) { if (!mod_can(o) || on_task(o)) return 0; face(p, o); laser_beams(p, o); mod_free(o); pet_knock(o, p->facing * 900 * o->s, -700 * o->s, 0); return 1; }
        if (o->rb_on || o->plat != p->plat) return 0;
        if (p->uq) uq_end(p);
        g_mod_going[p->who] = 0; go_hang_out(p, o->who, K("talk") ? IT_TALK : K("hug") ? IT_HUG : K("tag") ? IT_TAG : IT_WAVE); return 1;
    }
    if (K("stand") || K("wake")) { mod_free(p); p->sit_sleep = 0; set_state(p, ST_STAND, 90); return 1; }
    if (K("sleep")) { mod_free(p); set_state(p, ST_SIT, 1500); p->sit_sleep = 1; return 1; }
    if (K("dance") || K("unique")) { mod_free(p); set_state(p, ST_STAND, 40); return k[0] == 'd' ? start_bop(p) : start_unique(p); }
    return 0;
}
static int mc_copy(lua_State *L)                                    /* (pet) one more of him; its number, or nothing */
{
    Pet *p = &g_pets[mod_who(L, 1)], *q; if (!mod_here(p) || g_mod_depth > 1 || !(q = copy_of(p))) return 0;
    lua_pushinteger(L, q->who); return 1;
}
static int mc_resize(lua_State *L)                                  /* (pet, times his usual size) until he leaves */
{
    Pet *p = &g_pets[mod_who(L, 1)]; double k = mod_num(L, 2, 0.4, 2);
    if (!mod_here(p) || p->dead || p->rb_on || p->dragging || p->pressed || p->popping || p->cut || p->halved || p->set == SET_VERITYM) return 0;
    if (fabs(k - (g_big[p->who] > 0 ? g_big[p->who] : 1)) > 0.004) { g_big[p->who] = k; rescale(p); if (on_ground(p)) p->py = ground_y(p) - frame_low(p, p->frame); p->b_life = p->b_life > 0 ? 1 : 0; p->gen++; }
    lua_pushboolean(L, 1); return 1;
}
/* (pet, how, others...) his own move on them, as the AI has it done: walks over, waits until they are free, one after another */
static int mc_special(lua_State *L)
{
    static const struct { const char *n; int toss, who; } HOW[] = { { "", 0, -1 }, { "throw", 1, -1 }, { "rko", 6, -1 }, { "bones", 7, WHO_SUNDS }, { "blasters", 8, WHO_SUNDS }, { "pounce", 9, WHO_GURT }, { "smack", 10, WHO_GURT } };
    Pet *p = &g_pets[mod_who(L, 1)]; const char *k = luaL_checkstring(L, 2); int m[WHO_COUNT], n = 0, h = -1;
    for (int i = 0; i < (int)(sizeof HOW / sizeof HOW[0]); i++) if (!strcmp(HOW[i].n, k)) h = i;
    if (h < 0) return luaL_error(L, "there is no special move \"%s\" (throw, rko, bones, blasters, pounce, smack, or none for the pet's own)", k);
    if (!mod_can(p) || p->rb_on || g_sp.on || (HOW[h].who >= 0 && who_orig(p->who) != HOW[h].who) || (HOW[h].toss > 8 && !zd_on(p))) return 0;
    for (int i = 3; i <= lua_gettop(L) && n < WHO_COUNT; i++) m[n++] = mod_who(L, i);
    mod_free(p); if (!sp_start(p, m, n)) return 0; g_sp.toss = HOW[h].toss; lua_pushboolean(L, 1); return 1;
}
static int mc_act(lua_State *L) { Pet *p = &g_pets[mod_who(L, 1)]; lua_pushboolean(L, mod_act(L, p, luaL_checkstring(L, 2))); return 1; }
/* (pet, weapon, damage or -1, x, y, side it comes from, stand) the real thing: a wound where it hits, blood, a stagger or a fall, and death. The dead
 * can be hit too. stand: he keeps standing and doing what he does, unless it kills him */
static int mc_shot(lua_State *L)
{
    Pet *p = &g_pets[mod_who(L, 1)]; int gun = (int)mod_num(L, 2, 0, GUN_COUNT - 1), was = g_weapon; double dmg = mod_num(L, 3, -1, 1e4), x = mod_num(L, 4, -1e5, 1e5), y = mod_num(L, 5, -1e5, 1e5), side = mod_num(L, 6, -1, 1); int stand = lua_toboolean(L, 7);
    if (!mod_here(p) || p->dragging || p->st == ST_DRAG || p->popping || p->cut) return 0;
    if (side == 0) side = x < p->px ? -1 : 1;
    float h = (float)(dmg < 0 ? WEAPONS[gun].dmg : dmg * HP_MAX / 100);
    { double c = p->rb_on && p->nrb ? p->rb[body_at(p, x, y)].x : p->px, w = half_w(p) * 0.8, in = clampd((x - c) * side, 2 * p->s, w); if (!p->rb_on) { x = c + side * in; y = clampd(y, p->py + p->hop - stand_height(p) * 0.98, p->py + p->hop - 4 * p->s); } else if (fabs(x - c) < 2 * p->s) x = c + side * 2 * p->s; }
    if (stand && !p->dead && !p->rb_on && p->hp > h) {
        float pts[11][2], ox = 0, oy = 0; int rigid = world_pts(p, pts); Wound w; wound_make(&w, (const float(*)[2])pts, rigid, p->facing > 0, (float)p->s, (float)x, (float)y, FS(p)->head_r10 * 0.1f * (float)p->s); wound_add(p->wounds, &p->nwounds, &w); p->gen++;
        Blood *b = pet_blood(p, &ox, &oy); if (b) { b->s = (float)p->s; b->g = 0.62f * (float)p->s; bl_spray(b, (float)x - ox, (float)y - oy, (float)-side, -0.25f, WEAPONS[gun].drops, WEAPONS[gun].power); }
        p->hp -= h; p->bleed_t = rnd(8, 25); p->bleed_left = 1300; if (p->shot_cd <= 0) { say(p, pick(CHARS[p->who].shot), 45); p->shot_cd = 60; }
    } else { if (!p->dead && p->uq) mod_free(p); g_weapon = gun; g_shot_dmg = h; shoot_pet(p, x, y); g_weapon = was; g_shot_dmg = -1; }
    lua_pushboolean(L, 1); return 1;
}
/* (pet or -1, x, y, dirx, diry, count, power, oil) blood that flies, drips and stays on the floor and on windows like all of it; nothing: wipes it all away */
static int mc_blood(lua_State *L)
{
    if (!lua_gettop(L)) { plat_blood_clear(); return 0; }
    int who = (int)luaL_checkinteger(L, 1); double x = mod_num(L, 2, -1e5, 1e5), y = mod_num(L, 3, -1e5, 1e5); Pet *p = NULL; float ox = 0, oy = 0;
    if (who >= 0 && who < WHO_COUNT && g_pets[who].alive) p = &g_pets[who]; else for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && (!p || fabs(g_pets[i].px - x) < fabs(p->px - x))) p = &g_pets[i];
    if (!p) return 0; Blood *b = pet_blood(p, &ox, &oy); if (!b) return 0;
    if (!lua_isnoneornil(L, 8)) b->oil = lua_toboolean(L, 8); else if (who < 0) b->oil = 0;
    b->s = (float)p->s; b->g = 0.62f * (float)p->s; int n = (int)mod_num(L, 6, 0, 60); cw_lua_fuel -= n / 4 + 1;
    bl_spray(b, (float)x - ox, (float)y - oy, (float)mod_num(L, 4, -1, 1), (float)mod_num(L, 5, -1, 1), n, (float)mod_num(L, 7, 0.1, 4)); lua_pushboolean(L, 1); return 1;
}
/* what one mod tells the others: heard on the next tick */
static struct { char name[48], text[300], from[64]; } g_mod_msg[24]; static int g_mod_msgs;
static int mc_send(lua_State *L) { if (g_mod_msgs >= 24) return 0; mod_cut(g_mod_msg[g_mod_msgs].name, 48, luaL_checkstring(L, 1)); mod_cut(g_mod_msg[g_mod_msgs].text, 300, luaL_checkstring(L, 2)); snprintf(g_mod_msg[g_mod_msgs].from, 64, "%s", g_mod_cur->id); g_mod_msgs++; lua_pushboolean(L, 1); return 1; }
static int mc_wear(lua_State *L)                                    /* (pet, what, on): only until he is sent home, nothing is saved */
{
    Pet *p = &g_pets[mod_who(L, 1)]; const char *s = luaL_checkstring(L, 2); int i, all = 1;
    for (i = 0; i < ACC_COUNT; i++) { const wchar_t *w = cw_acc[i].name; const char *c = s; for (; *w && *c; w++, c++) if ((*w | 32) != (*c | 32)) break; if (!*w && !*c) break; }
    if (i == ACC_COUNT) { char t[400] = ""; for (int q = 0; q < ACC_COUNT; q++) { char n[40]; int k = 0; for (const wchar_t *w = cw_acc[q].name; *w && k < 38; w++) n[k++] = (char)*w; n[k] = 0; snprintf(t + strlen(t), sizeof t - strlen(t), "%s%s", q ? ", " : "", n); } return luaL_error(L, "nothing to wear is called \"%s\". There is: %s", s, t); }
    int sl = cw_acc[i].slot; all = p->alive && p->acc[sl] == i && !(p->cworn && p->cslot == sl);
    if (lua_isnoneornil(L, 3)) { lua_pushboolean(L, all); return 1; }
    if (!mod_here(p)) return 0;
    if (lua_toboolean(L, 3) != all) { if (all) p->acc[sl] = -1; else { p->acc[sl] = i; if (p->cslot == sl) p->cworn = 0; } acc_rebuild(p); p->gen++; }
    lua_pushboolean(L, 1); return 1;
}
static int mc_chat(lua_State *L)                                    /* two of them play a conversation, line by line */
{
    static wchar_t line[6][8][140]; static int at;
    Pet *a = &g_pets[mod_who(L, 1)], *b = &g_pets[mod_who(L, 2)]; int n = (int)lua_rawlen(L, 3);
    if (a == b || !mod_here(a) || !mod_here(b) || !idle_for_company(a) || !idle_for_company(b) || a->uq || b->uq || a->plat != b->plat || n < 1) return 0;
    pair_up(a, b, ST_TALK, 0); at = (at + 1) % 6;
    for (int i = 0; i < n && i < 8; i++) { lua_rawgeti(L, 3, i + 1); ai_u2w(lua_tostring(L, -1) ? lua_tostring(L, -1) : "", line[at][i], 140); lua_pop(L, 1); script_add(a, i & 1 ? b : a, line[at][i]); }
    lua_pushboolean(L, 1); return 1;
}
static int mc_screen(lua_State *L)
{
    double l = work_l, t = work_t, r = work_r, b = work_b;
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) { l = g_pets[i].work_l; t = g_pets[i].work_t; r = g_pets[i].work_r; b = g_pets[i].work_b; break; }
    lua_pushnumber(L, l); lua_pushnumber(L, t); lua_pushnumber(L, r); lua_pushnumber(L, b); return 4;
}
/* cw.keys(): nine game keys, which each front end with a keyboard sets in g_plat_keys (bits in this order). The rest of the keyboard only on
 * Windows, and only for a mod the user has allowed it on the Mods page ("modkeys"): held letters are also what somebody types elsewhere. */
static unsigned (*g_plat_keys)(void);
static int mc_keys(lua_State *L)
{
    static const char *const K[] = { "left", "right", "up", "down", "w", "a", "s", "d", "space" }, *const BIG[] = { "LEFT", "RIGHT", "UP", "DOWN", "W", "A", "S", "D", "SPACE" };
    unsigned b = g_plat_keys ? g_plat_keys() : 0; lua_createtable(L, 0, 12);
    for (int i = 0; i < 9; i++) { lua_pushboolean(L, (b >> i) & 1); lua_setfield(L, -2, K[i]); if ((b >> i) & 1) { lua_pushboolean(L, 1); lua_setfield(L, -2, BIG[i]); } }
    if (g_mod_cur) g_mod_cur->keyed = 1;
#ifdef _WIN32
    if (!g_mod_cur || !g_mod_cur->keys) return 1;
    for (int i = 0; i < 26; i++) if (GetAsyncKeyState('A' + i) & 0x8000) { char n[2] = { (char)('A' + i), 0 }; lua_pushboolean(L, 1); lua_setfield(L, -2, n); }
    static const struct { const char *name; int vk; } E[] = { { "SHIFT", VK_SHIFT }, { "ENTER", VK_RETURN }, { "ESC", VK_ESCAPE }, { "CTRL", VK_CONTROL }, { "TAB", VK_TAB } };
    for (int i = 0; i < 5; i++) if (GetAsyncKeyState(E[i].vk) & 0x8000) { lua_pushboolean(L, 1); lua_setfield(L, -2, E[i].name); }
#endif
    return 1;
}
static int mc_mouse(lua_State *L) { int x, y; pointer_pos(&x, &y); lua_pushinteger(L, x); lua_pushinteger(L, y); return 2; }
static int mc_channels(lua_State *L)                                /* how many sounds can play at once */
{
#ifdef _WIN32
    lua_pushinteger(L, 32);                                         /* main.c: MIX_VOICES */
#elif defined __ANDROID__
    lua_pushinteger(L, 6);                                          /* Overlay.java: setMaxStreams */
#else
    lua_pushinteger(L, MOD_SOUNDS);                                 /* each by itself */
#endif
    return 1;
}
static int mc_windows(lua_State *L)                                 /* where they can stand: places only, never what the windows are */
{
    lua_newtable(L);
    for (int i = 0, n = 0; i < g_nplats; i++) if (!g_plats[i].bot) { lua_createtable(L, 0, 3); lua_pushinteger(L, g_plats[i].x0); lua_setfield(L, -2, "left"); lua_pushinteger(L, g_plats[i].x1); lua_setfield(L, -2, "right"); lua_pushinteger(L, g_plats[i].y); lua_setfield(L, -2, "y"); lua_rawseti(L, -2, ++n); }
    return 1;
}
/* (number or 0 for a new one, x, y, width, height): its number, or nothing when all are taken. (number): gone */
static int mc_platform(lua_State *L)
{
    int i = (int)luaL_checkinteger(L, 1) - 1;
    if (lua_gettop(L) == 1) { if (i >= 0 && i < MPLATS && g_mplat[i].m == g_mod_cur) { g_mplat[i].m = NULL; int n = 0; for (int k = 0; k < g_nplats; k++) if (g_plats[k].win != MPLAT_WIN(i)) g_plats[n++] = g_plats[k]; g_nplats = n; } return 0; }
    double a = fmod(luaL_optnumber(L, 6, 0), 360); a = a != a ? 0 : a > 180 ? a - 360 : a < -180 ? a + 360 : a; a = clampd(a, -80, 80) * M_PI / 180;
    int x = (int)mod_num(L, 2, -1e5, 1e5), y = (int)mod_num(L, 3, -1e5, 1e5), w = (int)mod_num(L, 4, 20, 1e4), h = (int)mod_num(L, 5, 4, 2000);
    int made = i < 0; if (made) for (i = 0; i < MPLATS && g_mplat[i].m; i++) {}
    if (i >= MPLATS || (!made && g_mplat[i].m != g_mod_cur)) return 0;
    g_mplat[i].m = g_mod_cur; g_mplat[i].x = x; g_mplat[i].y = y; g_mplat[i].w = w; g_mplat[i].h = h;
    int flip = !made && (g_mplat[i].a != 0) != (a != 0); g_mplat[i].a = a;
    if (flip) { int n = 0; for (int k = 0; k < g_nplats; k++) if (g_plats[k].win != MPLAT_WIN(i)) g_plats[n++] = g_plats[k]; g_nplats = n; made = 1; }     /* level <-> tilted */
    if (made) mplat_seg(i); else for (int k = 0; k < g_nplats; k++) if (g_plats[k].win == MPLAT_WIN(i)) { g_plats[k].x0 = g_plats[k].wl = x; g_plats[k].x1 = x + w; g_plats[k].y = g_plats[k].wt = y; }
    lua_pushinteger(L, i + 1); return 1;
}
static int mc_standing(lua_State *L) { Pet *p = &g_pets[mod_who(L, 1)]; int i = mod_here(p) && p->plat ? mplat_no(p->plat) : -1; if (i < 0) return 0; lua_pushinteger(L, i + 1); return 1; }
static int mc_parts(lua_State *L)                                   /* (pet) where the parts of him are: x, y of each joint (2 for a one-piece body) */
{
    Pet *p = &g_pets[mod_who(L, 1)]; if (!mod_here(p)) return 0;
    float pts[11][2]; int n = world_pts(p, pts) ? 2 : 11;
    for (int i = 0; i < n; i++) { lua_pushnumber(L, pts[i][0]); lua_pushnumber(L, pts[i][1]); }
    return n * 2;
}
static int mc_clock(lua_State *L) { time_t t = time(NULL); struct tm *q = localtime(&t); if (!q) return 0; int v[7] = { q->tm_year + 1900, q->tm_mon + 1, q->tm_mday, q->tm_hour, q->tm_min, q->tm_sec, q->tm_wday + 1 }; for (int i = 0; i < 7; i++) lua_pushinteger(L, v[i]); return 7; }
static int mc_named(lua_State *L) { mod_cut(g_mod_cur->name, sizeof g_mod_cur->name, luaL_checkstring(L, 1)); return 0; }     /* what notifications call it */
static int mc_log(lua_State *L) { mod_logs(g_mod_cur->id, luaL_checkstring(L, 1)); return 0; }
static int mc_json(lua_State *L)                                    /* a string as JSON, whatever is in it */
{
    wchar_t w[400]; ai_u2w(luaL_checkstring(L, 1), w, 400); UiStr u = { NULL, 0, 0 }; ui_wstr(&u, w); lua_pushstring(L, u.s); free(u.s); return 1;
}
static void mod_physics(void)
{
    settings_apply();
    if (g_mod_phys[0] >= 0) { g_gscale = g_mod_phys[0]; g_world.g = G_PS * g_gscale; g_world.air_lin = g_gscale > 0 ? 0.05 : 0.004; g_world.air_ang = g_gscale > 0 ? 0.30 : 0.03; }
    if (g_mod_phys[1] >= 0) { g_bounce = g_mod_phys[1]; g_world.e = 0.42 * g_bounce > 0.95 ? 0.95 : 0.42 * g_bounce; }
    if (g_mod_phys[2] >= 0) g_tscale = g_mod_phys[2];
}
static int mc_world(lua_State *L)
{
    const char *k = luaL_checkstring(L, 1); int i = k[0] == 'g' ? 0 : k[0] == 'b' ? 1 : 2; static const double lo[3] = { 0, 0, 0.05 }, hi[3] = { 5, 2.4, 1 };
    if (lua_isnone(L, 2)) { lua_pushnumber(L, i == 0 ? g_gscale : i == 1 ? g_bounce : g_tscale); return 1; }
    g_mod_phys[i] = lua_toboolean(L, 2) ? mod_num(L, 2, lo[i], hi[i]) : -1; mod_physics(); return 0;
}
static int mc_notify(lua_State *L)
{
    const char *a = luaL_checkstring(L, 1), *b = luaL_checkstring(L, 2); char t[120], x[300];
    if (g_mod_cur->noted && g_tick - g_mod_cur->noted < (unsigned)(60 * TPS)) return 0;       /* one a minute */
    g_mod_cur->noted = g_tick ? g_tick : 1; snprintf(t, sizeof t, "%.110s", a); snprintf(x, sizeof x, "%.200s (%s)", b, g_mod_cur->id);
#ifndef __ANDROID__
    plat_notify(t, x); lua_pushboolean(L, 1); return 1;
#else
    return 0;                                                       /* (the only notice there is about updates) */
#endif
}
static int mc_want(lua_State *L) { g_mod_cur->wants |= luaL_checkstring(L, 1)[0] == 's' ? 1u : 2u; g_mod_wants |= (int)g_mod_cur->wants; return 0; }
static int mc_menu(lua_State *L)                                    /* (nil, label) new: its number; (number, label, checked) change; (number) remove */
{
    int id = lua_isnoneornil(L, 1) ? 0 : (int)luaL_checkinteger(L, 1), at = -1;
    for (int i = 0; i < 48; i++) if (id ? g_mmenu[i].m == g_mod_cur && g_mmenu[i].id == id : !g_mmenu[i].m) { at = i; break; }
    if (at < 0) return 0;
    if (id && lua_isnoneornil(L, 2)) { g_mmenu[at].m = NULL; return 0; }
    if (!id) { g_mmenu[at].m = g_mod_cur; g_mmenu[at].id = ++g_mmenu_id; }
    ai_u2w(luaL_checkstring(L, 2), g_mmenu[at].t, 60); g_mmenu[at].on = lua_toboolean(L, 3);
    g_mmenu[at].grp[0] = 0; if (!lua_isnoneornil(L, 4)) ai_u2w(luaL_checkstring(L, 4), g_mmenu[at].grp, 36);
    g_mmenu[at].only = lua_isnoneornil(L, 5) ? 0 : mod_who(L, 5) + 1;
    lua_pushinteger(L, g_mmenu[at].id); return 1;
}
static int mc_tool(lua_State *L)
{
    const char *n = luaL_checkstring(L, 1), *a = luaL_checkstring(L, 2);
    if (!mod_plain(n) || strchr(n, ' ') || strlen(n) > 30) return 0;
    for (int i = 0; i < 16; i++) if (!g_mtool[i].m) {
        g_mtool[i].m = g_mod_cur; snprintf(g_mtool[i].name, sizeof g_mtool[i].name, "%s", n);
        int k = 0; for (; *a && k < 190; a++) if ((unsigned char)*a >= 32 && *a != '"' && *a != '\\') g_mtool[i].about[k++] = *a;
        while (k > 0 && ((unsigned char)g_mtool[i].about[k - 1] & 0xC0) == 0x80 && *a) k--;
        if (k > 0 && *a && (unsigned char)g_mtool[i].about[k - 1] >= 0xC0) k--;
        g_mtool[i].about[k] = 0; lua_pushboolean(L, 1); return 1;
    }
    return 0;
}
static int mod_data(Mod *m, char *p, int cap)
{
    char d[640], n[100]; if (!mod_root(d, sizeof d, "data")) return 0;
    mod_mkdir(d); snprintf(n, sizeof n, "data/%s.txt", m->id); return mod_root(p, cap, n);
}
static int mc_save(lua_State *L)
{
    size_t n; const char *s = luaL_checklstring(L, 1, &n); char p[640];
    if (n > 65536) return luaL_error(L, "cw.store is too big (64 KB at most)");
    if (!mod_data(g_mod_cur, p, sizeof p)) return 0;
    lua_pushboolean(L, mod_write(p, s, n)); return 1;
}
static char *mod_res(Mod *m, const char *rel, size_t most, size_t *n)      /* a file of a mod folder or zip */
{
    char p[900]; if (!m->dir || !mod_rel(rel)) return NULL;
    if (m->dir == 2) return m->zip ? zip_file(m->zip, m->zipn, m->home, rel, most, n) : NULL;
    snprintf(p, sizeof p, "%s", m->path); char *cut = strrchr(p, '/'); if (!cut) return NULL;
    snprintf(cut + 1, sizeof p - (size_t)(cut + 1 - p), "%s", rel); return mod_readn(p, most, n);
}
static int mod_pushtext(lua_State *L, char *s, size_t n) { if (!s) return 0; if (g_mod_cur->mem + n * 2 + 4096 < MOD_MEM) lua_pushlstring(L, s, n); else lua_pushnil(L); free(s); return 1; }
static int mc_saved(lua_State *L) { char p[640]; size_t n = 0; char *s = mod_data(g_mod_cur, p, sizeof p) ? mod_read(p, &n) : NULL; return mod_pushtext(L, s, n); }
static int mc_file(lua_State *L) { size_t n = 0; char *s = mod_res(g_mod_cur, luaL_checkstring(L, 1), MOD_FILE, &n); return mod_pushtext(L, s, n); }
/* a mod may have many more pictures than fit into memory: those nobody has drawn for two seconds make room, and come back when they are needed.
 * If everything is needed at once, the next one comes in half its size, or a quarter */
static size_t img_mem(const ModImg *g, int lo) { return ((size_t)(g->w >> lo) * (size_t)(g->h >> lo)) * 6; }
static size_t g_img_most = MOD_IMG_MEM;
static int img_room(Mod *m, size_t need)
{
    while (m->imgmem + need > g_img_most) {
        ModImg *o = NULL; for (int i = 0; i < m->nimg; i++) { ModImg *q = m->img[i]; if (q->n && g_tick - q->used > 2u * TPS && (!o || g_tick - q->used > g_tick - o->used)) o = q; }
        if (!o) return 0;
        m->imgmem -= img_mem(o, o->lo); img_free(o);
    }
    return 1;
}
static void img_put(Mod *m, ModImg *g, uint32_t *px)
{
    int lo = 0; g->px[0] = px; g->n = 1; img_halves(g);
    while (!img_room(m, img_mem(g, lo)) && lo < 2 && lo + 1 < g->n) lo++;
    for (int i = 0; i < lo; i++) { free(g->px[i]); g->px[i] = NULL; }
    g->lo = lo; g->used = g->tried = g_tick; m->imgmem += img_mem(g, lo);
}
static const ModImg *img_need(Mod *m, ModImg *g)
{
    g->used = g_tick;
    if (g->n && g->lo && !g->bad && g_tick - g->tried > TPS) { g->tried = g_tick; if (img_room(m, img_mem(g, 0))) { m->imgmem -= img_mem(g, g->lo); img_free(g); } }      /* a small one: is there room for the big one by now? */
    if (g->n || g->bad) return g;
    size_t n; int w = 0, h = 0; const char *why; char *d = mod_res(m, g->name, 8u << 20, &n); uint32_t *px = d ? png_read((unsigned char *)d, n, &w, &h, &why) : NULL; free(d);
    if (px && (w != g->w || h != g->h)) { free(px); px = NULL; }
    if (px) img_put(m, g, px); else g->bad = 1;                  /* (somebody changed the folder meanwhile) */
    return g;
}
static int mc_image(lua_State *L)                                   /* a picture: its number, width and height */
{
    const char *f = luaL_checkstring(L, 1), *why = NULL; Mod *m = g_mod_cur; int i, w, h;
    if (!m->dir) return luaL_error(L, "pictures need a mod that is a folder or a zip, with main.lua and the pictures in it");
    for (i = 0; i < m->nimg && !same_name(m->img[i]->name, f); i++) { }
    if (i == m->nimg) {
        if (i == MOD_IMGS) return luaL_error(L, "too many pictures (%d at most)", MOD_IMGS);
        size_t n; char *d = mod_res(m, f, 8u << 20, &n); if (!d) return luaL_error(L, "there is no \"%s\" in this mod", f);
        uint32_t *px = png_read((unsigned char *)d, n, &w, &h, &why); free(d); if (!px) return luaL_error(L, "%s %s", f, why);
        ModImg *g = (ModImg *)calloc(1, sizeof *g); if (!g) { free(px); return luaL_error(L, "out of memory"); }
        cw_lua_fuel -= w * h / 20000; g->w = w; g->h = h; snprintf(g->name, sizeof g->name, "%s", f); img_put(m, g, px); m->img[m->nimg++] = g;
    }
    lua_pushinteger(L, i + 1); lua_pushinteger(L, m->img[i]->w); lua_pushinteger(L, m->img[i]->h); return 3;
}
/* drawing: in the pet's own units (he is about 100 high), x to where he looks, y up from the floor */
static void mod_paint(lua_State *L, double area) { if (!g_mod_pic) luaL_error(L, "drawing only works inside draw = function(g, t, pet)"); cw_lua_fuel -= 1 + (int)(area / 2000); if (cw_lua_fuel < 0) luaL_error(L, "took too long"); }
/* g.alpha: what is drawn after it is laid over what was there at this strength */
static unsigned g_paint_no, g_alpha_for; static float g_alpha = 1;
static int mc_alpha(lua_State *L) { g_alpha = (float)mod_num(L, 1, 0, 1); g_alpha_for = g_paint_no; return 0; }
static int faded(lua_State *L, lua_CFunction draw)
{
    if (!g_mod_pic || g_alpha_for != g_paint_no || g_alpha >= 0.999f) return draw(L);
    size_t n = (size_t)g_mod_pic->w * g_mod_pic->h; cw_lua_fuel -= (int)(n / 20000);
    uint32_t *was = (uint32_t *)lua_newuserdata(L, n * 4), *px = g_mod_pic->px; memcpy(was, px, n * 4); lua_insert(L, 1);        /* (Lua frees it, after an error too) */
    lua_pushvalue(L, 1); lua_setfield(L, LUA_REGISTRYINDEX, "cw_under"); lua_remove(L, 1);
    int r = draw(L); unsigned a = (unsigned)(g_alpha * 256);
    for (size_t i = 0; i < n; i++) if (px[i] != was[i]) {
        uint32_t o = 0; for (int s = 0; s < 32; s += 8) o |= ((((was[i] >> s) & 255) * (256 - a) + ((px[i] >> s) & 255) * a) >> 8) << s;
        px[i] = o;
    }
    return r;
}
static int mc_draw(lua_State *L)
{
    int k = (int)luaL_checkinteger(L, 1); double a = mod_num(L, 2, -500, 500), b = mod_num(L, 3, -500, 500), c = mod_num(L, 4, -500, 500), d = mod_num(L, 5, -500, 500), r = mod_num(L, 6, 0, 200);
    uint32_t col = 0xff000000u | (uint32_t)(luaL_checkinteger(L, 7) & 0xffffff);
    mod_paint(L, k < 3 ? (fabs(a - c) + 2 * r) * (fabs(b - d) + 2 * r) : fabs(c * d)); double s = g_mod_pic->s; r = r < 0.3 / s ? 0.3 / s : r;
    if (k == 1) pic_line(g_mod_pic, a, b, c, d, r, col); else if (k == 2) pic_blob(g_mod_pic, a, b, c, d, r, col);
    else if (c > 0 && d > 0) { if (k == 3) pic_box(g_mod_pic, a, b, c, d, col); else pic_fill(g_mod_pic, a, b, c, d, col); }
    return 0;
}
static int mc_text(lua_State *L)
{
    double x = mod_num(L, 1, -500, 500), y = mod_num(L, 2, -500, 500), z = mod_num(L, 4, 0.5, 20); const char *t = luaL_checkstring(L, 3); char u[64]; int n = 0;
    for (; *t && n < 60; t++) u[n++] = (char)(*t >= 'a' && *t <= 'z' ? *t - 32 : *t); u[n] = 0;
    mod_paint(L, n * z * z * 20); pic_text(g_mod_pic, x, y, u, z, 0xff000000u | (uint32_t)(luaL_checkinteger(L, 5) & 0xffffff)); return 0;
}
static int mc_pixels(lua_State *L)                                  /* one row of a sprite: (x of the middle, y, letters, colours, size) */
{
    double x = mod_num(L, 1, -500, 500), y = mod_num(L, 2, -500, 500), z = mod_num(L, 5, 0.3, 40); size_t n; const char *t = luaL_checklstring(L, 3, &n); luaL_checktype(L, 4, LUA_TTABLE);
    if (n > 200) n = 200;
    mod_paint(L, (double)n * z * z);
    for (size_t i = 0; i < n; i++) { if (t[i] == ' ' || t[i] == '.') continue; lua_pushlstring(L, t + i, 1); lua_rawget(L, 4); if (lua_isnumber(L, -1)) pic_fill(g_mod_pic, x + ((double)i - (double)n / 2) * z, y, z, z, 0xff000000u | (uint32_t)(lua_tointeger(L, -1) & 0xffffff)); lua_pop(L, 1); }
    return 0;
}
static int mod_cells(lua_State *L, int i, int *img, int *cols, int *rows, int *cell)      /* number of the picture, columns, rows, which one */
{
    *img = (int)luaL_checkinteger(L, i) - 1; *cols = (int)mod_num(L, i + 1, 1, 64); *rows = (int)mod_num(L, i + 2, 1, 64); int k = (int)mod_num(L, i + 3, -1e9, 1e9), n = *cols * *rows;
    if (*img < 0 || *img >= g_mod_cur->nimg) return luaL_error(L, "that is not a picture of this mod");
    *cell = (k % n + n) % n; return 1;
}
static int mc_picture(lua_State *L)                                 /* (picture, columns, rows, cell, x, y, w, h, angle, flip, alpha) */
{
    int g, c, r, k; mod_cells(L, 1, &g, &c, &r, &k); double w = mod_num(L, 7, 0, 600), h = mod_num(L, 8, 0, 600);
    mod_paint(L, (w + 4) * (h + 4)); pic_image(g_mod_pic, img_need(g_mod_cur, g_mod_cur->img[g]), c, r, k, mod_num(L, 5, -500, 500), mod_num(L, 6, -500, 500), w, h, mod_num(L, 9, -1e6, 1e6), lua_toboolean(L, 10), mod_num(L, 11, 0, 1)); return 0;
}
static int mc_attach(lua_State *L)                                  /* (pet, place or 0 for a free one, then as above, where) -> place; (pet, place) takes it off */
{
    int who = (int)luaL_checkinteger(L, 1), k = (int)luaL_checkinteger(L, 2) - 1, g, c, r, i; if (who < 0 || who >= WHO_COUNT || k >= 6) return 0;
    if (lua_gettop(L) < 3) { if (k >= 0 && g_mworn[who][k].m == g_mod_cur) mod_unwear(who, k); return 0; }
    static const char *const AT[] = { "body", "head", "hand", NULL }; int at = luaL_checkoption(L, 14, "body", AT); mod_cells(L, 3, &g, &c, &r, &i);
    if (k < 0) { for (k = 0; k < 6 && g_mworn[who][k].m; k++) { } if (k == 6) return 0; } else if (g_mworn[who][k].m != g_mod_cur) return 0;
    g_mworn[who][k].img = g; g_mworn[who][k].cols = c; g_mworn[who][k].rows = r; g_mworn[who][k].cell = i; g_mworn[who][k].at = at;
    g_mworn[who][k].x = mod_num(L, 7, -300, 300); g_mworn[who][k].y = mod_num(L, 8, -300, 300); g_mworn[who][k].w = mod_num(L, 9, 0, 400); g_mworn[who][k].h = mod_num(L, 10, 0, 400);
    g_mworn[who][k].deg = mod_num(L, 11, -1e6, 1e6); g_mworn[who][k].flip = lua_toboolean(L, 12); g_mworn[who][k].alpha = mod_num(L, 13, 0, 1); g_mworn[who][k].m = g_mod_cur; g_pets[who].gen++;
    lua_pushinteger(L, k + 1); return 1;
}
static int mod_wears(Pet *p) { for (int k = 0; k < 6; k++) if (g_mworn[p->who][k].m) return 1; return 0; }
static void mod_worn(Pet *p, Pic *c, int fr)
{
    for (int k = 0; k < 6; k++) { Mod *m = g_mworn[p->who][k].m; if (!m) continue; int at = g_mworn[p->who][k].at; double x = at == 1 ? uq_headx(p, fr) : at == 2 ? uq_hx(p, fr) : 0, y = at == 1 ? uq_heady(p, fr) : at == 2 ? uq_hy(p, fr) : 0;
        double wx = g_mworn[p->who][k].x, wy = g_mworn[p->who][k].y, tip = at == 1 ? uq_headtip(p, fr) : 0, tc = cos(tip * M_PI / 180), ts = sin(tip * M_PI / 180);       /* a nodding head takes it along */
        pic_image(c, img_need(m, m->img[g_mworn[p->who][k].img]), g_mworn[p->who][k].cols, g_mworn[p->who][k].rows, g_mworn[p->who][k].cell, x + wx * tc + wy * ts, y - wx * ts + wy * tc, g_mworn[p->who][k].w, g_mworn[p->who][k].h, g_mworn[p->who][k].deg - tip, g_mworn[p->who][k].flip, g_mworn[p->who][k].alpha); }
}
static void mod_worn_on(Pet *p, uint32_t *buf, int fr) { Pic c = { buf, p->fw + p->pad[0] + p->pad[2], p->fh + p->pad[1] + p->pad[3], p->s, p->fw * 0.5 + p->pad[0], CV_GROUND * p->s + p->pad[1], p->facing }; mod_worn(p, &c, fr); }
/* ---- things of their own in the air: a mod moves them (mods.lua), this only shows them */
/* "behind": the pets stand in front of this one (windows stack, so they come up over it, and the other things over them) */
#ifdef __ANDROID__
static void plat_ghost_under(Pet *w);
static void thing_under(int k) { plat_ghost_under(&g_thing[k].w); }
#else
static void thing_under(int k)
{
    (void)k; for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) plat_ghost_top(&g_pets[i]);
    for (int i = 0; i < MOD_THINGS; i++) if (g_thing[i].m && !g_thing[i].behind) plat_ghost_top(&g_thing[i].w);
}
#endif
static void ghost_open(Pet *w, int k) { memset(w, 0, sizeof *w); w->who = GHOST0 + k; w->alpha = 255; plat_pet_create(w); }
static void thing_gone(int k) { if (!g_thing[k].m) return; plat_pet_destroy(&g_thing[k].w); free(g_thing[k].px); memset(&g_thing[k], 0, sizeof g_thing[k]); }
/* the user clicked on one of them (front ends). b: 1 left, 2 right. 1 = that was one */
static int thing_tapped(int who) { return who >= GHOST0 && who < GHOST0 + MOD_THINGS && g_thing[who - GHOST0].m && g_thing[who - GHOST0].tap; }
static int thing_click(int who, int x, int y, int b)
{
    if (!thing_tapped(who)) return 0;
    if (b == 1 && g_thing[who - GHOST0].drag && !g_thing_hold.on) { int k = who - GHOST0; g_thing_hold.on = 1; g_thing_hold.k = k; g_thing_hold.x0 = g_thing_hold.x = g_thing_hold.lx = x; g_thing_hold.y0 = g_thing_hold.y = g_thing_hold.ly = y; g_thing_hold.moved = 0; g_thing_hold.dx = g_thing[k].x + g_thing[k].n * 0.5 - x; g_thing_hold.dy = g_thing[k].y + g_thing[k].n * 0.5 - y; return 1; }      /* a click or a drag: that shows (things_held) */
    if (g_thing_nclicks < 16) { g_thing_clicks[g_thing_nclicks].k = who - GHOST0; g_thing_clicks[g_thing_nclicks].x = x; g_thing_clicks[g_thing_nclicks].y = y; g_thing_clicks[g_thing_nclicks++].b = b; }
    return 1;
}
static int thing_drags(int who) { return thing_tapped(who) && g_thing[who - GHOST0].drag; }
/* every tick: the held one goes where the pointer goes. The mod hears of it: 1 picked up, 2 moved, 3 let go */
static void things_held(void)
{
    if (!g_thing_hold.on) return; int k = g_thing_hold.k, x, y, down = plat_button(); Mod *m = g_thing[k].m; if (!m || !thing_drags(GHOST0 + k)) { g_thing_hold.on = 0; return; }
    if (down) { pointer_pos(&x, &y); if (x > -50000) { g_thing_hold.x = x; g_thing_hold.y = y; } }
    int what = 0; if (!g_thing_hold.moved && abs(g_thing_hold.x - g_thing_hold.x0) + abs(g_thing_hold.y - g_thing_hold.y0) > 6) { g_thing_hold.moved = 1; what = 1; if (!g_thing[k].behind) plat_ghost_top(&g_thing[k].w); }
    else if (down && g_thing_hold.moved && (g_thing_hold.x != g_thing_hold.lx || g_thing_hold.y != g_thing_hold.ly)) what = 2;
    g_thing_hold.lx = g_thing_hold.x; g_thing_hold.ly = g_thing_hold.y; if (!down) g_thing_hold.on = 0;
    for (int i = 0; i < 2; i++, what = !down && g_thing_hold.moved && i == 1 ? 3 : 0) if (what && g_thing[k].m == m && mod_begin(m, "dragged")) {
        lua_pushinteger(m->L, k + 1); lua_pushinteger(m->L, what); lua_pushnumber(m->L, g_thing_hold.x + g_thing_hold.dx); lua_pushnumber(m->L, g_thing_hold.y + g_thing_hold.dy); mod_run(m, 4, 0, MOD_FUEL); }
    if (!down && !g_thing_hold.moved && g_thing_nclicks < 16) { g_thing_clicks[g_thing_nclicks].k = k; g_thing_clicks[g_thing_nclicks].x = g_thing_hold.x0; g_thing_clicks[g_thing_nclicks].y = g_thing_hold.y0; g_thing_clicks[g_thing_nclicks++].b = 1; }
}
/* (pet, question) a text box above him; the answer comes back through H.typed. false: not now */
static int mc_input(lua_State *L)
{
    int who = mod_who(L, 1); const char *q = luaL_checkstring(L, 2); Pet *p = &g_pets[who]; Mod *m = g_mod_cur;
    if (!m || g_ask.m || g_tick < g_ask.next || !mod_here(p) || p->dead || p->dragging || g_ai.writing || ai_busy()) return 0;
    snprintf(g_ask.t, sizeof g_ask.t, "%.60s: %.90s", m->name[0] ? m->name : m->id, q); for (char *c = g_ask.t; *c; c++) if ((unsigned char)*c < 32) *c = ' ';
    for (int n = (int)strlen(g_ask.t); n && ((unsigned char)g_ask.t[n - 1] & 0xC0) == 0x80 && n < 160; ) { int b = n - 1; while (b > 0 && ((unsigned char)g_ask.t[b] & 0xC0) == 0x80) b--; int c = (unsigned char)g_ask.t[b], need = c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 1; if (n - b < need) g_ask.t[b] = 0; break; }
    if (on_ground(p) && !p->rb_on && !p->uq) { end_inter(p); set_state(p, ST_STAND, 200); }
    g_ask.m = m; g_ask.who = who; g_ai.writing = who + 1; g_ai.tip_who = 0; g_all.on = 0; plat_ai_talk(p); lua_pushboolean(L, 1); return 1;
}
static const char *mod_hint(void) { return g_ask.m ? g_ask.t : NULL; }
static int mod_typed(int who, const char *text)                     /* what was written; "": closed */
{
    Mod *m = g_ask.m; if (!m) return 0; g_ask.m = NULL; g_ask.next = g_tick + (unsigned)TPS; if (mod_begin(m, "typed")) { lua_pushinteger(m->L, who); if (text[strspn(text, " \n\t")]) lua_pushstring(m->L, text); else lua_pushnil(m->L); mod_run(m, 2, 0, MOD_FUEL); } return 1;
}
static int mc_tap(lua_State *L)                                     /* (number, on[, drag]) it wants to be clicked, or dragged */
{
    int k = (int)luaL_checkinteger(L, 1) - 1, on = lua_toboolean(L, 2); if (k < 0 || k >= MOD_THINGS || g_thing[k].m != g_mod_cur) return 0; g_thing[k].drag = lua_toboolean(L, 3);
    if (g_thing[k].tap != on) { g_thing[k].tap = on; plat_ghost_touch(&g_thing[k].w, on); }
    return 0;
}
static int mc_thing(lua_State *L)                                   /* (reach, size) a new one: its number; (number) gone; (number, x, y, side, alpha[, draw]) here it is */
{
    if (lua_gettop(L) == 2 || lua_gettop(L) == 3) {
        double r = mod_num(L, 1, 4, 320), s = mod_num(L, 2, 0.2, 6); int n = (int)ceil(2 * r * s); if (n > 1400) n = 1400;
        for (int k = 0; k < MOD_THINGS; k++) if (!g_thing[k].m) {
            if (!(g_thing[k].px = (uint32_t *)malloc((size_t)n * n * 4))) return 0;
            ghost_open(&g_thing[k].w, k); g_thing[k].m = g_mod_cur; g_thing[k].n = n; g_thing[k].s = s; g_thing[k].behind = lua_toboolean(L, 3); lua_pushinteger(L, k + 1); return 1;
        }
        return 0;
    }
    int k = (int)luaL_checkinteger(L, 1) - 1; if (k < 0 || k >= MOD_THINGS || g_thing[k].m != g_mod_cur) return 0;
    if (lua_gettop(L) == 1) { thing_gone(k); return 0; }
    int n = g_thing[k].n, x = (int)lround(mod_num(L, 2, -1e5, 1e5) - n * 0.5) + g_shake_x, y = (int)lround(mod_num(L, 3, -1e5, 1e5) - n * 0.5) + g_shake_y, a = (int)(mod_num(L, 5, 0, 1) * 255); g_thing[k].w.alpha = a;
    double turn = lua_gettop(L) > 6 ? mod_num(L, 7, -1e6, 1e6) * M_PI / 180 : 0;
    g_thing[k].x = x; g_thing[k].y = y; g_thing[k].who = lua_gettop(L) > 7 && lua_isinteger(L, 8) ? mod_who(L, 8) + 1 : 0; if (g_thing[k].who) { double t; mod_hand(&g_pets[g_thing[k].who - 1], &g_thing[k].hx, &g_thing[k].hy, &t); }
    if (lua_isnoneornil(L, 6)) { plat_move(&g_thing[k].w, x, y); return 0; }
    memset(g_thing[k].px, 0, (size_t)n * n * 4); cw_lua_fuel -= n * n / 40000;
    Pic c = { g_thing[k].px, n, n, g_thing[k].s, n * 0.5, n * 0.5, mod_num(L, 4, -1, 1) < 0 ? -1 : 1 }, *was = g_mod_pic; Pet *wasp = g_mod_picp;
    g_mod_pic = &c; g_paint_no++; g_mod_picp = NULL; g_mod_sync++; lua_settop(L, 6); int bad = lua_pcall(L, 0, 0, 0); g_mod_sync--; g_mod_pic = was; g_mod_picp = wasp;
    if (bad) return lua_error(L);
    if (g_thing[k].m && fabs(turn) > 1e-3) {             /* all of it turned about the middle, counter-clockwise (the other way round when he looks left) */
        uint32_t *o = (uint32_t *)calloc((size_t)n * n, 4); if (o) { Xf r = { cos(turn * c.dir), -sin(turn * c.dir), 0, 0 }; double m = n * 0.5; r.x = m - (r.c * m - r.s * m); r.y = m - (r.s * m + r.c * m); xf_draw(o, n, n, g_thing[k].px, r, 0, 0, 0, 0, -1e9, 1e9); free(g_thing[k].px); g_thing[k].px = o; cw_lua_fuel -= n * n / 10000; }
    }
    if (g_thing[k].m) plat_present(&g_thing[k].w, g_thing[k].px, n, n, x, y, a);
    if (g_thing[k].m && g_thing[k].behind && !g_thing[k].under) { g_thing[k].under = 1; thing_under(k); }
    return 0;
}
static void twin_close(int k) { if (g_twin[k].who) { plat_pet_destroy(&g_twin[k].w); g_twin[k].who = 0; } }
static void twin_present(Pet *p)
{
    int k, free_ = -1, w = p->work_r - p->work_l, on = p->alive && g_wrap[p->who] && soaring(p) && p->pv_valid && w > 0; for (k = 0; k < 4 && g_twin[k].who != p->who + 1; k++) if (!g_twin[k].who && free_ < 0) free_ = k;
    double mid = p->pv_x + p->pv_w * 0.5, half = p->pv_w * 0.5 + 60; int side = !on ? 0 : mid - half < p->work_l ? 1 : mid + half > p->work_r ? -1 : 0;
    if (!side) { if (k < 4) twin_close(k); present(p); return; }
    if (k == 4) { if (free_ < 0) { present(p); return; } k = free_; ghost_open(&g_twin[k].w, MOD_THINGS + k); g_twin[k].who = p->who + 1; p->pv_valid = 0; }
    g_twin_want = p; g_twin_bits = NULL; present(p); g_twin_want = NULL; g_twin[k].w.alpha = p->alpha;
    if (g_twin_bits) plat_present(&g_twin[k].w, g_twin_bits, p->pv_w, p->pv_h, p->pv_x + side * w, p->pv_y, p->alpha); else plat_move(&g_twin[k].w, p->pv_x + side * w, p->pv_y);
}
static void twins_tick(void) { for (int k = 0; k < 4; k++) if (g_twin[k].who) { Pet *p = &g_pets[g_twin[k].who - 1]; if (!p->alive || !g_wrap[p->who] || !soaring(p)) twin_close(k); } }
/* sounds: the ones the app has, or a .wav of the mod */
static double wav_seconds(const unsigned char *d, size_t n)        /* 0: can't tell */
{
    size_t at = 12; unsigned rate = 0;
    while (at + 8 <= n) {
        unsigned k = d[at + 4] | d[at + 5] << 8 | (unsigned)d[at + 6] << 16 | (unsigned)d[at + 7] << 24;
        if (!memcmp(d + at, "fmt ", 4) && at + 20 <= n) rate = d[at + 16] | d[at + 17] << 8 | (unsigned)d[at + 18] << 16 | (unsigned)d[at + 19] << 24;
        if (!memcmp(d + at, "data", 4)) { if (k > n - at - 8) k = (unsigned)(n - at - 8); return rate ? (double)k / rate : 0; }
        if (k > n) break; at += 8 + k + (k & 1);
    }
    return 0;
}
/* A sound at a volume, from a place in it on: a changed copy of the .wav, so every system plays it the same way (8 and 16 bit;
 * others play as they are) */
static void sound_play(int at, double from)
{
    unsigned char *d = g_msound[at].d; size_t n = g_msound[at].n, data = 0, len = 0, p = 12; unsigned rate = 0, align = 0, bits = 0, kind = 0;
    while (p + 8 <= n) {
        size_t k = d[p + 4] | d[p + 5] << 8 | (size_t)d[p + 6] << 16 | (size_t)d[p + 7] << 24;
        if (!memcmp(d + p, "fmt ", 4) && p + 24 <= n) { kind = d[p + 8] | d[p + 9] << 8; rate = d[p + 16] | d[p + 17] << 8 | (unsigned)d[p + 18] << 16 | (unsigned)d[p + 19] << 24; align = d[p + 20] | d[p + 21] << 8; bits = d[p + 22] | d[p + 23] << 8; }
        if (!memcmp(d + p, "data", 4)) { data = p + 8; len = k > n - data ? n - data : k; break; }
        if (k > n) break; p += 8 + k + (k & 1);
    }
    float v = g_msound[at].vol; unsigned char *was = g_msound[at].cut, *cut = NULL; size_t cn = 0;
    if (data && (v < 0.999f || from > 0)) {
        size_t skip = from > 0 && align ? (size_t)(from * rate) / align * align : 0;
        if (from > 0 && align) skip = (size_t)(from * rate / align) * align;          /* (rate: bytes a second) */
        if (skip >= len) return;
        size_t left = len - skip; cn = data + left; cut = (unsigned char *)malloc(cn); if (!cut) return;
        memcpy(cut, d, data); memcpy(cut + data, d + data + skip, left);
        for (int i = 0; i < 4; i++) { cut[data - 4 + i] = (unsigned char)(left >> 8 * i); cut[4 + i] = (unsigned char)((cn - 8) >> 8 * i); }
        if (kind == 1 && bits == 16) for (size_t i = data; i + 1 < cn; i += 2) { int x = (short)(cut[i] | cut[i + 1] << 8); x = (int)(x * v); cut[i] = (unsigned char)x; cut[i + 1] = (unsigned char)(x >> 8); }
        else if (kind == 1 && bits == 8) for (size_t i = data; i < cn; i++) cut[i] = (unsigned char)(128 + (int)((cut[i] - 128) * v));
    }
    plat_mod_sound(at, NULL, 0); g_msound[at].cut = cut; free(was);
    if (v > 0.001f) plat_mod_sound(at, cut ? cut : d, cut ? cn : n);
}
static int mc_volume(lua_State *L)                                  /* (name, 0 to 1): also what is playing */
{
    const char *f = luaL_checkstring(L, 1); float v = (float)mod_num(L, 2, 0, 1);
    for (int i = 0; i < MOD_SOUNDS; i++) if (g_msound[i].m == g_mod_cur && !strcmp(g_msound[i].name, f) && g_msound[i].vol != v) {
        g_msound[i].vol = v; double gone = (g_tick - g_msound[i].began) / (double)TPS;
        if (g_gun_sound && gone < wav_seconds(g_msound[i].d, g_msound[i].n)) sound_play(i, gone);
    }
    return 0;
}
static int mc_sound(lua_State *L)
{
    const char *f = luaL_checkstring(L, 1); static const char *const OWN[] = { "pistol", "machine gun", "shotgun", "knife" }; static const int GUN[] = { GUN_PISTOL, GUN_MACHINE, GUN_SHOTGUN, GUN_KNIFE };
    if (g_tick - g_msound_at > (unsigned)TPS) { g_msound_at = g_tick; g_msound_n = 0; }
    if (++g_msound_n > 12) return 0;                                /* a second */
    if (!strcmp(f, "laser")) { plat_evil_sound(1); lua_pushboolean(L, 1); return 1; }
    for (int i = 0; i < 4; i++) if (!strcmp(f, OWN[i])) { plat_shot_sound(GUN[i]); lua_pushboolean(L, 1); return 1; }
    if (!mod_ends(f, ".wav")) return luaL_error(L, "a sound is \"pistol\", \"machine gun\", \"shotgun\", \"knife\", \"laser\" or a .wav file of the mod");
    int at = -1; for (int i = 0; i < MOD_SOUNDS; i++) { if (g_msound[i].m == g_mod_cur && !strcmp(g_msound[i].name, f)) { at = i; break; } if (at < 0 && !g_msound[i].m) at = i; }
    if (at < 0) return luaL_error(L, "too many sounds (%d at most)", MOD_SOUNDS);
    if (!g_msound[at].m) {
        if (strlen(f) >= sizeof g_msound[at].name || !g_mod_cur->dir) return luaL_error(L, "sounds need a mod that is a folder or a zip, with main.lua and the .wav in it");
        size_t n; unsigned char *d = (unsigned char *)mod_res(g_mod_cur, f, 2u << 20, &n); if (!d) return luaL_error(L, "there is no \"%s\" in this mod (or it is bigger than 2 MB)", f);
        if (n < 44 || memcmp(d, "RIFF", 4) || memcmp(d + 8, "WAVE", 4)) { free(d); return luaL_error(L, "%s is not a .wav file", f); }
        g_msound[at].m = g_mod_cur; g_msound[at].d = d; g_msound[at].n = n; snprintf(g_msound[at].name, sizeof g_msound[at].name, "%s", f);
    }
    g_msound[at].vol = lua_isnoneornil(L, 2) ? 1.0f : (float)mod_num(L, 2, 0, 1); g_msound[at].began = g_tick;
    if (g_gun_sound) sound_play(at, 0);
    lua_pushboolean(L, g_gun_sound); lua_pushnumber(L, wav_seconds(g_msound[at].d, g_msound[at].n)); return 2;
}
/* sprite packs: a .clockchar of the mod as the look of a built-in character; taken back when the mod goes off */
static const Mod *g_skin_of[CW_SKINS];
static void skin_drop(int set)
{
    int at = g_skin[set] - 1; if (at < 0) return;
    g_skin[set] = 0; g_skin_of[at - CW_CUSTOM] = NULL; cw_custom_free(at);
}
static void skin_show(int set)                          /* whoever is out changes at once */
{
    free(g_fsc[set]); g_fsc[set] = NULL;
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && g_pets[i].set == set) rescale(&g_pets[i]);
}
static int mc_skin(lua_State *L)
{
    int who = (int)luaL_checkinteger(L, 1); const char *f = luaL_optstring(L, 2, NULL);
    if (who < 0 || who >= WHO_CUSTOM0) return luaL_error(L, "a sprite pack goes over a character the app has");
    int set = CHARS[who].set;
    if (!f) { if (g_skin[set] && g_skin_of[g_skin[set] - 1 - CW_CUSTOM] == g_mod_cur) { skin_drop(set); skin_show(set); } return 0; }
    if (!mod_ends(f, ".clockchar") || !g_mod_cur->dir) return luaL_error(L, "a sprite pack is a .clockchar file in a mod that is a folder or a zip");
    size_t n; unsigned char *d = (unsigned char *)mod_res(g_mod_cur, f, CW_FILE_MAX, &n); if (!d) return luaL_error(L, "there is no \"%s\" in this mod", f);
    int at = g_skin[set] - 1;
    for (int i = 0; at < 0 && i < CW_SKINS; i++) if (!g_skin_of[i]) at = CW_CUSTOM + i;
    if (at < 0) { free(d); return luaL_error(L, "too many sprite packs at once (%d at most)", CW_SKINS); }
    skin_drop(set); cw_custom_free(at);
    const char *why = cw_custom_parse(at, d, n); free(d);
    if (why) { skin_show(set); return luaL_error(L, "%s: %s", f, why); }
    g_skin[set] = (unsigned char)(at + 1); g_skin_of[at - CW_CUSTOM] = g_mod_cur; skin_show(set);
    lua_pushboolean(L, 1); return 1;
}
static const Mod *g_shake_m; static float g_shake_amp; static unsigned g_shake_until;
static int mc_shake(lua_State *L)                                   /* (pixels, seconds); (0) stops it */
{
    g_shake_amp = (float)mod_num(L, 1, 0, 40); g_shake_until = g_tick + (unsigned)(mod_num(L, 2, 0, 5) * TPS); g_shake_m = g_mod_cur;
    return 0;
}
static void shake_tick(void)
{
    if (g_shake_amp > 0 && (int)(g_shake_until - g_tick) > 0) {
        int a = (int)g_shake_amp; g_shake_x = rand() % (2 * a + 1) - a; g_shake_y = rand() % (2 * a + 1) - a;
    } else { g_shake_x = g_shake_y = 0; g_shake_amp = 0; }
}
/* characters a mod brings: (file, only look) -> name, whether it was in the list already */
static int mc_character(lua_State *L)
{
    const char *f = luaL_checkstring(L, 1); int look = lua_toboolean(L, 2);
    if (!mod_ends(f, ".clockchar") || !g_mod_cur->dir) return luaL_error(L, "a character is a .clockchar file in a mod that is a folder or a zip");
    size_t n; unsigned char *d = (unsigned char *)mod_res(g_mod_cur, f, CW_FILE_MAX, &n); if (!d) return luaL_error(L, "there is no \"%s\" in this mod", f);
    int at = -1; for (int i = CW_CUSTOM - 1; i >= 0; i--) if (!g_cust[i].used) at = i;
    int probe = CW_CUSTOM;                              /* read where nobody is: in a sprite pack's place that is free */
    while (probe < CW_CUSTOM + CW_SKINS && g_cust[probe].used) probe++;
    if (probe == CW_CUSTOM + CW_SKINS) { free(d); return luaL_error(L, "too many sprite packs are on to read a character"); }
    const char *why = cw_custom_parse(probe, d, n);
    if (why) { free(d); return luaL_error(L, "%s: %s", f, why); }
    int have = 0;
    for (int i = 0; i < WHO_COUNT; i++) if (who_exists(i) && !wcscmp(CHARS[i].name, g_cust[probe].name)) have = 1;
    UiStr u = { NULL, 0, 0 }; ai_w8(&u, g_cust[probe].name); lua_pushstring(L, u.s ? u.s : ""); free(u.s); cw_custom_free(probe);
    if (!look && !have) {
        if (at < 0) { free(d); return luaL_error(L, "there is no free place for another character"); }
        why = cw_custom_set(at, d, n); if (why) { free(d); return luaL_error(L, "%s", why); }
    }
    free(d); lua_pushboolean(L, have); return 2;
}
static int mc_quiet(lua_State *L)                                   /* the mod's own sounds stop: one, or all of them */
{
    const char *f = luaL_optstring(L, 1, NULL);
    for (int i = 0; i < MOD_SOUNDS; i++) if (g_msound[i].m == g_mod_cur && (!f || !strcmp(g_msound[i].name, f))) plat_mod_sound(i, NULL, 0);
    return 0;
}
static int mc_size(lua_State *L) { double s = 1; for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) { s = g_pets[i].s; break; } lua_pushnumber(L, s); return 1; }
static int mc_body(lua_State *L)
{
    Pet *p = g_mod_picp; if (!p) return 0;
    lua_pushnumber(L, uq_hx(p, p->frame)); lua_pushnumber(L, uq_hy(p, p->frame)); lua_pushnumber(L, uq_headx(p, p->frame)); lua_pushnumber(L, uq_heady(p, p->frame)); lua_pushnumber(L, uq_headr(p)); return 5;
}
#undef K
static int mod_setmeta(lua_State *L)                                /* setmetatable without __gc: nothing of a mod runs when it is being closed */
{
    luaL_argexpected(L, lua_isnil(L, 2) || lua_istable(L, 2), 2, "nil or table");
    if (lua_istable(L, 2)) { lua_pushstring(L, "__gc"); lua_rawget(L, 2); if (!lua_isnil(L, -1)) return luaL_error(L, "__gc is not available to mods"); lua_pop(L, 1); }
    luaL_checktype(L, 1, LUA_TTABLE);
    if (luaL_getmetafield(L, 1, "__metatable") != LUA_TNIL) return luaL_error(L, "cannot change a protected metatable");
    lua_settop(L, 2); lua_setmetatable(L, 1); return 1;
}
static int mod_load_text(lua_State *L)                              /* load, but only of text */
{
    size_t n; const char *s = luaL_checklstring(L, 1, &n), *name = luaL_optstring(L, 2, "=text"); int env = !lua_isnone(L, 4);
    if (luaL_loadbufferx(L, s, n, name, "t") != LUA_OK) { lua_pushnil(L); lua_insert(L, -2); return 2; }
    if (env) { lua_pushvalue(L, 4); if (!lua_setupvalue(L, -2, 1)) lua_pop(L, 1); }
    return 1;
}
static int md_draw(lua_State *L) { return faded(L, mc_draw); }
static int md_text(lua_State *L) { return faded(L, mc_text); }
static int md_pixels(lua_State *L) { return faded(L, mc_pixels); }
static int md_picture(lua_State *L) { return faded(L, mc_picture); }

static int mod_boot(lua_State *L)                                   /* (protected) everything a new state gets; leaves H */
{
    static const luaL_Reg LIB[] = { { LUA_GNAME, luaopen_base }, { LUA_COLIBNAME, luaopen_coroutine }, { LUA_TABLIBNAME, luaopen_table }, { LUA_STRLIBNAME, luaopen_string }, { LUA_MATHLIBNAME, luaopen_math }, { LUA_UTF8LIBNAME, luaopen_utf8 }, { NULL, NULL } };
    static const luaL_Reg F[] = { { "count", mc_count }, { "name", mc_name }, { "id", mc_id }, { "busy", mc_busy }, { "version", mc_version }, { "who", mc_who }, { "list", mc_list }, { "known", mc_known }, { "settable", mc_settable },
        { "get", mc_get }, { "set", mc_set }, { "say", mc_say }, { "act", mc_act }, { "shot", mc_shot }, { "blood", mc_blood }, { "send", mc_send }, { "wear", mc_wear }, { "chat", mc_chat }, { "screen", mc_screen }, { "mouse", mc_mouse }, { "keys", mc_keys }, { "channels", mc_channels }, { "windows", mc_windows }, { "platform", mc_platform }, { "standing", mc_standing }, { "parts", mc_parts }, { "clock", mc_clock }, { "log", mc_log },
        { "json", mc_json }, { "world", mc_world }, { "notify", mc_notify }, { "want", mc_want }, { "menu", mc_menu }, { "tool", mc_tool }, { "save", mc_save }, { "saved", mc_saved }, { "file", mc_file }, { "draw", md_draw }, { "text", md_text },
        { "pixels", md_pixels }, { "body", mc_body }, { "image", mc_image }, { "picture", md_picture }, { "attach", mc_attach }, { "failed", mc_failed }, { "skin", mc_skin }, { "quiet", mc_quiet }, { "volume", mc_volume }, { "alpha", mc_alpha }, { "shake", mc_shake }, { "character", mc_character }, { "thing", mc_thing }, { "tap", mc_tap }, { "input", mc_input }, { "copy", mc_copy }, { "resize", mc_resize }, { "special", mc_special }, { "sound", mc_sound }, { "size", mc_size }, { "named", mc_named }, { NULL, NULL } };
    for (const luaL_Reg *l = LIB; l->func; l++) { luaL_requiref(L, l->name, l->func, 1); lua_pop(L, 1); }
    static const char *const GONE[] = { "dofile", "loadfile", "collectgarbage", "warn", NULL };
    for (int i = 0; GONE[i]; i++) { lua_pushnil(L); lua_setglobal(L, GONE[i]); }
    lua_getglobal(L, "string"); lua_pushnil(L); lua_setfield(L, -2, "dump"); lua_pop(L, 1);
    lua_register(L, "setmetatable", mod_setmeta); lua_register(L, "load", mod_load_text);
    if (luaL_loadbufferx(L, (const char *)MOD_PRELUDE, sizeof MOD_PRELUDE, "=cw", "t") != LUA_OK) return lua_error(L);
    lua_newtable(L); luaL_setfuncs(L, F, 0); lua_call(L, 1, 1);
    return 1;
}
static int mod_chunk(lua_State *L)                                  /* (protected) the mod itself */
{
    size_t n; char *s = g_mod_cur->dir ? mod_res(g_mod_cur, "main.lua", MOD_FILE, &n) : mod_read(g_mod_cur->path, &n); if (!s) return luaL_error(L, g_mod_cur->dir == 2 ? "there is no main.lua in the zip that can be read" : "the file cannot be read (or is bigger than 1 MB)");
    size_t at = n >= 3 && !memcmp(s, "\xef\xbb\xbf", 3) ? 3 : 0; char name[80]; snprintf(name, sizeof name, "@%s", g_mod_cur->dir ? "main.lua" : g_mod_cur->id);
    int bad = luaL_loadbufferx(L, s + at, n - at, name, "t"); free(s);       /* (an error in here is returned, not thrown) */
    if (bad) return lua_error(L);
    lua_call(L, 0, 0); return 0;
}

/* ------------------------------------------------------------------ starting and stopping them */
static void mod_wanted(void) { g_mod_wants = 0; for (int i = 0; i < g_nmod; i++) if (g_mod[i].L && !g_mod[i].stop) g_mod_wants |= (int)g_mod[i].wants; }
static void mod_drop(Mod *m) { for (int i = 0; i < m->nimg; i++) { img_free(m->img[i]); free(m->img[i]); } m->nimg = 0; m->imgmem = 0; free(m->zip); m->zip = NULL; m->zipn = 0; }
static void mod_close(Mod *m)
{
    for (int i = 0; i < WHO_COUNT; i++) for (int k = 0; k < 6; k++) if (g_mworn[i][k].m == m) mod_unwear(i, k);
    for (int i = 0; i < MOD_SOUNDS; i++) if (g_msound[i].m == m) { plat_mod_sound(i, NULL, 0); free(g_msound[i].cut); free(g_msound[i].d); memset(&g_msound[i], 0, sizeof g_msound[i]); }
    for (int i = 0; i < MOD_THINGS; i++) if (g_thing[i].m == m) thing_gone(i);
    if (g_shake_m == m) { g_shake_amp = 0; g_shake_x = g_shake_y = 0; }
    for (int i = 0; i < MPLATS; i++) if (g_mplat[i].m == m) g_mplat[i].m = NULL;
    for (int s = 0; s < SET_COUNT; s++) if (g_skin[s] && g_skin_of[g_skin[s] - 1 - CW_CUSTOM] == m) { skin_drop(s); skin_show(s); }
    if (g_ask.m == m) { g_ask.m = NULL; g_ai.writing = 0; }          /* its text box closes */
    if (!m->L) { mod_drop(m); return; }
    for (int i = 0; i < WHO_COUNT; i++) if (g_mod_of[i] == m) { if (g_pets[i].alive && g_pets[i].uq == UQ_MOD) { m->stop |= 2; uq_end(&g_pets[i]); m->stop &= ~2; } g_mod_of[i] = NULL; }
    if (mod_begin(m, "stop")) mod_run(m, 0, 0, MOD_FUEL);
    if (mod_begin(m, "save")) mod_run(m, 0, 0, MOD_FUEL);
    for (int i = 0; i < 48; i++) if (g_mmenu[i].m == m) g_mmenu[i].m = NULL;
    for (int i = 0; i < 16; i++) if (g_mtool[i].m == m) g_mtool[i].m = NULL;
    cw_lua_fuel = 1 << 30; lua_sethook(m->L, NULL, 0, 0); lua_close(m->L);
    m->L = NULL; m->wants = 0; m->mem = 0; mod_drop(m); mod_wanted();
    int left = 0; for (int i = 0; i < g_nmod; i++) left |= g_mod[i].L != NULL;
    if (g_mod_phys[0] >= 0 || g_mod_phys[1] >= 0 || g_mod_phys[2] >= 0) if (!left) { g_mod_phys[0] = g_mod_phys[1] = g_mod_phys[2] = -1; mod_physics(); }
}
static void mod_manifest(Mod *m)                                    /* its name and so on, also when it is switched off. Leaves the zip loaded */
{
    size_t n; char e[200] = ""; m->name[0] = m->about[0] = m->author[0] = m->version[0] = 0; m->home[0] = 0; if (!m->dir) return;
    if (m->dir == 2 && !m->zip) { m->zip = (unsigned char *)mod_readn(m->path, MOD_ZIP, &m->zipn); if (m->zip && !zip_home(m->zip, m->zipn, m->home)) m->home[0] = 0; }
    else if (m->dir == 2) zip_home(m->zip, m->zipn, m->home);
    char *s = mod_res(m, "manifest.json", 65536, &n); if (!s) return;
    JsV j = js_root(n >= 3 && !memcmp(s, "\xef\xbb\xbf", 3) ? s + 3 : s), v;
    if (*j != '{' || !(v = js_get(j, "name"))) snprintf(e, sizeof e, "manifest.json has no \"name\", or a comma or a quote is missing in it");
    else {
        js_str(v, m->name, sizeof m->name); if ((v = js_get(j, "description")) || (v = js_get(j, "about"))) js_str(v, m->about, sizeof m->about);
        if ((v = js_get(j, "author"))) js_str(v, m->author, sizeof m->author); if ((v = js_get(j, "version"))) js_str(v, m->version, sizeof m->version);
    }
    free(s); if (e[0]) { mod_failed(m, e); snprintf(m->err, sizeof m->err, "%s", e); }
}
static void mod_open(Mod *m)
{
    m->stop = m->errs = 0; m->ntold = 0; memset(m->told, 0, sizeof m->told); m->err[0] = 0; m->mem = 0; m->wants = 0; m->noted = 0; mod_manifest(m);
    m->L = lua_newstate(mod_alloc, m); if (!m->L) { snprintf(m->err, sizeof m->err, "not enough memory"); return; }
    lua_pushcfunction(m->L, mod_boot);
    if (!mod_run(m, 0, 1, MOD_FUEL_START)) { m->stop = 1; return; }
    m->H = luaL_ref(m->L, LUA_REGISTRYINDEX);
    if (m->name[0] && mod_begin(m, "info")) { lua_pushstring(m->L, m->name); lua_pushstring(m->L, m->about); lua_pushstring(m->L, m->author); lua_pushstring(m->L, m->version); mod_run(m, 4, 0, MOD_FUEL_START); }
    lua_pushcfunction(m->L, mod_chunk);
    if (!mod_run(m, 0, 0, MOD_FUEL_START)) m->stop = 1;
    mod_wanted();
}
static void mod_key(const Mod *m, wchar_t *k) { int n = 0; for (const char *c = m->id; *c && n < 60; c++) k[n++] = *c == ' ' ? L'_' : (wchar_t)*c; k[n] = 0; }
typedef struct { const char *dir; unsigned long long sum; int deep, n; } ModSum;
static void mod_sum(const char *n, void *u)                         /* any change of any file in it */
{
    ModSum *a = (ModSum *)u; char p[900]; if (++a->n > 500 || snprintf(p, sizeof p, "%s/%s", a->dir, n) >= (int)sizeof p) return;
    unsigned long long st = mod_stamp(p), h = 1469598103934665603ull; if (st) { for (; *n; n++) h = (h ^ (unsigned char)*n) * 1099511628211ull; a->sum += st * 31 + h; return; }
    if (a->deep < 3) { ModSum b = { p, 0, a->deep + 1, a->n }; mod_list(p, mod_sum, &b); a->sum += b.sum; a->n = b.n; }
}
static void mod_found(const char *n, void *u)
{
    char p[760], id[64]; const char *root = (const char *)u; unsigned long long st = 0; int dir = 0; size_t k = strlen(n);
    if (k > 55) return;
    snprintf(id, sizeof id, "%s", n);
    if (mod_ends(n, ".lua") || mod_ends(n, ".zip")) { id[k - 4] = 0; snprintf(p, sizeof p, "%s/%s", root, n); st = mod_stamp(p); if (st && mod_ends(n, ".zip")) dir = 2; }
    if (!st) { snprintf(id, sizeof id, "%s", n); snprintf(p, sizeof p, "%s/%s/main.lua", root, n);
        if (!mod_stamp(p)) {                                         /* unpacked into a folder of its own: mymod/mymod/main.lua */
            snprintf(p, sizeof p, "%s/%s/%s/main.lua", root, n, n);
            if (!mod_stamp(p)) { static char told[64]; snprintf(p, sizeof p, "%s/%s/manifest.json", root, n); if (mod_stamp(p) && strcmp(told, id)) { snprintf(told, sizeof told, "%s", id); mod_logs(id, "not loaded: there is a manifest.json but no main.lua next to it"); } return; }
        }
        char d[760]; snprintf(d, sizeof d, "%s/%s", root, n); ModSum a = { d, 0, 0, 0 }; mod_list(d, mod_sum, &a); st = a.sum | 1; dir = 1; }
    if (!mod_plain(id) || strlen(p) >= sizeof g_mod[0].path) { static char told[64]; if (strcmp(told, id)) { snprintf(told, sizeof told, "%s", id); mod_logs(id, "not loaded: its name may only have letters, digits, spaces and - _ . ( )"); } return; }
    Mod *m = NULL; for (int i = 0; i < g_nmod; i++) if (!strcmp(g_mod[i].id, id)) m = &g_mod[i];
    if (m && m->seen) return;                                       /* both foo.lua and foo.zip or foo/main.lua: the first one wins */
    if (!m) { if (g_nmod == MOD_MAX) return; m = &g_mod[g_nmod++]; memset(m, 0, sizeof *m); snprintf(m->id, sizeof m->id, "%s", id); wchar_t key[64]; mod_key(m, key); m->on = ini_get(L"Mods", key, 1) != 0; m->keys = ini_get(L"ModsKeys", key, 0) == 1; m->fold = ini_get(L"ModsFold", key, 0) != 0; }
    m->seen = 1;
    if (m->stamp == st && m->L) return;
    if (m->stamp == st && (!m->on || m->stop)) return;
    int again = m->L != NULL; mod_close(m); m->stamp = st; m->dir = dir; snprintf(m->path, sizeof m->path, "%s", p); snprintf(m->file, sizeof m->file, "%s", n); m->err[0] = 0;
    if (!m->on) { mod_manifest(m); mod_drop(m); }
    if (m->on) { mod_open(m); if (again && !m->err[0]) mod_logs(m->id, "changed, started again"); }
}
static void mods_scan(void)                                         /* what is new, changed or gone */
{
    char root[640]; if (!mod_root(root, sizeof root, "")) return;
    for (int i = 0; i < g_nmod; i++) g_mod[i].seen = 0;
    if (!mod_list(root, mod_found, root)) return;
    for (int i = 0; i < g_nmod; i++) if (!g_mod[i].seen && g_mod[i].stamp) { mod_close(&g_mod[i]); g_mod[i].stamp = 0; g_mod[i].err[0] = 0; }      /* (its place stays: others point at theirs) */
}
/* the built-in ones are in the folder from the start, switched off. Once only: who deletes one finds it under the examples. The sum in the settings tells
 * which one was put there, so a newer version replaces ours and never one somebody has changed */
static int mod_crc(const unsigned char *d, size_t n) { unsigned c = ~0u; for (size_t i = 0; i < n; i++) { c ^= d[i]; for (int k = 0; k < 8; k++) c = c >> 1 ^ (0xedb88320u & (0u - (c & 1))); } return (int)(~c >> 1 | 1); }
static void mods_builtin(void)
{
    for (int i = 0; i < MOD_EXAMPLES; i++) {
        if (!MOD_EXAMPLE[i].built) continue;
        char n[80], p[640], f[80], q[640]; wchar_t mark[80] = L"builtin_", *key = mark + 8; { int k = 0; for (; MOD_EXAMPLE[i].name[k]; k++) key[k] = (wchar_t)MOD_EXAMPLE[i].name[k]; key[k] = 0; }
        int was = ini_get(L"Mods", mark, 0); if (was == MOD_EXAMPLE[i].built) continue;
        snprintf(n, sizeof n, "%s.%s", MOD_EXAMPLE[i].name, MOD_EXAMPLE[i].ext); snprintf(f, sizeof f, "%s/main.lua", MOD_EXAMPLE[i].name); if (!mod_root(p, sizeof p, n) || !mod_root(q, sizeof q, f)) continue;
        size_t k = 0; unsigned char *old = was ? (unsigned char *)mod_readn(p, MOD_ZIP, &k) : NULL; int put = was ? old && mod_crc(old, k) == was : !mod_stamp(p) && !mod_stamp(q); free(old);
        if (put && !mod_write(p, (const char *)MOD_EXAMPLE[i].d, MOD_EXAMPLE[i].n)) continue;
        if (put && !was) ini_put(L"Mods", key, 0);
        ini_put(L"Mods", mark, MOD_EXAMPLE[i].built);
    }
}
static void mods_files(void)                                        /* the folder, with the README and the examples in it */
{
    char p[640], n[80]; if (!mod_root(p, sizeof p, "")) return;
    mod_mkdir(p);
    if (mod_root(p, sizeof p, "README.md")) { size_t k; char *old = mod_read(p, &k); if (!old || k != sizeof MOD_README || memcmp(old, MOD_README, k)) mod_write(p, (const char *)MOD_README, sizeof MOD_README); free(old); }
    if (mod_root(p, sizeof p, "examples")) mod_mkdir(p);
    for (int i = 0; i < MOD_EXAMPLES; i++) { snprintf(n, sizeof n, "examples/%s.%s", MOD_EXAMPLE[i].name, MOD_EXAMPLE[i].ext); if (mod_root(p, sizeof p, n) && !mod_stamp(p)) mod_write(p, (const char *)MOD_EXAMPLE[i].d, MOD_EXAMPLE[i].n); }
}

/* ------------------------------------------------------------------ what the program calls */
static void mod_event(const char *name, int who, const char *a, const char *b)
{
    for (int i = 0; i < g_nmod; i++) { Mod *m = &g_mod[i]; if (!mod_begin(m, "event")) continue; lua_pushstring(m->L, name); lua_pushinteger(m->L, who); lua_pushstring(m->L, a); lua_pushstring(m->L, b); mod_run(m, 4, 0, MOD_FUEL); }
}
static void mod_clicked(Pet *p) { if (g_nmod && g_mod_clicks < 16) g_mod_click[g_mod_clicks++].who = p->who; }
/* a line somebody is about to say. A mod may change it (buf) or keep them quiet (returns NULL) */
static const wchar_t *mod_say(Pet *p, const wchar_t *t, wchar_t *buf, int cap)
{
    if (!(g_mod_wants & 1)) return t;
    for (int i = 0; i < g_nmod; i++) {
        Mod *m = &g_mod[i]; if (!(m->wants & 1) || m == g_mod_cur || !mod_begin(m, "say")) continue;
        lua_pushinteger(m->L, p->who); mod_w8(m->L, t); g_mod_sync++;
        if (mod_run(m, 2, 1, MOD_FUEL_IN)) {
            if (lua_isboolean(m->L, -1) && !lua_toboolean(m->L, -1)) t = NULL;
            else if (lua_isstring(m->L, -1)) { ai_u2w(lua_tostring(m->L, -1), buf, cap); t = buf[0] ? buf : NULL; }
            lua_pop(m->L, 1);
        }
        g_mod_sync--; if (!t) return NULL;
    }
    return t;
}
static int mod_talks(void) { return (g_mod_wants & 2) != 0; }
static int mod_talk(int who, const char *text)                      /* the user wrote something to him; 1 = a mod answered */
{
    if (!mod_talks() || who < 0 || who >= WHO_COUNT || !g_pets[who].alive) return 0;
    for (int i = 0; i < g_nmod; i++) { Mod *m = &g_mod[i]; if (!(m->wants & 2) || !mod_begin(m, "talk")) continue; lua_pushinteger(m->L, who); lua_pushstring(m->L, text); if (mod_run(m, 2, 1, MOD_FUEL)) { int y = lua_toboolean(m->L, -1); lua_pop(m->L, 1); if (y) return 1; } }
    return 0;
}
static int mod_step(Pet *p)                                         /* one tick of a performance; 0 = it is over */
{
    static const struct { const char *n; int f, k; } POSE[] = { { "stand", F_STAND, 1 }, { "walk", F_WALK0, 6 }, { "run", XF_SPRINT0, 8 }, { "fours", XF_ANIM(AN_FOURS, 0), 4 }, { "conga", XF_CONGA0, 8 }, { "sit", F_SIT, 1 }, { "sleep", F_SLEEP, 1 }, { "wave", F_WAVE0, 2 }, { "fall", F_FALL0, 1 }, { "leap", XF_LEAP, 1 },
        { "clap", XF_ANIM(AN_CLAP, 0), 2 }, { "cheer", XF_ANIM(AN_CHEER, 0), 2 }, { "balance", XF_ANIM(AN_BALANCE, 0), 2 }, { "jacks", XF_ANIM(AN_JACKS, 0), 2 }, { "point", XF_ANIM(AN_POINT, 0), 2 }, { "dab", XF_ANIM(AN_DAB, 0), 2 }, { "flex", XF_ANIM(AN_FLEX, 0), 2 },
        { "kick", XF_ANIM(AN_KICK, 0), 2 }, { "punch", XF_ANIM(AN_PUNCH, 0), 2 }, { "shrug", XF_ANIM(AN_SHRUG, 0), 2 }, { "guitar", XF_ANIM(AN_GUITAR, 0), 2 }, { "march", XF_ANIM(AN_MARCH, 0), 2 }, { "stretch", XF_ANIM(AN_STRETCH, 0), 2 }, { "disco", XF_ANIM(AN_DISCO, 0), 2 },
        { "sneeze", XF_ANIM(AN_SNEEZE, 0), 2 }, { "shiver", XF_ANIM(AN_SHIVER, 0), 2 }, { "pull", XF_ANIM(AN_PULL, 0), 2 }, { "swing", XF_ANIM(AN_SWING, 0), 2 }, { "hold", XF_ANIM(AN_HOLD, 0), 2 }, { "sip", XF_ANIM(AN_SIP, 0), 2 }, { "broom", XF_ANIM(AN_BROOM, 0), 2 }, { "bop", XF_ANIM(AN_BOP, 0), 4 }, { "think", XF_ANIM(AN_THINK, 0), 2 } };
    Mod *m = g_mod_of[p->who]; if (!m || !mod_begin(m, "step")) return 0;
    static struct { Mod *m; int fr, gen; } was[WHO_COUNT]; if (was[p->who].m == m && was[p->who].gen == g_mod_gen[p->who] && was[p->who].fr >= 0) p->frame = was[p->who].fr;      /* where the hand is, asked in the step: as he is seen */
    lua_pushinteger(m->L, p->who); lua_pushnumber(m->L, 1.0 / TPS); g_mod_sync++;
    int go = 0;
    if (mod_run(m, 2, 3, MOD_FUEL_IN * 2)) {
        if (lua_istable(m->L, -2)) {                    /* a pose of its own, in degrees */
            static const char *const PART[] = { "lean", "nod", "arm", "forearm", "back_arm", "back_forearm", "leg", "shin", "back_leg", "back_shin", "reach" }; int v[11];
            for (int i = 0; i < 11; i++) { lua_pushstring(m->L, PART[i]); lua_rawget(m->L, -3); double q = lua_tonumber(m->L, -1); lua_pop(m->L, 1); if (!(q == q)) q = 0; v[i] = i < 10 ? (int)floor(clampd(q, -360, 360) / 5 + 0.5) : q > 1 ? (int)floor(clampd(q - 1, 0, 1) * 20 + 0.5) : 0; }
            go = lua_toboolean(m->L, -3); lua_pop(m->L, 3); if (go) p->frame = mod_pose(v); was[p->who].m = m; was[p->who].fr = p->frame; was[p->who].gen = g_mod_gen[p->who]; g_mod_sync--; return go && !m->stop && p->alive && p->uq == UQ_MOD;
        }
        go = lua_toboolean(m->L, -3); const char *s = lua_tostring(m->L, -2); double n = lua_tonumber(m->L, -1); int k = n == n && fabs(n) < 1e9 ? (int)n : 0, f = -1;
        for (int i = 0; go && s && i < (int)(sizeof POSE / sizeof POSE[0]); i++) if (!strcmp(POSE[i].n, s)) f = POSE[i].f + (k % POSE[i].k + POSE[i].k) % POSE[i].k;
        if (f >= 0) p->frame = f; else if (go && s) { char t[120]; snprintf(t, sizeof t, "there is no pose \"%.60s\"", s); mod_bad(m, t); }
        lua_pop(m->L, 3);
    }
    was[p->who].m = m; was[p->who].fr = p->frame; was[p->who].gen = g_mod_gen[p->who]; g_mod_sync--; return go && !m->stop && p->alive && p->uq == UQ_MOD;
}
static void mod_drawn(Pet *p, Pic *c)
{
    Mod *m = g_mod_of[p->who]; if (!m || !mod_begin(m, "draw")) return;
    Pic *was = g_mod_pic; Pet *wasp = g_mod_picp; g_mod_pic = c; g_paint_no++; g_mod_picp = p; g_mod_sync++;
    lua_pushinteger(m->L, p->who); mod_run(m, 1, 0, MOD_FUEL_IN * 4);
    g_mod_sync--; g_mod_pic = was; g_mod_picp = wasp;
}
static void mod_over(Pet *p)
{
    { double l, r; int a, b; walk_bounds(p, &l, &r, &a, &b); if (!p->rb_on && !p->dragging) p->px = clampd(p->px, l, r); }                /* it may have been outside */
    Mod *m = g_mod_of[p->who]; g_mod_of[p->who] = NULL; g_wrap[p->who] = g_steady[p->who] = 0;
    if (m && !(m->stop & 2) && mod_begin(m, "over")) { lua_pushinteger(m->L, p->who); g_mod_sync++; mod_run(m, 1, 0, MOD_FUEL_IN); g_mod_sync--; }
}
/* the menu: line i of all the mods' (as many as mod_menus()) */
static int mod_menus(void) { int n = 0; for (int i = 0; i < 48; i++) n += g_mmenu[i].m != NULL; return n; }
static const wchar_t *mod_menu_line(int i, int *cmd, int *on) { for (int k = 0; k < 48; k++) if (g_mmenu[k].m && !i--) { *cmd = IDM_MOD + k; *on = g_mmenu[k].on; return g_mmenu[k].t; } return L""; }
/* the same for the menu of one pet, in groups: lines with the same g > 0 belong into a sub-menu called mod_menu_grp(g). Returns how many. A mod with
 * more than four lines gets a sub-menu of its own without asking for one */
typedef struct { const wchar_t *t; int cmd, on, g; } ModLine;
static ModLine g_mline[48]; static wchar_t g_mline_g[49][64];
static int mod_menu_build(const Pet *p)
{
    int n = 0, G = 0, used[48], g[48];
    for (int k = 0; k < 48; k++) { g[k] = 0; used[k] = g_mmenu[k].m && (!g_mmenu[k].only || (p && who_orig(p->who) == who_orig(g_mmenu[k].only - 1))); }
    for (int k = 0; k < 48; k++) if (used[k]) {
        wchar_t w[64]; w[0] = 0;
        if (g_mmenu[k].grp[0]) wcscpy(w, g_mmenu[k].grp);
        else { int lines = 0; for (int i = 0; i < 48; i++) lines += used[i] && g_mmenu[i].m == g_mmenu[k].m && !g_mmenu[i].grp[0]; if (lines > 4) ai_u2w(g_mmenu[k].m->name[0] ? g_mmenu[k].m->name : g_mmenu[k].m->id, w, 60); }
        if (!w[0]) continue;
        for (int i = 1; i <= G && !g[k]; i++) if (!wcscmp(g_mline_g[i], w)) g[k] = i;
        if (!g[k]) { wcscpy(g_mline_g[++G], w); g[k] = G; }
    }
    for (int i = 0; i <= G; i++) for (int k = 0; k < 48; k++) if (used[k] && g[k] == i) { g_mline[n].t = g_mmenu[k].t; g_mline[n].cmd = IDM_MOD + k; g_mline[n].on = g_mmenu[k].on; g_mline[n++].g = i; }
    return n;
}
static struct { int id, who; Mod *m; unsigned at; } g_mod_pick[8]; static int g_mod_picks;
/* somebody was asked for something: he drops what he is up to, and gets a moment to land and stand up. 1 = go ahead */
static int mod_ready(int who, const Mod *m, unsigned at)
{
    if (who < 0) return 1;
    Pet *p = &g_pets[who]; if (!mod_here(p) || p->dead || uq_free(p) || (p->uq == UQ_MOD && g_mod_of[who] == m) || (on_task(p) && !g_task_own)) return 1;
    if (g_tick - at > (unsigned)(6 * TPS)) return 1;
    if (!p->rb_on) mod_loose(p);
    return uq_free(p);
}
static void mod_menu(Pet *p, int k) { if (k >= 0 && k < 48 && g_mmenu[k].m && g_mod_picks < 8) { g_mod_pick[g_mod_picks].id = g_mmenu[k].id; g_mod_pick[g_mod_picks].m = g_mmenu[k].m; g_mod_pick[g_mod_picks].at = g_tick; g_mod_pick[g_mod_picks++].who = p ? p->who : -1; } }
/* the AI's side: what the mods taught the pets */
static void mod_prompt(UiStr *u)
{
    int n = 0;
    for (int i = 0; i < 16; i++) if (g_mtool[i].m && !g_mtool[i].m->stop) { ui_add(u, n++ ? "; " : "Extra things you can do, when they fit or the user asks (asked for one of these, use it and not your special move): "); ui_add(u, "{\"do\":\"mod\",\"name\":\"%s\",\"text\":\"...\"} ", g_mtool[i].name); ui_raw(u, g_mtool[i].about, strlen(g_mtool[i].about)); }
    if (n) ui_add(u, "\n");
}
static struct { int who; char name[32], text[300]; unsigned at; } g_mod_todo[4]; static int g_mod_todos;
static void mod_tool(int who, const char *name, const char *text) { if (g_mod_todos < 4) { g_mod_todo[g_mod_todos].who = who; g_mod_todo[g_mod_todos].at = g_tick; snprintf(g_mod_todo[g_mod_todos].name, 32, "%.31s", name); snprintf(g_mod_todo[g_mod_todos++].text, 300, "%.299s", text); } }

/* between two ticks: what somebody holds stays in his hand, also when he flies fast */
static void mods_frame(void)
{
    for (int k = 0; k < MOD_THINGS; k++) if (g_thing[k].m && g_thing[k].who && g_pets[g_thing[k].who - 1].alive) {
        double x, y, t; mod_hand(&g_pets[g_thing[k].who - 1], &x, &y, &t); int nx = g_thing[k].x + (int)lround(x - g_thing[k].hx), ny = g_thing[k].y + (int)lround(y - g_thing[k].hy);
        if (nx != g_thing[k].x || ny != g_thing[k].y) { g_thing[k].x = nx; g_thing[k].y = ny; g_thing[k].hx = x; g_thing[k].hy = y; plat_move(&g_thing[k].w, nx, ny); }
    }
}
static void mods_tick(void)                                         /* every 30 ms, after everybody has moved */
{
    shake_tick();
    twins_tick();
    static float hp[WHO_COUNT];
    static int alive[WHO_COUNT], st[WHO_COUNT], dead[WHO_COUNT], air[WHO_COUNT]; static Window plat[WHO_COUNT];
    if (!g_mod_ready) { g_mod_ready = 1; mods_files(); mods_builtin(); mods_scan(); g_mod_scan = g_tick; }
    if (g_tick - g_mod_scan > (unsigned)(2 * TPS)) { g_mod_scan = g_tick; mods_scan(); }
    for (int i = 0; i < WHO_COUNT; i++) if (g_mod_going[i]) {      /* sent somewhere: there yet? */
        Pet *p = &g_pets[i];
        if (!p->alive || p->st != ST_WALK || p->walk_to >= 0 || p->walk_follow) { g_mod_going[i] = 0; continue; }
        double l, r; int a, b; walk_bounds(p, &l, &r, &a, &b); double x = clampd(g_mod_goal[i], l, r);
        if ((x - p->px) * p->facing <= 3 * p->s) { g_mod_going[i] = 0; p->run_t = 0; set_state(p, ST_STAND, 60); }
    }
    int any = 0; for (int i = 0; i < g_nmod; i++) any |= g_mod[i].L && !g_mod[i].stop;
    for (int i = 0; i < WHO_COUNT; i++) {
        Pet *p = &g_pets[i]; int here = mod_here(p), s = p->alive ? p->st : ST_BYE, d = p->alive && p->dead, up = here && !on_ground(p); char a[16], b[16];
        if (any) {
            if (here && !alive[i]) mod_event("spawn", i, NULL, NULL);
            if (!here && alive[i]) mod_event("leave", i, NULL, NULL);
            if (here && alive[i]) {
                if (s != st[i]) { mod_state(a, s); mod_state(b, st[i]); mod_event("state", i, a, b); if (s == ST_DRAG) mod_event("grab", i, NULL, NULL); if (st[i] == ST_DRAG) mod_event(p->was_thrown ? "thrown" : "drop", i, NULL, NULL); if (s == ST_PET) mod_event("rub", i, NULL, NULL); }
                if (p->hp < hp[i] - 1e-3f) { snprintf(a, sizeof a, "%.1f", (hp[i] - (p->hp > 0 ? p->hp : 0)) / HP_MAX * 100); mod_event("shot", i, a, NULL); }
                if (d != dead[i]) mod_event(d ? "die" : "revive", i, NULL, NULL);
                if (air[i] && !up) { mod_event("land", i, NULL, NULL); if (p->plat && p->plat != plat[i]) mod_event("window", i, NULL, NULL); }
            }
        }
        hp[i] = p->alive ? p->hp : HP_MAX; alive[i] = here; st[i] = s; dead[i] = d; air[i] = up; if (!up) plat[i] = p->plat;
    }
    { int n = g_mod_msgs; for (int i = 0; i < n; i++) for (int q = 0; q < g_nmod; q++) if (strcmp(g_mod[q].id, g_mod_msg[i].from) && mod_begin(&g_mod[q], "message")) { lua_State *L = g_mod[q].L; lua_pushstring(L, g_mod_msg[i].name); lua_pushstring(L, g_mod_msg[i].text); lua_pushstring(L, g_mod_msg[i].from); mod_run(&g_mod[q], 3, 0, MOD_FUEL); }
      memmove(g_mod_msg, g_mod_msg + n, sizeof g_mod_msg[0] * (size_t)(g_mod_msgs - n)); g_mod_msgs -= n; }
    for (int i = 0; i < g_mod_clicks; i++) mod_event("click", g_mod_click[i].who, NULL, NULL);
    g_mod_clicks = 0; things_held();
    if (g_ask.m && g_ai.writing != g_ask.who + 1) mod_typed(g_ask.who, "");      /* the box went away with him */
    for (int i = 0; i < g_thing_nclicks; i++) {
        int k = g_thing_clicks[i].k; Mod *m = g_thing[k].m; if (!m || !g_thing[k].tap || !mod_begin(m, "clicked")) continue;
        double s = g_thing[k].s, h = g_thing[k].n * 0.5; lua_pushinteger(m->L, k + 1); lua_pushnumber(m->L, (g_thing_clicks[i].x - g_thing[k].x - h) / s); lua_pushnumber(m->L, (g_thing[k].y + h - g_thing_clicks[i].y) / s); lua_pushinteger(m->L, g_thing_clicks[i].b); mod_run(m, 4, 0, MOD_FUEL);
    }
    g_thing_nclicks = 0;
    int keep = 0;
    for (int i = 0; i < g_mod_picks; i++) if (!mod_ready(g_mod_pick[i].who, g_mod_pick[i].m, g_mod_pick[i].at)) g_mod_pick[keep++] = g_mod_pick[i]; else if (mod_begin(g_mod_pick[i].m, "menu")) { Mod *m = g_mod_pick[i].m; lua_pushinteger(m->L, g_mod_pick[i].id); lua_pushinteger(m->L, g_mod_pick[i].who); mod_run(m, 2, 0, MOD_FUEL); }
    g_mod_picks = keep; keep = 0;
    for (int i = 0; i < g_mod_todos; i++) for (int k = 0; k < 16; k++) if (g_mtool[k].m && !strcmp(g_mtool[k].name, g_mod_todo[i].name)) {
        Mod *m = g_mtool[k].m; if (!mod_ready(g_mod_todo[i].who, m, g_mod_todo[i].at)) { g_mod_todo[keep++] = g_mod_todo[i]; break; } if (mod_begin(m, "tool")) { lua_pushstring(m->L, g_mod_todo[i].name); lua_pushinteger(m->L, g_mod_todo[i].who); lua_pushstring(m->L, g_mod_todo[i].text); mod_run(m, 3, 0, MOD_FUEL); } break; }
    g_mod_todos = keep;
    for (int i = 0; i < g_nmod; i++) {
        Mod *m = &g_mod[i];
        if (mod_begin(m, "tick")) { lua_pushnumber(m->L, 1.0 / TPS); mod_run(m, 1, 0, MOD_FUEL); }
        if (g_tick % (unsigned)(3 * TPS) == (unsigned)i && mod_begin(m, "save")) mod_run(m, 0, 0, MOD_FUEL);
        if (m->L && m->stop) { for (int q = 0; q < WHO_COUNT; q++) if (g_mod_of[q] == m && g_pets[q].alive && g_pets[q].uq == UQ_MOD) uq_end(&g_pets[q]); mod_close(m); m->stop = 1; }      /* it broke */
    }
}

/* ------------------------------------------------------------------ the settings window */
static void mod_ask(UiStr *u)                                       /* the text to give to an AI that is to write a mod, as a JSON string */
{
    static UiStr done; if (done.n) { ui_raw(u, done.s, done.n); return; }      /* (long, and always the same) */
    char p[700], line[1100] = ""; (void)p;
#ifndef __ANDROID__
    if (mod_root(p, sizeof p, "")) {                                /* without the name of the user in it: ~ and %APPDATA% say the same */
        const char *home = getenv("HOME"), *shown = p; char q[720];
#ifdef _WIN32
        wchar_t w[400]; char ad[700] = ""; home = NULL; DWORD k = GetEnvironmentVariableW(L"APPDATA", w, 400); if (k && k < 400 && WideCharToMultiByte(CP_UTF8, 0, w, -1, ad, sizeof ad, NULL, NULL)) home = ad;
        const char *sign = "%APPDATA%";
#else
        const char *sign = "~";
#endif
        size_t n = home ? strlen(home) : 0; if (n > 1 && !strncmp(p, home, n) && (p[n] == '/' || p[n] == '\\')) { snprintf(q, sizeof q, "%s%s", sign, p + n); shown = q; }
#ifdef _WIN32
        for (char *c = (char *)shown; *c; c++) if (*c == '/') *c = '\\';
#endif
        snprintf(line, sizeof line, "Installing: ONLY if you are an agent with access to the files on my computer, put the finished mod folder into my mods folder yourself: %s\nIt starts right away, and starts again whenever a file in it changes. If you do not have access to my computer, ignore this step and give me the files, or a zip of the folder, and tell me to press \"Add a mod\" on the Mods page.\n\n", shown);
    }
#endif
    UiStr t = { NULL, 0, 0 };
    ui_add(&t, "Make a mod for Clockwise, a desktop pets app: little characters that walk around on my screen and on top of my windows. Mods are written in Lua 5.4 and can give the pets new moves, lines, games, props, menu entries and skills.\n\n"
        "Everything you need is in this text: the whole guide with every function there is, and finished mods as examples. Do NOT download, clone or read the repository, search the web or look at the source of the program first; that only takes long. Write the mod straight away, in one go, and use only what the guide describes.\n\n");
    ui_add(&t, "What a mod is: a folder (letters, digits, spaces, - and _ in its name) with\n"
        "- manifest.json: {\"name\": \"My mod\", \"description\": \"What it does\", \"author\": \"me\", \"version\": \"1.0\"}\n"
        "- main.lua: the code. It starts here, and require \"other\" loads other.lua next to it\n"
        "- its textures as .png files, for example textures/hat.png, loaded with cw.image(\"textures/hat.png\")\n"
        "A zip of that folder works just the same.\n\n"
        "Good to know: call the methods of a pet with a colon, like pet:say(\"hi\"). They return false when the pet is busy. Never write a loop that waits: use cw.after, cw.every, or cw.run with cw.wait. There is no io, os, network, clicking or typing. If you cannot make pictures, draw with g.disc, g.line, g.box or cw.sprite instead. Errors show up on the Mods page in the settings, with the line.\n\n"
        "How to answer: finish the whole mod, every file complete, nothing left out and no \"add this later\". Go through each call once more before you give it to me: does the guide have it, with these arguments? A small mod with no pictures can be a single file, name.lua. For many things on the screen use cw.thing, for a performance of one pet use pet:act.\n\n");
    ui_raw(&t, line, strlen(line));
    const char *g = (const char *)MOD_README; size_t gn = sizeof MOD_README; for (size_t i = 0; i + 20 < gn; i++) if (!memcmp(g + i, "\n---\nMods run on Lua", 20)) { gn = i; break; }
    ui_add(&t, "========== THE GUIDE ==========\n\n"); ui_raw(&t, g, gn); ui_add(&t, "\n\n========== FINISHED MODS ==========\n");
    for (int i = 0; i < MOD_EXAMPLES; i++) if (!strcmp(MOD_EXAMPLE[i].ext, "lua")) { ui_add(&t, "\n%s.lua:\n```lua\n", MOD_EXAMPLE[i].name); ui_raw(&t, (const char *)MOD_EXAMPLE[i].d, MOD_EXAMPLE[i].n); ui_add(&t, "```\n"); }
    ui_add(&t, "\n========== NOW ==========\n\nThat was all there is to know. (Only for later, should I ask: the program is at https://github.com/gigachadtrey/clockwise-modded)\n\nThe mod I want: ");
    ui_raw(&done, "\"", 1);                             /* as a JSON string, with its line breaks (ai_u2w has none) */
    for (const char *q = t.s; *q; q++) if (*q == '"' || *q == '\\') ui_add(&done, "\\%c", *q); else if ((unsigned char)*q < 32) ui_add(&done, "\\u%04x", *q); else ui_raw(&done, q, 1);
    ui_raw(&done, "\"", 1); free(t.s); ui_raw(u, done.s, done.n);
}
static void mods_state(UiStr *u)
{
    ui_add(u, "\"mods\":["); int n = 0;
    for (int i = 0; i < g_nmod; i++) {
        Mod *m = &g_mod[i]; if (!m->stamp) continue;
        ui_add(u, "%s{\"id\":\"%s\",\"file\":\"%s\",\"on\":%d,\"dir\":%d,\"fold\":%d,", n++ ? "," : "", m->id, m->file, m->on, m->dir, m->fold);
#ifdef _WIN32
        if (m->keyed || m->keys) ui_add(u, "\"keys\":%d,", m->keys);
#endif
        ui_add(u, "\"err\":");
        wchar_t w[320]; ai_u2w(m->err, w, 320); ui_wstr(u, w); ui_add(u, ",");
        int ok = 0; if (mod_begin(m, "json")) { if (mod_run(m, 0, 1, MOD_FUEL)) { size_t k; const char *s = lua_tolstring(m->L, -1, &k); if (s && k < 60000) { ui_raw(u, s, k); ok = 1; } lua_pop(m->L, 1); } }
        if (!ok) { ui_add(u, "\"name\":"); ai_u2w(m->name[0] ? m->name : m->id, w, 320); ui_wstr(u, w); ui_add(u, ",\"about\":"); ai_u2w(m->about, w, 320); ui_wstr(u, w); ui_add(u, ",\"author\":"); ai_u2w(m->author, w, 320); ui_wstr(u, w); ui_add(u, ",\"version\":"); ai_u2w(m->version, w, 320); ui_wstr(u, w); ui_add(u, ",\"opts\":[]"); }
        ui_add(u, "}");
    }
    ui_add(u, "],\"modlog\":[");
    for (int i = 0; i < g_mod_logn; i++) {
        ModLog *l = &g_mod_log[i]; ui_add(u, "%s{\"m\":", i ? "," : ""); ui_u8str(u, l->mod); ui_add(u, ",\"at\":\"%s\",\"n\":%d,\"e\":%d,\"t\":", l->at, l->n, l->err); ui_u8str(u, l->t);
        if (l->err) { ui_add(u, ",\"fn\":"); ui_u8str(u, l->fn); ui_add(u, ",\"trace\":"); ui_u8str(u, l->trace); }
        ui_add(u, "}");
    }
    ui_add(u, "],\"modex\":[");
    for (int i = 0; i < MOD_EXAMPLES; i++) { int have = 0; for (int k = 0; k < g_nmod; k++) have |= g_mod[k].stamp && !strcmp(g_mod[k].id, MOD_EXAMPLE[i].name); ui_add(u, "%s{\"name\":\"%s\",\"about\":\"%s\",\"have\":%d}", i ? "," : "", MOD_EXAMPLE[i].name, MOD_EXAMPLE[i].about, have); }
    ui_add(u, "],\"modprompt\":"); mod_ask(u); ui_add(u, ",");
}
/* 1 = it is gone. A folder is somebody's work: it moves to mods/deleted and can be fetched back from there */
static int mod_remove(Mod *m)
{
    char from[640], to[640], n[120]; if (!mod_root(from, sizeof from, m->file)) return 0;
    if (m->dir == 1) {
        if (!mod_root(to, sizeof to, "deleted")) return 0;
        mod_mkdir(to); int free_ = 0;
        for (int i = 1; i < 1000 && !free_; i++) {
            if (i == 1) snprintf(n, sizeof n, "deleted/%s", m->file); else snprintf(n, sizeof n, "deleted/%s %d", m->file, i);
            if (!mod_root(to, sizeof to, n)) return 0;
#ifdef _WIN32
            wchar_t a[700], b[700]; if (!MultiByteToWideChar(CP_UTF8, 0, from, -1, a, 700) || !MultiByteToWideChar(CP_UTF8, 0, to, -1, b, 700)) return 0;
            if (GetFileAttributesW(b) != INVALID_FILE_ATTRIBUTES) continue;
            free_ = 1; MoveFileW(a, b);
#else
            struct stat s; if (!lstat(to, &s)) continue;
            free_ = 1; rename(from, to);
#endif
        }
    } else {
#ifdef _WIN32
        wchar_t w[700]; if (MultiByteToWideChar(CP_UTF8, 0, m->path, -1, w, 700)) { SetFileAttributesW(w, FILE_ATTRIBUTE_NORMAL); _wremove(w); }
#else
        remove(m->path);
#endif
    }
    return !mod_stamp(m->path);
}
/* "modtog", "modfold", "modkeys", "moddel", "modadd" (name, then the text), "modset" (name, setting, value): a line each in the body */
static const char *mods_request(const char *req, const char *body)
{
    char id[64], p[640], n[80]; const char *e = strchr(body, '\n'); size_t k = e ? (size_t)(e - body) : strlen(body); Mod *m = NULL; int a;
    snprintf(id, sizeof id, "%.*s", (int)(k > 60 ? 60 : k), body);
    for (int i = 0; i < g_nmod; i++) if (g_mod[i].stamp && !strcmp(g_mod[i].id, id)) m = &g_mod[i];
    if (!strncmp(req, "modfolder", 9)) {
        mods_files(); if (!mod_root(p, sizeof p, "")) return "There is no folder on this device.";
#ifdef __APPLE__
        UiStr u = { NULL, 0, 0 }; ui_add(&u, "file://"); for (const unsigned char *c = (const unsigned char *)p; *c; c++) if ((*c >= 'a' && *c <= 'z') || (*c >= 'A' && *c <= 'Z') || (*c >= '0' && *c <= '9') || strchr("/-_.", *c)) ui_raw(&u, (const char *)c, 1); else ui_add(&u, "%%%02X", *c);
        plat_open_url(u.s); free(u.s);
#else
        plat_open_url(p);
#endif
    } else if (!strncmp(req, "modhelp", 7)) up_open("https://github.com/gigachadtrey/clockwise-modded/blob/main/mods/README.md");
    else if (!strncmp(req, "modsee", 6)) mods_see(id);
    else if (!strncmp(req, "modunlog", 8)) { int k = 0; for (int i = 0; i < g_mod_logn; i++) if (id[0] && strcmp(g_mod_log[i].mod, id)) g_mod_log[k++] = g_mod_log[i]; g_mod_logn = k; }       /* (without a name: all of it) */
    else if (!strncmp(req, "modreload", 9)) { for (int i = 0; i < g_nmod; i++) { mod_close(&g_mod[i]); g_mod[i].stamp = 0; } mods_files(); mods_scan(); }
    else if (sscanf(req, "modex %d", &a) == 1 && a >= 0 && a < MOD_EXAMPLES) {
        mods_files(); snprintf(n, sizeof n, "%s.%s", MOD_EXAMPLE[a].name, MOD_EXAMPLE[a].ext);
        if (!mod_root(p, sizeof p, n) || (!mod_stamp(p) && !mod_write(p, (const char *)MOD_EXAMPLE[a].d, MOD_EXAMPLE[a].n))) return "The mod could not be saved.";
        mods_scan();
    } else if (!strncmp(req, "modadd", 6)) {
        size_t l = strlen(id), len; int zip = l > 4 && mod_ends(id, ".zip"); if (l > 4 && (zip || mod_ends(id, ".lua"))) id[l - 4] = 0;
        if (!mod_plain(id)) return "The name of a mod may only have letters, digits, spaces and - _ . ( ).";
        if (!e) return "The file is empty.";
        for (int i = 0; i < g_nmod; i++) if (g_mod[i].stamp && !strcmp(g_mod[i].id, id) && g_mod[i].dir != (zip ? 2 : 0)) return "There is another mod with that name already. Delete that one first.";
        unsigned char *d = ui_unb64(e + 1, &len); int ok = 0;
        if (zip) { char home[256]; if (len >= MOD_ZIP || !len || !zip_home(d, len, home)) { free(d); return len >= MOD_ZIP ? "That zip is too big (32 MB at most)." : "That zip is not a mod: there is no main.lua in it."; } }
        else if (len >= MOD_FILE || !len || memchr(d, 0, len)) { free(d); return "That is not a mod (a .zip with a main.lua in it, or a .lua file)."; }
        mods_files(); snprintf(n, sizeof n, "%s.%s", id, zip ? "zip" : "lua"); if (mod_root(p, sizeof p, n)) ok = mod_write(p, (const char *)d, len);
        free(d); if (!ok) return "The mod could not be saved.";
        for (int i = 0; i < g_nmod; i++) if (!strcmp(g_mod[i].id, id)) m = &g_mod[i];
        if (!m || !m->stamp) { Mod t; wchar_t key[64]; snprintf(t.id, sizeof t.id, "%s", id); mod_key(&t, key); ini_put(L"Mods", key, 1); if (m) m->on = 1; }       /* a new one starts, one that was switched off stays off */
        mods_scan();
        for (int i = 0; i < g_nmod; i++) if (g_mod[i].stamp && !strcmp(g_mod[i].id, id)) m = &g_mod[i];
        if (m && m->on && m->name[0]) for (int i = 0; i < g_nmod; i++) {        /* an older version under another file name: not both at once */
            Mod *o = &g_mod[i]; if (o == m || !o->stamp || !o->on || strcmp(o->name, m->name)) continue;
            wchar_t key[64]; mod_key(o, key); ini_put(L"Mods", key, o->on = 0); mod_close(o); o->stop = 0; o->err[0] = 0; mod_manifest(o); mod_drop(o);
            mod_logs(o->id, "switched off: another version of it was added");
        }
    } else if (!m) return NULL;
    else if (!strncmp(req, "modfold", 7)) { wchar_t key[64]; mod_key(m, key); m->fold = !m->fold; ini_put(L"ModsFold", key, m->fold); }
    else if (!strncmp(req, "modkeys", 7)) { wchar_t key[64]; mod_key(m, key); m->keys = !m->keys; ini_put(L"ModsKeys", key, m->keys); }
    else if (!strncmp(req, "modtog", 6)) {
        wchar_t key[64]; mod_key(m, key); m->on = !m->on; ini_put(L"Mods", key, m->on);
        mod_close(m); m->stop = 0; m->err[0] = 0; if (m->on) mod_open(m); else { mod_manifest(m); mod_drop(m); }
    } else if (!strncmp(req, "moddel", 6)) {
        static char msg[300]; wchar_t key[64]; mod_key(m, key); mod_close(m); snprintf(n, sizeof n, "%s", m->file);
        m->keys = m->keyed = 0; ini_put(L"ModsKeys", key, 0);        /* (another one with this name has to ask again) */
        m->on = 0; m->stop = 0; m->err[0] = 0;                      /* whatever happens: it does not start again by itself */
        if (!mod_remove(m)) { ini_put(L"Mods", key, 0); mod_manifest(m); mod_drop(m); snprintf(msg, sizeof msg, "%s could not be deleted: another program has it open, or it is write-protected. It is switched off.", n); return msg; }
        m->stamp = 0; mods_scan();
        if (m->stamp) { ini_put(L"Mods", key, 0); snprintf(msg, sizeof msg, "%s is deleted. There was a second copy of this mod (%s): it is switched off, and you can delete it too.", n, m->file); return msg; }
        int built = 0; for (int i = 0; i < MOD_EXAMPLES; i++) built |= MOD_EXAMPLE[i].built && !strcmp(MOD_EXAMPLE[i].name, m->id);
        m->on = !built; ini_put(L"Mods", key, m->on);               /* (put there again some day, it starts) */
    } else if (!strncmp(req, "modset", 6) && e) {
        const char *v = strchr(e + 1, '\n'); if (!v || !mod_begin(m, "set")) return NULL;
        lua_pushlstring(m->L, e + 1, (size_t)(v - e - 1)); lua_pushstring(m->L, v + 1); mod_run(m, 2, 0, MOD_FUEL);
        if (mod_begin(m, "save")) mod_run(m, 0, 0, MOD_FUEL);
    }
    return NULL;
}
