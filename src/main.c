/*
 * Clockwise & family -- desktop pets for Windows.
 * This file is only the Windows side: windows, drawing, the speech bubbles, menus, the tray icon, input, timing,
 * the blood layer and sounds. Everything the pets do lives in core.h (shared with the headless test).
 *
 *   Right-click a pet (or the tray icon) for the menu: friends, hanging out, accessories, gun, physics toys, size, bye.
 *   Click = poke, drag = pick up (throw by letting go mid-swing), rub over the head = pet, double-click = hop.
 *   Settings, outfits and physics toys are saved in %APPDATA%\ClockwiseFamily\settings.ini.
 */
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <dwmapi.h>
#include <commdlg.h>
#include <mmsystem.h>
#include <wininet.h>
#include <stdint.h>
typedef HWND Window;
#define CW_CURSOR_GRAB 1
#define CW_BIG_CANVAS 1
#define CW_ROPE 1
#define CW_ROPE_RASTER 1
#define CW_AI 1
#define CW_MODS 1
#define CW_ASSET cw_asset()
static const char *cw_asset(void);
#include "core.h"
#include "ui.h"
#include "httpd.h"

/* ------------------------------------------------------------------ Discord Rich Presence */
#define DISCORD_IPC_MAX 4096
#ifndef CW_VERSION
#define CW_VERSION ""      /* release builds: -DCW_VERSION="1.9", from the tag */
#endif
#define WM_TRAY (WM_APP + 1)

/* ------------------------------------------------------------------ the art: built into the exe (resource 100) */
const unsigned char *cw_z;
static uint32_t crc32_of(const unsigned char *d, size_t n)
{
    static uint32_t t[256];
    if (!t[1]) for (uint32_t i = 0; i < 256; i++) { uint32_t c = i; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; t[i] = c; }
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) c = t[(c ^ d[i]) & 255] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}
/* validates a "CWDAT1" blob (16-byte header + deflate data) and points cw_z at the data */
static int adopt_art(const unsigned char *d, size_t n, int copy)
{
    if (n < 16 || memcmp(d, "CWDAT1", 6)) return 0;
    uint32_t len, crc; memcpy(&len, d + 8, 4); memcpy(&crc, d + 12, 4);
    if (len != CW_Z_LEN || crc != CW_Z_CRC || n < 16 + (size_t)len || crc32_of(d + 16, len) != crc) return 0;
    if (copy) { unsigned char *b = (unsigned char *)malloc(len); if (!b) return 0; memcpy(b, d + 16, len); cw_z = b; }
    else cw_z = d + 16;
    return 1;
}
const unsigned char *cw_blob(int i, unsigned long *len)      /* the other characters' pixels: resources 101.. (app.rc) */
{
    HRSRC r = FindResourceW(NULL, MAKEINTRESOURCEW(101 + i), MAKEINTRESOURCEW(10));
    HGLOBAL g = r ? LoadResource(NULL, r) : NULL;
    if (!g) return NULL;
    *len = SizeofResource(NULL, r);
    return (const unsigned char *)LockResource(g);
}
static int load_art(void)
{
    /* 1: the art is built into the exe as resource 100 (RCDATA) - the normal case */
    HRSRC r = FindResourceW(NULL, MAKEINTRESOURCEW(100), MAKEINTRESOURCEW(10));
    if (r) {
        HGLOBAL g = LoadResource(NULL, r); DWORD sz = SizeofResource(NULL, r);
        if (g && adopt_art((const unsigned char *)LockResource(g), sz, 0)) return 1;
    }
    /* 2: otherwise a Clockwise.dat next to the exe (older builds) */
    wchar_t path[MAX_PATH + 32];
    DWORD n = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (!n || n >= MAX_PATH) return 0;
    wchar_t *slash = wcsrchr(path, L'\\');
    wcscpy(slash ? slash + 1 : path, L"Clockwise.dat");
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return 0;
    DWORD sz = GetFileSize(f, NULL), got = 0; int ok = 0;
    unsigned char *buf = sz != INVALID_FILE_SIZE && sz < (64u << 20) ? (unsigned char *)malloc(sz) : NULL;
    if (buf && ReadFile(f, buf, sz, &got, NULL) && got == sz && adopt_art(buf, sz, 0)) ok = 1; else free(buf);
    CloseHandle(f);
    return ok;
}
#define TIMER_ID 1

typedef struct {
    HWND wnd, bub;
    HDC dc; HBITMAP dib, old; uint32_t *bits; int dw, dh;       /* the pet's picture */
    int shown_w, shown_h; uint32_t *shown_bits;                 /* what of it is on the screen */
    HDC b_dc; HBITMAP b_dib, b_old;                             /* its speech bubble */
    UINT dpi;
} PetWin;
#define PW(p) ((PetWin *)(p)->pdat)

static HINSTANCE g_inst;
static HWND g_ctl;
static UINT g_taskbar_created;
static NOTIFYICONDATAW g_nid;
static DWORD g_pid;
static int g_quit;
static int g_firing, g_fire_t; static HWND g_fire_wnd;

/* ------------------------------------------------------------------ settings.ini */
static wchar_t g_ini[MAX_PATH];
static void settings_init(void)
{
    wchar_t dir[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"APPDATA", dir, MAX_PATH);
    if (!n || n >= MAX_PATH - 40) { g_ini[0] = 0; return; }
    wcscat(dir, L"\\ClockwiseFamily");
    CreateDirectoryW(dir, NULL);
    wcscpy(g_ini, dir); wcscat(g_ini, L"\\settings.ini");
}
static int ini_get(const wchar_t *sec, const wchar_t *key, int def) { return g_ini[0] ? (int)GetPrivateProfileIntW(sec, key, def, g_ini) : def; }
static void ini_put(const wchar_t *sec, const wchar_t *key, int v)
{
    if (!g_ini[0]) return;
    wchar_t b[32]; swprintf(b, 32, L"%d", v);
    WritePrivateProfileStringW(sec, key, b, g_ini);
}
static void ini_gets(const wchar_t *sec, const wchar_t *key, wchar_t *out, int cap)
{
    out[0] = 0;
    if (g_ini[0]) GetPrivateProfileStringW(sec, key, L"", out, cap, g_ini);
}
static void ini_puts(const wchar_t *sec, const wchar_t *key, const wchar_t *v) { if (g_ini[0]) WritePrivateProfileStringW(sec, key, v, g_ini); }

static int plat_custom_file(int slot, char *path, int cap)
{
    if (!g_ini[0]) return 0;
    wchar_t w[MAX_PATH]; wcscpy(w, g_ini);
    wchar_t *cut = wcsrchr(w, L'\\'); if (!cut) return 0;
    swprintf(cut + 1, (size_t)(MAX_PATH - (cut + 1 - w)), L"custom%d.cwc", slot);
    return WideCharToMultiByte(CP_UTF8, 0, w, -1, path, cap, NULL, NULL) > 0;
}
/* the settings and character creator window: Edge in app mode, or whatever opens web pages */
/* the settings window's program (Rust) only starts on Windows 10 and later; before that its page opens in the browser */
static int win10(void) { HMODULE u = GetModuleHandleW(L"user32.dll"); return u && GetProcAddress(u, "GetDpiForWindow") != NULL; }
/* the egui window (studio/), if ClockwiseStudio.exe is next to us; 0 = it is not */
static int open_egui(const wchar_t *url)
{
    static HANDLE running;
    if (running && WaitForSingleObject(running, 0) == WAIT_TIMEOUT) {
        HWND h = FindWindowW(NULL, L"Clockwise Settings");
        g_ui_front++;
        if (h) { if (IsIconic(h)) ShowWindow(h, SW_RESTORE); SetForegroundWindow(h); }
        return 1;
    }
    wchar_t exe[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
    if (!n || n >= MAX_PATH - 24) return 0;
    wchar_t *cut = wcsrchr(exe, L'\\');
    if (!cut || !win10()) return 0;
    wcscpy(cut + 1, L"ClockwiseStudio.exe");
    STARTUPINFOW si; PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof si); si.cb = sizeof si;
    SetEnvironmentVariableW(L"CLOCKWISE_URL", url);
    BOOL ok = CreateProcessW(exe, NULL, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    SetEnvironmentVariableW(L"CLOCKWISE_URL", NULL);
    if (!ok) return 0;
    if (running) CloseHandle(running);
    running = pi.hProcess;
    CloseHandle(pi.hThread);
    return 1;
}
static void open_studio(void)
{
    const char *url = cw_http_start();
    if (!url) return;
    wchar_t w[128], args[160];
    MultiByteToWideChar(CP_UTF8, 0, url, -1, w, 128);
    if (open_egui(w)) return;
    swprintf(args, 160, L"--app=%ls", w);
    if ((INT_PTR)ShellExecuteW(NULL, L"open", L"msedge.exe", args, NULL, SW_SHOWNORMAL) <= 32)
        ShellExecuteW(NULL, L"open", w, NULL, NULL, SW_SHOWNORMAL);
}

/* ------------------------------------------------------------------ screens */
static UINT monitor_dpi(HMONITOR m)
{
    UINT x = 96, y = 96;
    static HRESULT (WINAPI *dpi)(HMONITOR, int, UINT *, UINT *); static int looked;            /* not there before Windows 8.1 */
    if (!looked) { looked = 1; HMODULE sh = LoadLibraryW(L"shcore.dll"); if (sh) dpi = (HRESULT (WINAPI *)(HMONITOR, int, UINT *, UINT *))(void *)GetProcAddress(sh, "GetDpiForMonitor"); }
    if (dpi && SUCCEEDED(dpi(m, 0, &x, &y)) && x >= 48) return x;   /* per-monitor DPI awareness comes from app.manifest */
    HDC dc = GetDC(NULL); x = (UINT)GetDeviceCaps(dc, LOGPIXELSX); ReleaseDC(NULL, dc);
    return x ? x : 96;
}
static int plat_mon_at(double x, double y, int work[4], int mon[4])
{
    POINT c = { (LONG)floor(x), (LONG)floor(y) }; HMONITOR m = MonitorFromPoint(c, MONITOR_DEFAULTTONULL); MONITORINFO i; i.cbSize = sizeof i;
    if (!m || !GetMonitorInfoW(m, &i)) return 0;
    work[0] = i.rcWork.left; work[1] = i.rcWork.top; work[2] = i.rcWork.right; work[3] = i.rcWork.bottom;
    mon[0] = i.rcMonitor.left; mon[1] = i.rcMonitor.top; mon[2] = i.rcMonitor.right; mon[3] = i.rcMonitor.bottom; return 1;
}
/* his screen: work area (without the taskbar), its whole rectangle and its scale */
static void plat_pet_monitor(Pet *p)
{
    POINT c = { (LONG)p->px, (LONG)(p->py - 60 * p->s) };
    HMONITOR m = MonitorFromPoint(c, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi; mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(m, &mi)) {
        p->work_l = mi.rcWork.left; p->work_t = mi.rcWork.top; p->work_r = mi.rcWork.right; p->work_b = mi.rcWork.bottom;
        p->mon_l = mi.rcMonitor.left; p->mon_t = mi.rcMonitor.top; p->mon_r = mi.rcMonitor.right; p->mon_b = mi.rcMonitor.bottom;
    }
    UINT d = monitor_dpi(m);
    if (!p->pdat) { p->dpi_k = d / 96.0; return; }                 /* spawning: rescale() follows */
    if (d != PW(p)->dpi) { PW(p)->dpi = d; p->dpi_k = d / 96.0; rescale(p); }
}

/* ------------------------------------------------------------------ other apps' windows */
static int win_bounds(HWND h, RECT *r)
{
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_EXTENDED_FRAME_BOUNDS, r, sizeof(*r)))) return 1;
    return GetWindowRect(h, r) != 0;
}
static int win_usable(HWND h)
{
    if (!IsWindow(h) || !IsWindowVisible(h) || IsIconic(h)) return 0;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(h, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked) return 0;
    return 1;
}
static int win_rect(Window w, int *x0, int *yt, int *x1, int *yb)
{
    RECT r;
    if (!w || !win_usable(w) || !win_bounds(w, &r)) return 0;
    *x0 = r.left; *yt = r.top; *x1 = r.right; *yb = r.bottom;
    return 1;
}
static BOOL CALLBACK enum_wins(HWND h, LPARAM lp)             /* EnumWindows goes top to bottom */
{
    (void)lp;
    if (!win_usable(h)) return TRUE;
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    if (pid == g_pid) return TRUE;
    wchar_t cls[64]; cls[0] = 0; GetClassNameW(h, cls, 64);
    if (!wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !wcscmp(cls, L"Shell_TrayWnd") || !wcscmp(cls, L"Shell_SecondaryTrayWnd"))
        return TRUE;
    LONG ex = GetWindowLongW(h, GWL_EXSTYLE);
    if ((ex & WS_EX_LAYERED) && (ex & WS_EX_TRANSPARENT)) return TRUE;      /* click-through overlays */
    RECT r;
    if (!win_bounds(h, &r) || r.right - r.left < 40 || r.bottom - r.top < 30) return TRUE;
    int is_plat = !(ex & WS_EX_TOOLWINDOW) && GetWindowTextLengthW(h) > 0;
    /* a maximised/fullscreen window covers the whole screen: never a platform (he would stand on the screen top) */
    plats_window(h, r.left, r.top, r.right, r.bottom, is_plat);
    return TRUE;
}
static void plat_win_nudge(Window w, int dx, int dy, int dw, int dh)
{
    RECT r;
    if (!win_usable(w) || IsZoomed(w) || !GetWindowRect(w, &r)) return;
    SetWindowPos(w, NULL, r.left + dx, r.top + dy, r.right - r.left + dw, r.bottom - r.top + dh,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS | ((dw || dh) ? 0 : SWP_NOSIZE));
}
static void refresh_plats(void)
{
    plats_begin();
    EnumWindows(enum_wins, 0);
    RECT wa; if (SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0)) { work_l = wa.left; work_t = wa.top; work_r = wa.right; work_b = wa.bottom; }
}
#ifdef CW_MODS
static unsigned game_keys(void)      /* for cw.keys() of the mods: these nine and no others */
{
    static const int K[9] = { VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN, 'W', 'A', 'S', 'D', VK_SPACE }; unsigned b = 0;
    for (int i = 0; i < 9; i++) if (GetAsyncKeyState(K[i]) & 0x8000) b |= 1u << i;
    return b;
}
#endif
static void pointer_pos(int *x, int *y) { POINT c; GetCursorPos(&c); *x = c.x; *y = c.y; }
/* cursor grab (a friend leaps at the pointer and hangs from it / runs off with it) */
static void cursor_warp(int x, int y) { SetCursorPos(x, y); }
static int mouse_buttons(void) { return ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) ? 1 : 0) | ((GetAsyncKeyState(VK_RBUTTON) & 0x8000) ? 2 : 0); }

/* ------------------------------------------------------------------ drawing a pet */
static void ensure_dib(PetWin *w, int W, int H)
{
    int shrink = w->dib && (size_t)w->dw * w->dh > 2000000 && (size_t)W * H < (size_t)w->dw * w->dh / 4;        /* off the rope again: the whole screen is not needed any more */
    if (w->dib && W <= w->dw && H <= w->dh && !shrink) return;
    int nw = shrink || W > w->dw ? W + 64 : w->dw, nh = shrink || H > w->dh ? H + 64 : w->dh;
    if (w->dib) { SelectObject(w->dc, w->old); DeleteObject(w->dib); w->dib = NULL; }
    BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = nw; bi.bmiHeader.biHeight = -nh;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void *bits = NULL;
    w->dib = CreateDIBSection(w->dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!w->dib) { w->bits = NULL; w->dw = w->dh = 0; return; }
    w->old = (HBITMAP)SelectObject(w->dc, w->dib);
    w->bits = (uint32_t *)bits; w->dw = nw; w->dh = nh;
}
/* the window stays where it is and only d (left, top, right, bottom) of it is new */
static int ulw_part(HWND h, POINT *dst, SIZE *sz, HDC dc, BLENDFUNCTION *bf, const int d[4])
{
    POINT src = { 0, 0 }; RECT dirty = { d[0], d[1], d[2], d[3] }; UPDATELAYEREDWINDOWINFO info; memset(&info, 0, sizeof info);
    info.cbSize = sizeof info; info.pptDst = dst; info.psize = sz; info.hdcSrc = dc; info.pptSrc = &src; info.pblend = bf; info.dwFlags = ULW_ALPHA; info.prcDirty = &dirty;
    return UpdateLayeredWindowIndirect(h, &info) != 0;
}
static void plat_present(Pet *p, const uint32_t *bits, int W, int H, int x, int y, int alpha)
{
    PetWin *w = PW(p);
    if (!w || W <= 0 || H <= 0) return;
    ensure_dib(w, W, H);
    if (!w->bits) return;
    const int *d = g_pdirty; int part = d[2] > d[0] && d[3] > d[1] && w->shown_w == W && w->shown_h == H && w->shown_bits == w->bits;
    if (part) for (int r = d[1]; r < d[3]; r++) memcpy(w->bits + (size_t)r * w->dw + d[0], bits + (size_t)r * W + d[0], (size_t)(d[2] - d[0]) * 4);
    else for (int r = 0; r < H; r++) memcpy(w->bits + (size_t)r * w->dw, bits + (size_t)r * W, (size_t)W * 4);
    w->shown_w = W; w->shown_h = H; w->shown_bits = w->bits;
    GdiFlush();
    POINT dst = { x, y }, src = { 0, 0 }; SIZE sz = { W, H };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)(alpha < 0 ? 0 : alpha > 255 ? 255 : alpha), AC_SRC_ALPHA };
    if (!part || !ulw_part(w->wnd, &dst, &sz, w->dc, &bf, d)) UpdateLayeredWindow(w->wnd, NULL, &dst, &sz, w->dc, &src, 0, &bf, ULW_ALPHA);
}
static void plat_move(Pet *p, int x, int y)
{
    PetWin *w = PW(p);
    if (!w) return;
    POINT dst = { x, y };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)p->alpha, AC_SRC_ALPHA };
    UpdateLayeredWindow(w->wnd, NULL, &dst, NULL, NULL, NULL, 0, &bf, ULW_ALPHA);
}

/* ------------------------------------------------------------------ speech bubbles */
static void plat_bubble_place(Pet *p)
{
    PetWin *w = PW(p);
    if (!w || p->b_life <= 0 || !w->b_dib) return;
    double hx, hy; head_center(p, &hx, &hy);
    hy -= FS(p)->head_top10 * 0.1 * p->s + bubble_lift(p);
    int x = (int)lround(hx - p->b_w / 2.0), y = (int)lround(hy - p->b_h - 2 * p->s);
    if (x < p->work_l) x = p->work_l;
    if (x + p->b_w > p->work_r) x = p->work_r - p->b_w;
    if (y < p->work_t) y = p->work_t;
    POINT dst = { x, y }, sp = { 0, 0 }; SIZE sz = { p->b_w, p->b_h };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, (BYTE)p->alpha, AC_SRC_ALPHA };
    UpdateLayeredWindow(w->bub, NULL, &dst, &sz, w->b_dc, &sp, 0, &bf, ULW_ALPHA);
}
static void plat_bubble_hide(Pet *p) { if (PW(p)) ShowWindow(PW(p)->bub, SW_HIDE); }

/* ------------------------------------------------------------------ Discord Rich Presence IPC */
/* Discord IPC frame: 4-byte LE opcode, 4-byte LE length, then JSON.
   Opcodes: 0 handshake, 1 frame, 2 close, 3 ping, 4 pong.
   Flow: connect to \\.\pipe\discord-ipc-N, send handshake, wait for the READY frame,
   only then send SET_ACTIVITY. Pings must be answered with pongs. */
static HANDLE g_discord_pipe = INVALID_HANDLE_VALUE;
static int g_discord_state;                      /* 0 = offline, 1 = handshake sent, 2 = ready */
static int g_discord_assets = 1;                 /* use the app's "clockwise" art asset if Discord accepts it */
static ULONGLONG g_discord_retry_at, g_discord_handshake_at, g_discord_last_set, g_discord_start_ms;
static unsigned char g_discord_rx[DISCORD_IPC_MAX];
static int g_discord_rxlen;

static const char *discord_client_id(void)
{
    const char *e = getenv("CLOCKWISE_DISCORD_CLIENT_ID");
    return (e && *e) ? e : "1586507911167737905";
}

/* Optional trace when CLOCKWISE_DISCORD_LOG is set to a file path: helps diagnose why Discord ignores us. */
static void discord_log(const char *what, const char *detail)
{
    const char *path = getenv("CLOCKWISE_DISCORD_LOG");
    if (!path || !*path) return;
    FILE *f = fopen(path, "a");
    if (!f) return;
    fprintf(f, "[%llu] %s%s%s\n", (unsigned long long)GetTickCount64(),
            what, detail ? ": " : "", detail ? detail : "");
    fclose(f);
}

static int discord_send(int op, const char *json)
{
    if (g_discord_pipe == INVALID_HANDLE_VALUE) return 0;
    size_t len = strlen(json);
    unsigned char hdr[8];
    uint32_t o = (uint32_t)op, l = (uint32_t)len;
    memcpy(hdr, &o, 4); memcpy(hdr + 4, &l, 4);
    DWORD written = 0;
    if (!WriteFile(g_discord_pipe, hdr, 8, &written, NULL) || written != 8) return 0;
    if (!WriteFile(g_discord_pipe, json, (DWORD)len, &written, NULL) || written != len) return 0;
    return 1;
}

static void discord_close(void)
{
    if (g_discord_pipe != INVALID_HANDLE_VALUE) CloseHandle(g_discord_pipe);
    g_discord_pipe = INVALID_HANDLE_VALUE;
    g_discord_state = 0;
    g_discord_rxlen = 0;
}

/* a button under the status. (Discord shows it to everybody else, not on your own profile) */
#define DISCORD_BUTTONS "\"buttons\":[{\"label\":\"Download\",\"url\":\"https://github.com/gigachadtrey/clockwise-modded/releases\"}]"
static void discord_send_activity(void)
{
    if (!g_discord_start_ms) {
        FILETIME ft; GetSystemTimeAsFileTime(&ft);
        ULARGE_INTEGER u; u.LowPart = ft.dwLowDateTime; u.HighPart = ft.dwHighDateTime;
        g_discord_start_ms = (u.QuadPart - 116444736000000000ULL) / 10000ULL;   /* unix epoch ms */
    }
    char json[DISCORD_IPC_MAX];
    if (g_discord_assets)
        snprintf(json, sizeof json,
            "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":%lu,\"activity\":{"
            "\"state\":\"Playing with desktop pets\",\"details\":\"Clockwise & family\","
            "\"assets\":{\"large_image\":\"clockwise\",\"large_text\":\"Clockwise\"},"
            "\"timestamps\":{\"start\":%llu},\"instance\":false," DISCORD_BUTTONS "}},\"nonce\":\"cw-1\"}",
            (unsigned long)g_pid, (unsigned long long)g_discord_start_ms);
    else
        snprintf(json, sizeof json,
            "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":%lu,\"activity\":{"
            "\"state\":\"Playing with desktop pets\",\"details\":\"Clockwise & family\","
            "\"timestamps\":{\"start\":%llu},\"instance\":false," DISCORD_BUTTONS "}},\"nonce\":\"cw-1\"}",
            (unsigned long)g_pid, (unsigned long long)g_discord_start_ms);
    g_discord_last_set = GetTickCount64();
    if (!discord_send(1, json)) { discord_log("activity send failed", NULL); discord_close(); }
}

static int discord_connect(void)
{
    for (int i = 0; i < 10; i++) {
        wchar_t path[64];
        swprintf(path, 64, L"\\\\.\\pipe\\discord-ipc-%d", i);
        HANDLE p = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
        if (p == INVALID_HANDLE_VALUE || !p) continue;
        g_discord_pipe = p;
        g_discord_rxlen = 0;
        g_discord_state = 1;
        char json[128];
        snprintf(json, sizeof json, "{\"v\":1,\"client_id\":\"%s\"}", discord_client_id());
        if (!discord_send(0, json)) { discord_close(); continue; }
        g_discord_handshake_at = GetTickCount64();
        { char w[24]; snprintf(w, sizeof w, "pipe %d", i); discord_log("connected, handshake sent", w); }
        return 1;
    }
    return 0;
}

static void discord_frame(uint32_t op, char *msg)
{
    if (op == 3) { if (!discord_send(4, msg)) discord_close(); return; }   /* ping -> pong */
    if (op == 2) { discord_log("closed by Discord", msg); discord_close(); return; }
    if (op != 1) return;                                                   /* frame (READY / command replies) */
    if (strstr(msg, "\"READY\"")) {
        g_discord_state = 2;
        discord_log("ready", NULL);
        discord_send_activity();
        return;
    }
    if (g_discord_state == 1) {           /* handshake refused (e.g. invalid client id) or unexpected reply */
        discord_log("handshake error", msg);
        discord_close();
        return;
    }
    if (strstr(msg, "\"evt\":\"ERROR\"") || strstr(msg, "\"evt\": \"ERROR\"")) {
        discord_log("activity error", msg);
        if (g_discord_assets) { g_discord_assets = 0; discord_send_activity(); }   /* no art asset on the app: text only */
        return;
    }
    /* SET_ACTIVITY replies echo the accepted activity. If our large_image is missing from the echo,
       the Discord app has no art asset saved under that name (Discord silently drops images it doesn't
       know) - resend once without assets so the presence still says something useful. */
    if (g_discord_assets && strstr(msg, "SET_ACTIVITY") && strstr(msg, "\"application_id\"") &&
        !strstr(msg, "\"large_image\"")) {
        discord_log("asset dropped by Discord, resending without it", NULL);
        g_discord_assets = 0;
        discord_send_activity();
    }
}

/* Non-blocking read of Discord's replies: answers pings, catches close/ERROR frames and READY. */
static void discord_poll(void)
{
    while (g_discord_pipe != INVALID_HANDLE_VALUE) {
        DWORD avail = 0;
        if (!PeekNamedPipe(g_discord_pipe, NULL, 0, NULL, &avail, NULL)) { discord_close(); return; }
        if (!avail) break;
        DWORD room = (DWORD)(sizeof g_discord_rx - (size_t)g_discord_rxlen);
        if (!room) { discord_close(); return; }
        DWORD want = avail < room ? avail : room, got = 0;
        if (!ReadFile(g_discord_pipe, g_discord_rx + g_discord_rxlen, want, &got, NULL) || !got) { discord_close(); return; }
        g_discord_rxlen += (int)got;
        int off = 0;
        while (g_discord_rxlen - off >= 8) {
            uint32_t op = 0, len = 0;
            memcpy(&op, g_discord_rx + off, 4);
            memcpy(&len, g_discord_rx + off + 4, 4);
            if (len > sizeof g_discord_rx - 8) { discord_close(); return; }
            if ((uint32_t)(g_discord_rxlen - off - 8) < len) break;
            char msg[DISCORD_IPC_MAX];
            memcpy(msg, g_discord_rx + off + 8, len);
            msg[len] = 0;
            off += 8 + (int)len;
            discord_frame(op, msg);
        }
        if (g_discord_pipe == INVALID_HANDLE_VALUE) return;
        if (off) { memmove(g_discord_rx, g_discord_rx + off, (size_t)(g_discord_rxlen - off)); g_discord_rxlen -= off; }
    }
}

static void discord_init(void)
{
    g_discord_retry_at = 0;
}

static void discord_shutdown(void)
{
    discord_close();
}

static void discord_tick(void)
{
    if (!g_discord_on) { discord_close(); g_discord_retry_at = 0; return; }   /* closing clears the status */
    ULONGLONG now = GetTickCount64();
    if (g_discord_pipe == INVALID_HANDLE_VALUE) {
        if (now < g_discord_retry_at) return;
        if (!discord_connect()) { g_discord_retry_at = now + 3000; return; }
        return;                                   /* wait for READY on a later tick */
    }
    discord_poll();
    if (g_discord_pipe == INVALID_HANDLE_VALUE) { g_discord_retry_at = now + 3000; return; }
    if (g_discord_state == 1 && now - g_discord_handshake_at > 5000) {
        discord_log("handshake timed out", NULL);
        discord_close();
        g_discord_retry_at = now + 3000;
        return;
    }
    if (g_discord_state == 2 && now - g_discord_last_set >= 15000)
        discord_send_activity();                  /* periodic refresh */
}

static void plat_say(Pet *p, const wchar_t *text, int ticks)
{
    PetWin *w = PW(p);
    if (!w) return;
    double k = w->dpi / 96.0, fs = g_size < 0.9 ? 0.9 : (g_size > 1.2 ? 1.2 : g_size);
    HFONT font = CreateFontW(-(int)lround(13.0 * k * fs), 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    if (!w->b_dc) w->b_dc = CreateCompatibleDC(NULL);
    HFONT of = (HFONT)SelectObject(w->b_dc, font);
    RECT tr = { 0, 0, (LONG)(190 * k), 0 };
    DrawTextW(w->b_dc, text, -1, &tr, DT_CALCRECT | DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
    int padx = (int)lround(10 * k), pady = (int)lround(5 * k), tail = (int)lround(9 * k), m = 2;
    int bw = tr.right + 2 * padx, bh = tr.bottom + 2 * pady;
    if (bw < (int)(34 * k)) bw = (int)(34 * k);
    int W = bw + 2 * m, H = bh + tail + 2 * m;
    if (w->b_dib) { SelectObject(w->b_dc, w->b_old); DeleteObject(w->b_dib); w->b_dib = NULL; }
    BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth = W; bi.bmiHeader.biHeight = -H;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    uint32_t *bits;
    w->b_dib = CreateDIBSection(NULL, &bi, DIB_RGB_COLORS, (void **)&bits, NULL, 0);
    if (!w->b_dib) { SelectObject(w->b_dc, of); DeleteObject(font); return; }
    w->b_old = (HBITMAP)SelectObject(w->b_dc, w->b_dib);
    for (int i = 0; i < W * H; i++) bits[i] = 0x00FFFFFFu;
    SetBkMode(w->b_dc, TRANSPARENT);
    SetTextColor(w->b_dc, RGB(34, 30, 42));
    RECT dr = { m + padx, m + pady, m + padx + tr.right, m + pady + tr.bottom };
    if (bw > tr.right + 2 * padx) { dr.left = m + (bw - tr.right) / 2; dr.right = dr.left + tr.right; }
    DrawTextW(w->b_dc, text, -1, &dr, DT_WORDBREAK | DT_CENTER | DT_NOPREFIX);
    GdiFlush();
    SelectObject(w->b_dc, of); DeleteObject(font);
    bubble_shape(bits, W, H, m, bw, bh, k);
    p->b_w = W; p->b_h = H; p->b_life = ticks * 3;     /* bubbles stay three times as long */
    plat_bubble_place(p);
    ShowWindow(w->bub, SW_SHOWNOACTIVATE);
}

/* ------------------------------------------------------------------ pet windows */
static LRESULT CALLBACK pet_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp);
static void plat_pet_create(Pet *p)
{
    PetWin *w = (PetWin *)calloc(1, sizeof(PetWin));
    p->pdat = w;
    POINT c = { (LONG)p->px, (LONG)p->py };
    w->dpi = monitor_dpi(MonitorFromPoint(c, MONITOR_DEFAULTTOPRIMARY));
    HDC sdc = GetDC(NULL); w->dc = CreateCompatibleDC(sdc); ReleaseDC(NULL, sdc);
    w->wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | (p->who >= GHOST0 ? WS_EX_TRANSPARENT : 0),
                             L"ClockwiseFamilyPet", p->who >= GHOST0 ? L"" : CHARS[p->who].name, WS_POPUP, 0, 0, 10, 10, NULL, NULL, g_inst, p);
    w->bub = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                             L"ClockwiseFamilyBubble", L"", WS_POPUP, 0, 0, 10, 10, w->wnd, NULL, g_inst, NULL);
    p->wnd = w->wnd; p->bub = w->bub;
    ShowWindow(w->wnd, SW_SHOWNOACTIVATE);
}
/* a picture in the air that can be clicked (mods) */
static int plat_button(void) { return (GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) & 0x8000) != 0; }
static void plat_ghost_top(Pet *p) { PetWin *w = PW(p); if (w && w->wnd) SetWindowPos(w->wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE); }
static void plat_ghost_touch(Pet *p, int on)
{
    PetWin *w = PW(p); if (!w) return; LONG_PTR ex = GetWindowLongPtrW(w->wnd, GWL_EXSTYLE);
    SetWindowLongPtrW(w->wnd, GWL_EXSTYLE, on ? ex & ~(LONG_PTR)WS_EX_TRANSPARENT : ex | WS_EX_TRANSPARENT);
}
static void plat_pet_destroy(Pet *p)
{
    PetWin *w = PW(p);
    if (!w) return;
    if (g_fire_wnd == w->wnd) { g_firing = 0; g_fire_wnd = NULL; }
    if (GetCapture() == w->wnd) ReleaseCapture();
    DestroyWindow(w->bub); DestroyWindow(w->wnd);
    if (w->dib) { SelectObject(w->dc, w->old); DeleteObject(w->dib); }
    DeleteDC(w->dc);
    if (w->b_dib) { SelectObject(w->b_dc, w->b_old); DeleteObject(w->b_dib); }
    if (w->b_dc) DeleteDC(w->b_dc);
    free(w); p->pdat = NULL;
}
static Pet *pet_of(HWND h)
{
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && g_pets[i].pdat && PW(&g_pets[i])->wnd == h) return &g_pets[i];
    return NULL;
}
static void plat_quit(void) { g_quit = 1; PostQuitMessage(0); }

#include "ai_win.h"

/* ------------------------------------------------------------------ blood layer: a click-through window per screen */
typedef struct { int used, idle; RECT rc; HWND wnd; HDC dc; HBITMAP dib, old; uint32_t *bits; Blood *b; } Gore;
#define MAX_GORE 6
static Gore g_gore[MAX_GORE];

static void gore_present(Gore *g, const int r[4])
{
    POINT dst = { g->rc.left, g->rc.top }, src = { 0, 0 };
    SIZE sz = { g->rc.right - g->rc.left, g->rc.bottom - g->rc.top };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    RECT dirty = { r[0], r[1], r[2], r[3] };
    UPDATELAYEREDWINDOWINFO info;
    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info); info.pptDst = &dst; info.psize = &sz; info.hdcSrc = g->dc; info.pptSrc = &src;
    info.pblend = &bf; info.dwFlags = ULW_ALPHA; info.prcDirty = &dirty;
    GdiFlush();
    if (!UpdateLayeredWindowIndirect(g->wnd, &info)) UpdateLayeredWindow(g->wnd, NULL, &dst, &sz, g->dc, &src, 0, &bf, ULW_ALPHA);
}
static void gore_free(Gore *g)
{
    if (!g->used) return;
    DestroyWindow(g->wnd);
    SelectObject(g->dc, g->old); DeleteObject(g->dib); DeleteDC(g->dc);
    free(g->b);
    memset(g, 0, sizeof(*g));
}
static Gore *gore_for(Pet *p)
{
    RECT wr = { p->work_l, p->work_t, p->work_r, p->work_b };
    for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used && EqualRect(&g_gore[i].rc, &wr)) { g_gore[i].idle = 0; return &g_gore[i]; }
    for (int i = 0; i < MAX_GORE; i++) {
        Gore *g = &g_gore[i];
        if (g->used) continue;
        int w = wr.right - wr.left, h = wr.bottom - wr.top;
        if (w <= 0 || h <= 0) return NULL;
        BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader); bi.bmiHeader.biWidth = w; bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
        HDC sdc = GetDC(NULL); g->dc = CreateCompatibleDC(sdc); ReleaseDC(NULL, sdc);
        void *bits = NULL;
        g->dib = CreateDIBSection(g->dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
        g->b = (Blood *)malloc(sizeof(Blood));
        if (!g->dib || !bits || !g->b) { if (g->dib) DeleteObject(g->dib); DeleteDC(g->dc); free(g->b); memset(g, 0, sizeof(*g)); return NULL; }
        g->bits = (uint32_t *)bits; memset(bits, 0, (size_t)w * h * 4);
        g->old = (HBITMAP)SelectObject(g->dc, g->dib);
        bl_init(g->b, w, h, (float)p->s);
        g->rc = wr;
        g->wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                                 L"ClockwiseFamilyBlood", L"", WS_POPUP, wr.left, wr.top, w, h, NULL, NULL, g_inst, NULL);
        if (!g->wnd) { SelectObject(g->dc, g->old); DeleteObject(g->dib); DeleteDC(g->dc); free(g->b); memset(g, 0, sizeof(*g)); return NULL; }
        g->used = 1;
        int r[4] = { 0, 0, w, h };
        g->b->dirty = 0;
        gore_present(g, r);
        ShowWindow(g->wnd, SW_SHOWNOACTIVATE);
        for (int k = 0; k < WHO_COUNT; k++)          /* the pets stay in front of the blood */
            if (g_pets[k].alive && g_pets[k].pdat) SetWindowPos(PW(&g_pets[k])->wnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        return g;
    }
    return NULL;
}
static Blood *plat_blood(Pet *p, float *ox, float *oy)
{
    Gore *g = gore_for(p);
    if (!g) return NULL;
    *ox = (float)g->rc.left; *oy = (float)g->rc.top;
    return g->b;
}
static void plat_blood_release(Pet *p) { for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used) bl_release(g_gore[i].b, p); }
static void plat_blood_clear(void) { for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used) bl_clear(g_gore[i].b); }

/* stains on a window move with it; if its top edge is gone (closed, minimised, covered) they go too */
static void gore_track(Gore *g)
{
    Blood *b = g->b;
    HWND done[48]; int nd = 0;
    for (int i = 0; i < BL_MAXS; i++) {
        BSplat *sp = &b->sp[i];
        if (!sp->used || !sp->tag) continue;
        HWND h = (HWND)sp->tag;
        int seen = 0;
        for (int k = 0; k < nd; k++) if (done[k] == h) seen = 1;
        if (seen) continue;
        if (nd < 48) done[nd++] = h;
        RECT r;
        if (!win_usable(h) || !win_bounds(h, &r)) { bl_drop_tag(b, h); continue; }
        float cx = (float)(r.left - g->rc.left), cy = (float)(r.top - g->rc.top), dx = 0, dy = 0;
        int have = 0;
        for (int k = 0; k < BL_MAXS && !have; k++)
            if (b->sp[k].used && b->sp[k].tag == h && !isnan(b->sp[k].refx)) { dx = cx - b->sp[k].refx; dy = cy - b->sp[k].refy; have = 1; }
        if (have && (fabsf(dx) > 0.5f || fabsf(dy) > 0.5f)) bl_move_tag(b, h, dx, dy);
        for (int k = 0; k < BL_MAXS; k++) {
            BSplat *q = &b->sp[k];
            if (!q->used || q->tag != h) continue;
            if (isnan(q->refx)) { q->refx = cx; q->refy = cy; }
            float X = q->x + g->rc.left, Y = q->y + g->rc.top;
            int on = 0;
            for (int j = 0; j < g_nplats && !on; j++)
                if (g_plats[j].win == h && g_plats[j].x0 - 2 <= X && X <= g_plats[j].x1 + 2 && fabsf((float)g_plats[j].y - Y) < 3) on = 1;
            if (!on) bl_kill_splat(b, q);
        }
    }
}
static void gore_tick(int refreshed)
{
    static RPlat rp[MAX_PLATS];
    for (int i = 0; i < MAX_GORE; i++) {
        Gore *g = &g_gore[i];
        if (!g->used) continue;
        int n = 0;
        for (int k = 0; k < g_nplats; k++) {
            Plat *q = &g_plats[k];
            if (q->y <= g->rc.top + 2 || q->y >= g->rc.bottom - 2 || q->x1 < g->rc.left || q->x0 > g->rc.right) continue;
            rp[n].x0 = (float)(q->x0 - g->rc.left); rp[n].x1 = (float)(q->x1 - g->rc.left); rp[n].y = (float)(q->y - g->rc.top); rp[n].tag = q->win;
            n++;
        }
        bl_step(g->b, rp, n);
        if (refreshed) gore_track(g);
        int r[4];
        if (bl_draw(g->b, g->bits, r)) gore_present(g, r);
        if (bl_busy(g->b)) g->idle = 0;
        else if (++g->idle > 400) gore_free(g);       /* all dried up: give the memory back */
    }
}

/* ------------------------------------------------------------------ gunshots (made up on the spot, no sound files) */
static BYTE *g_snd[GUN_COUNT];
static void put16(BYTE *b, int v) { b[0] = (BYTE)v; b[1] = (BYTE)(v >> 8); }
static void put32(BYTE *b, DWORD v) { b[0] = (BYTE)v; b[1] = (BYTE)(v >> 8); b[2] = (BYTE)(v >> 16); b[3] = (BYTE)(v >> 24); }
static BYTE *make_bang(int kind)
{
    const int sr = 22050;
    float dur = kind == GUN_SHOTGUN ? 0.6f : kind == GUN_MACHINE ? 0.12f : 0.36f;
    float body = kind == GUN_SHOTGUN ? 7.5f : kind == GUN_MACHINE ? 34.0f : 13.0f;
    int n = (int)(sr * dur);
    BYTE *buf = (BYTE *)malloc(44 + (size_t)n * 2);
    if (!buf) return NULL;
    memcpy(buf, "RIFF", 4); put32(buf + 4, 36 + n * 2); memcpy(buf + 8, "WAVEfmt ", 8);
    put32(buf + 16, 16); put16(buf + 20, 1); put16(buf + 22, 1); put32(buf + 24, sr); put32(buf + 28, sr * 2);
    put16(buf + 32, 2); put16(buf + 34, 16); memcpy(buf + 36, "data", 4); put32(buf + 40, n * 2);
    uint32_t seed = 12345u + kind * 777u;
    float lp = 0, lp2 = 0;
    for (int i = 0; i < n; i++) {
        float t = i / (float)sr;
        seed = seed * 1664525u + 1013904223u;
        float nz = (float)((seed >> 9) & 0xFFFF) / 32768.0f - 1.0f;
        lp += (nz - lp) * 0.12f; lp2 += (lp - lp2) * 0.05f;
        float crack = nz * expf(-t * 140.0f);
        float boom = lp * expf(-t * body) * 1.6f + lp2 * expf(-t * body * 0.6f) * 3.0f;
        float thump = sinf(6.2832f * 58.0f * t) * expf(-t * 22.0f) * (kind == GUN_SHOTGUN ? 0.9f : 0.6f);
        float v = tanhf((0.7f * crack + boom + thump) * 1.4f) * 0.8f;
        if (kind == GUN_KNIFE) v = knife_sample(t, nz, lp);
        if (i < 22) v *= i / 22.0f;
        if (i > n - 200) v *= (n - i) / 200.0f;
        put16(buf + 44 + i * 2, (int)(v * 32000));
    }
    return buf;
}
/* ------------------------------------------------------------------ mixer: several sounds at once
 * PlaySoundW plays one sound at a time, so a new sound cut the last one off. This is a small
 * software mixer: each sound is copied into a voice, mixed to 44.1 kHz stereo and sent to waveOut.
 * A slot (a mod's sound index, or -1/-2 for built-in sounds) can stop all of its own voices. */
#define MIX_RATE 44100
#define MIX_CH 2
#define MIX_FRAMES 512
#define MIX_BUFS 4
#define MIX_VOICES 32
#define MIX_MASTER 0.82f
typedef struct {
    int used, slot;
    unsigned char *data;
    const unsigned char *pcm;
    size_t frames;
    unsigned channels, rate, format, bits;
    double pos, step;
} MixVoice;
static MixVoice g_mixv[MIX_VOICES];
static CRITICAL_SECTION g_mix_cs;
static int g_mix_ok;
static HWAVEOUT g_mix_wo;
static HANDLE g_mix_ev;                                   /* there is something to play */
static WAVEHDR g_mix_hdr[MIX_BUFS];
static short g_mix_buf[MIX_BUFS][MIX_FRAMES * MIX_CH];
static unsigned mix_u16(const unsigned char *p) { return (unsigned)p[0] | ((unsigned)p[1] << 8); }
static unsigned mix_u32(const unsigned char *p) { return (unsigned)p[0] | ((unsigned)p[1] << 8) | ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24); }
static int mix_parse(MixVoice *v, const unsigned char *d, size_t n)
{
    if (n < 12 || memcmp(d, "RIFF", 4) || memcmp(d + 8, "WAVE", 4)) return 0;
    size_t at = 12;
    unsigned fmt = 0, ch = 0, rate = 0, bits = 0;
    const unsigned char *pcm = NULL; size_t pcm_len = 0;
    while (at + 8 <= n) {
        const unsigned char *id = d + at;
        size_t sz = mix_u32(d + at + 4), body = at + 8;
        if (body > n) break;
        if (sz > n - body) sz = n - body;
        if (!memcmp(id, "fmt ", 4) && sz >= 16) {
            fmt = mix_u16(d + body); ch = mix_u16(d + body + 2); rate = mix_u32(d + body + 4); bits = mix_u16(d + body + 14);
        } else if (!memcmp(id, "data", 4) && !pcm) {
            pcm = d + body; pcm_len = sz;
        }
        if (pcm && fmt) break;
        at = body + sz + (sz & 1);
        if (at <= body) break;
    }
    if (!pcm || !fmt || !ch || ch > 2 || !rate || bits > 32) return 0;
    if (fmt != 1 && fmt != 3) return 0;                  /* PCM or IEEE float */
    if (fmt == 3 && bits != 32) return 0;
    if (bits != 8 && bits != 16 && bits != 24 && bits != 32) return 0;
    size_t block = (size_t)ch * (bits / 8);
    if (!block || pcm_len < block) return 0;
    v->pcm = pcm; v->channels = ch; v->rate = rate; v->format = fmt; v->bits = bits;
    v->frames = pcm_len / block; v->pos = 0; v->step = (double)rate / MIX_RATE;
    return v->frames > 0;
}
static float mix_at(const MixVoice *v, size_t frame, unsigned c)
{
    unsigned bps = v->bits / 8;
    const unsigned char *p = v->pcm + (frame * v->channels + c) * bps;
    if (v->format == 3) { float x; memcpy(&x, p, 4); return x; }
    if (v->bits == 8) return ((int)p[0] - 128) * (1.0f / 128.0f);
    if (v->bits == 16) return (short)(p[0] | ((unsigned)p[1] << 8)) * (1.0f / 32768.0f);
    if (v->bits == 24) { int x = p[0] | ((int)p[1] << 8) | ((int)p[2] << 16); if (x & 0x800000) x -= 0x1000000; return x * (1.0f / 8388608.0f); }
    { int32_t x; memcpy(&x, p, 4); return (float)(x / 2147483648.0); }
}
static void mix_voice_clear(int i)
{
    if (g_mixv[i].data) free(g_mixv[i].data);
    memset(&g_mixv[i], 0, sizeof g_mixv[i]);
}
static void mix_render(short *out, int nframes)
{
    float acc[MIX_FRAMES * MIX_CH];
    memset(acc, 0, (size_t)nframes * MIX_CH * sizeof(float));
    for (int vi = 0; vi < MIX_VOICES; vi++) {
        MixVoice *v = &g_mixv[vi];
        if (!v->used) continue;
        int finished = 0;
        for (int n = 0; n < nframes; n++) {
            if (v->pos >= (double)v->frames) { finished = 1; break; }
            size_t i0 = (size_t)v->pos, i1 = i0 + 1 < v->frames ? i0 + 1 : i0;
            float frac = (float)(v->pos - (double)i0);
            unsigned rch = v->channels > 1 ? 1 : 0;
            float l0 = mix_at(v, i0, 0), r0 = mix_at(v, i0, rch);
            float l1 = mix_at(v, i1, 0), r1 = mix_at(v, i1, rch);
            acc[n * 2] += l0 + (l1 - l0) * frac;
            acc[n * 2 + 1] += r0 + (r1 - r0) * frac;
            v->pos += v->step;
        }
        if (finished) mix_voice_clear(vi);
    }
    for (int n = 0; n < nframes * MIX_CH; n++) {
        float s = acc[n] * MIX_MASTER;
        if (s > 1.0f) s = 1.0f; else if (s < -1.0f) s = -1.0f;
        out[n] = (short)(s * 32767.0f);
    }
}
static int mix_busy(void) { int n = 0; EnterCriticalSection(&g_mix_cs); for (int i = 0; i < MIX_VOICES; i++) n += g_mixv[i].used; LeaveCriticalSection(&g_mix_cs); return n; }
static void mix_close(void)
{
    waveOutReset(g_mix_wo);
    for (int i = 0; i < MIX_BUFS; i++) if (g_mix_hdr[i].dwFlags & WHDR_PREPARED) waveOutUnprepareHeader(g_mix_wo, &g_mix_hdr[i], sizeof(WAVEHDR));
    waveOutClose(g_mix_wo); g_mix_wo = NULL;
}
static int mix_open(void)
{
    WAVEFORMATEX wf; memset(&wf, 0, sizeof wf);
    wf.wFormatTag = WAVE_FORMAT_PCM; wf.nChannels = MIX_CH; wf.nSamplesPerSec = MIX_RATE; wf.wBitsPerSample = 16;
    wf.nBlockAlign = MIX_CH * 2; wf.nAvgBytesPerSec = MIX_RATE * wf.nBlockAlign;
    if (waveOutOpen(&g_mix_wo, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) { g_mix_wo = NULL; return 0; }
    memset(g_mix_hdr, 0, sizeof g_mix_hdr);
    for (int i = 0; i < MIX_BUFS; i++) {
        g_mix_hdr[i].lpData = (LPSTR)g_mix_buf[i]; g_mix_hdr[i].dwBufferLength = (DWORD)sizeof g_mix_buf[i];
        if (waveOutPrepareHeader(g_mix_wo, &g_mix_hdr[i], sizeof(WAVEHDR)) != MMSYSERR_NOERROR) { mix_close(); return 0; }
    }
    return 1;
}
/* the speakers are open only while something plays (and a second longer): a PC with an open sound device does not go to sleep, and
 * the next sound finds the headphones that were plugged in since */
static DWORD WINAPI mix_thread(void *arg)
{
    (void)arg;
    for (;;) {
        if (!mix_busy()) WaitForSingleObject(g_mix_ev, INFINITE);
        if (!mix_busy()) continue;
        if (!mix_open()) { EnterCriticalSection(&g_mix_cs); for (int i = 0; i < MIX_VOICES; i++) mix_voice_clear(i); LeaveCriticalSection(&g_mix_cs); continue; }      /* no speakers */
        for (int next = 0, still = 0; still < MIX_RATE / MIX_FRAMES; next = (next + 1) % MIX_BUFS) {
            volatile WAVEHDR *h = &g_mix_hdr[next];
            for (int guard = 0; guard < 500 && (h->dwFlags & WHDR_INQUEUE); guard++) Sleep(1);
            if (h->dwFlags & WHDR_INQUEUE) break;               /* stuck, or gone: open it again */
            still = mix_busy() ? 0 : still + 1;
            EnterCriticalSection(&g_mix_cs); mix_render(g_mix_buf[next], MIX_FRAMES); LeaveCriticalSection(&g_mix_cs);
            if (waveOutWrite(g_mix_wo, &g_mix_hdr[next], sizeof(WAVEHDR)) != MMSYSERR_NOERROR) { Sleep(50); break; }
        }
        mix_close();
    }
    return 0;
}
static void mix_init(void)
{
    if (g_mix_ok) return;
    if (!g_mix_ev) { InitializeCriticalSection(&g_mix_cs); g_mix_ev = CreateEventW(NULL, FALSE, FALSE, NULL); }
    HANDLE t = g_mix_ev ? CreateThread(NULL, 0, mix_thread, NULL, 0, NULL) : NULL;
    if (t) { CloseHandle(t); g_mix_ok = 1; }
}
static int mix_start(const unsigned char *wav, size_t n, int slot)
{
    if (!wav) return 0;
    if (!n) {
        if (memcmp(wav, "RIFF", 4)) return 0;
        n = (size_t)mix_u32(wav + 4) + 8;
    }
    if (n < 44 || n > (64u << 20)) return 0;
    unsigned char *copy = (unsigned char *)malloc(n);
    if (!copy) return 0;
    memcpy(copy, wav, n);
    MixVoice v; memset(&v, 0, sizeof v);
    if (!mix_parse(&v, copy, n)) { free(copy); return 0; }
    v.used = 1; v.slot = slot;
    mix_init();
    if (!g_mix_ok) { free(copy); return 0; }
    int at = -1;
    EnterCriticalSection(&g_mix_cs);
    for (int i = 0; i < MIX_VOICES; i++) if (!g_mixv[i].used) { at = i; break; }
    if (at >= 0) { v.data = copy; g_mixv[at] = v; }
    LeaveCriticalSection(&g_mix_cs);
    if (at < 0) { free(copy); return 0; }
    SetEvent(g_mix_ev);
    return 1;
}
static void mix_stop_slot(int slot)
{
    if (!g_mix_ok) return;
    EnterCriticalSection(&g_mix_cs);
    for (int i = 0; i < MIX_VOICES; i++) if (g_mixv[i].used && g_mixv[i].slot == slot) mix_voice_clear(i);
    LeaveCriticalSection(&g_mix_cs);
}
static void plat_evil_sound(int which) { mix_start(EVIL_WAV(which), EVIL_LEN(which), -1); }
#ifdef CW_MODS
static void plat_mod_sound(int slot, const unsigned char *wav, size_t n)
{
    if (wav) mix_start(wav, n, slot);
    else mix_stop_slot(slot);
}
#endif
static void plat_shot_sound(int weapon)
{
    if (g_gun_sound && g_snd[weapon]) mix_start(g_snd[weapon], 0, -2);
}
/* bang: whoever is under the cursor gets hit */
static void fire(void)
{
    POINT c; GetCursorPos(&c);
    plat_shot_sound(g_weapon);
    Pet *p = pet_of(WindowFromPoint(c));
    if (p) shoot_pet(p, c.x, c.y);
}
static void stop_firing(void)
{
    HWND w = g_fire_wnd;
    g_firing = 0; g_fire_wnd = NULL;
    if (w && GetCapture() == w) ReleaseCapture();
}

/* ------------------------------------------------------------------ custom accessory pictures (GDI+, loaded on first use) */
typedef struct { UINT32 ver; void *dbg; BOOL nothread, nocodecs; } GpStartupIn;
typedef struct { UINT w, h; INT stride; INT fmt; void *scan0; UINT_PTR rsv; } GpBits;
typedef struct { INT x, y, w, h; } GpRectI;
int WINAPI GdiplusStartup(ULONG_PTR *token, const GpStartupIn *in, void *out);
int WINAPI GdipCreateBitmapFromFile(const WCHAR *file, void **bmp);
int WINAPI GdipGetImageWidth(void *img, UINT *w);
int WINAPI GdipGetImageHeight(void *img, UINT *h);
int WINAPI GdipBitmapLockBits(void *bmp, const GpRectI *rc, UINT flags, INT fmt, GpBits *d);
int WINAPI GdipBitmapUnlockBits(void *bmp, GpBits *d);
int WINAPI GdipDisposeImage(void *img);
static uint32_t *plat_load_image(const wchar_t *path, int *ow, int *oh)
{
    static int started, ok;
    if (!started) {
        started = 1;
        ULONG_PTR tok = 0; GpStartupIn in = { 1, NULL, FALSE, FALSE };
        ok = GdiplusStartup(&tok, &in, NULL) == 0;
    }
    if (!ok) return NULL;
    void *bmp = NULL;
    if (GdipCreateBitmapFromFile(path, &bmp) != 0 || !bmp) return NULL;
    UINT w = 0, h = 0; GdipGetImageWidth(bmp, &w); GdipGetImageHeight(bmp, &h);
    uint32_t *out = NULL;
    if (w > 0 && h > 0 && w <= 8192 && h <= 8192) {
        GpRectI rc = { 0, 0, (INT)w, (INT)h }; GpBits d;
        if (GdipBitmapLockBits(bmp, &rc, 1 /* read */, 0x000E200B /* 32bpp premultiplied ARGB */, &d) == 0) {
            out = (uint32_t *)malloc((size_t)w * h * 4);
            for (UINT y = 0; y < h; y++) memcpy(out + (size_t)y * w, (char *)d.scan0 + (ptrdiff_t)y * d.stride, (size_t)w * 4);
            GdipBitmapUnlockBits(bmp, &d);
        }
    }
    GdipDisposeImage(bmp);
    if (!out) return NULL;
    int W = (int)w, H = (int)h;
    if (W > 512 || H > 512) {                        /* keep it reasonable: longest side at most 512 px */
        double k = 512.0 / (W > H ? W : H);
        int dw = (int)(W * k + 0.5), dh = (int)(H * k + 0.5);
        if (dw < 1) dw = 1;
        if (dh < 1) dh = 1;
        Taps *tx = (Taps *)malloc(sizeof(Taps) * dw), *ty = (Taps *)malloc(sizeof(Taps) * dh);
        make_taps(W, dw, tx); make_taps(H, dh, ty);
        uint32_t *small = scale_img(out, W, H, dw, dh, tx, ty);
        free(out); free(tx); free(ty);
        out = small; W = dw; H = dh;
    }
    *ow = W; *oh = H;
    return out;
}
static void choose_custom_image(Pet *p)
{
    wchar_t file[MAX_PATH]; file[0] = 0;
    OPENFILENAMEW of; memset(&of, 0, sizeof(of));
    of.lStructSize = sizeof(of);
    of.lpstrFilter = L"Pictures (PNG, JPG, GIF, BMP)\0*.png;*.jpg;*.jpeg;*.gif;*.bmp\0All files\0*.*\0";
    of.lpstrFile = file; of.nMaxFile = MAX_PATH;
    of.lpstrTitle = L"Pick an accessory picture (a PNG with a transparent background looks best)";
    of.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (!GetOpenFileNameW(&of)) return;
    if (!p->alive) return;
    if (!custom_set(p, file)) MessageBoxW(NULL, L"Couldn't open that picture.", L"Clockwise & family", MB_OK | MB_ICONWARNING);
}

/* ------------------------------------------------------------------ the right-click menu */
#define IDM_BRING_ALL 700
static HMENU gun_menu(void)
{
    HMENU g = CreatePopupMenu();
    AppendMenuW(g, MF_STRING | (g_gun ? MF_CHECKED : 0), IDM_GUN, L"Gun mode (click them to shoot)");
    AppendMenuW(g, MF_SEPARATOR, 0, NULL);
    for (int w = 0; w < GUN_COUNT; w++)
        AppendMenuW(g, MF_STRING | (g_weapon == w ? MF_CHECKED : 0), IDM_WEAPON + w, w == GUN_MACHINE ? L"Machine gun (hold the button)" : WEAPONS[w].name);
    AppendMenuW(g, MF_SEPARATOR, 0, NULL);
    AppendMenuW(g, MF_STRING | (g_gun_sound ? MF_CHECKED : 0), IDM_GUNSND, L"Gunshot sound");
    AppendMenuW(g, MF_STRING, IDM_CLEAN, L"Clean up the blood");
    AppendMenuW(g, MF_STRING, IDM_REVIVE_ALL, L"Revive and patch up everyone");
    return g;
}
/* ------------------------------------------------------------------ rope overlay: a click-through layered window sized to the ropes */
static HWND g_rope_wnd; static HDC g_rope_dc; static HBITMAP g_rope_dib, g_rope_old; static uint32_t *g_rope_bits; static int g_rope_cw, g_rope_ch;
static void plat_rope(int id, const int *xy, int n)
{
    if (id >= 0) { rope_store(id, xy, n); return; }
    int x0, y0, x1, y1;
    if (!rope_bbox(&x0, &y0, &x1, &y1)) { if (g_rope_wnd && IsWindowVisible(g_rope_wnd)) ShowWindow(g_rope_wnd, SW_HIDE); return; }
    /* the window covers every screen and stands still (moving it along would show the old rope at the new place for a frame, see present_limbs) */
    static int last[4], lw, lh, lx, ly; int bb[4] = { x0 - 2, y0 - 2, x1 + 3, y1 + 3 }, part = 0;
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN), vy = GetSystemMetrics(SM_YVIRTUALSCREEN), vw = GetSystemMetrics(SM_CXVIRTUALSCREEN), vh = GetSystemMetrics(SM_CYVIRTUALSCREEN), still = vw > 0 && vh > 0 && vw <= 8000 && vh <= 8000;
    if (still) { x0 = vx; y0 = vy; x1 = vx + vw - 1; y1 = vy + vh - 1; }
    int W = x1 - x0 + 1, H = y1 - y0 + 1;
    if (W < 1 || H < 1 || W > 8000 || H > 8000) return;
    for (int i = 0; i < 4; i++) { int lim = i & 1 ? H : W; bb[i] -= i & 1 ? y0 : x0; if (bb[i] < 0) bb[i] = 0; if (bb[i] > lim) bb[i] = lim; }
    if (still && g_rope_wnd && g_rope_bits && W <= g_rope_cw && H <= g_rope_ch && lw == W && lh == H && lx == x0 && ly == y0 && IsWindowVisible(g_rope_wnd)) part = 1;
    if (!g_rope_wnd) {
        g_rope_wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                                     L"ClockwiseFamilyBlood", L"", WS_POPUP, x0, y0, W, H, NULL, NULL, g_inst, NULL);
        if (!g_rope_wnd) return;
        HDC sdc = GetDC(NULL); g_rope_dc = CreateCompatibleDC(sdc); ReleaseDC(NULL, sdc);
    }
    if (W > g_rope_cw || H > g_rope_ch) {                                 /* grow the picture */
        if (g_rope_dib) { SelectObject(g_rope_dc, g_rope_old); DeleteObject(g_rope_dib); }
        g_rope_cw = W + 64 > 1 ? W + 64 : W; g_rope_ch = H + 64;
        BITMAPINFO bi; memset(&bi, 0, sizeof(bi));
        bi.bmiHeader.biSize = sizeof(bi.bmiHeader); bi.bmiHeader.biWidth = g_rope_cw; bi.bmiHeader.biHeight = -g_rope_ch;
        bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
        void *bits = NULL; g_rope_dib = CreateDIBSection(g_rope_dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
        if (!g_rope_dib || !bits) { g_rope_dib = NULL; g_rope_cw = g_rope_ch = 0; return; }
        g_rope_bits = (uint32_t *)bits; g_rope_old = (HBITMAP)SelectObject(g_rope_dc, g_rope_dib);
    }
    if (part) for (int y = last[1]; y < last[3]; y++) memset(g_rope_bits + (size_t)y * g_rope_cw + last[0], 0, (size_t)(last[2] - last[0]) * 4);
    else memset(g_rope_bits, 0, (size_t)g_rope_cw * g_rope_ch * 4);
    for (int i = 0; i < ROPE_IDS; i++) if (g_rd[i].n > 0) rope_paint(g_rope_bits, g_rope_cw, g_rope_ch, x0, y0, g_rd[i].xy, g_rd[i].n, i);
    POINT dst = { x0, y0 }, src = { 0, 0 }; SIZE sz = { W, H };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    GdiFlush();
    int d[4]; for (int i = 0; i < 4; i++) { d[i] = (i < 2) == (last[i] < bb[i]) ? last[i] : bb[i]; last[i] = bb[i]; }
    lw = W; lh = H; lx = x0; ly = y0;
    if (d[2] <= d[0] || d[3] <= d[1]) part = 0;
    if (!part || !ulw_part(g_rope_wnd, &dst, &sz, g_rope_dc, &bf, d)) UpdateLayeredWindow(g_rope_wnd, NULL, &dst, &sz, g_rope_dc, &src, 0, &bf, ULW_ALPHA);
    if (!IsWindowVisible(g_rope_wnd)) ShowWindow(g_rope_wnd, SW_SHOWNOACTIVATE);
}
static HMENU rope_menu(void)
{
    rope_note_click();
    HMENU m = CreatePopupMenu(); int any = 0;
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && !g_pets[i].dead) { AppendMenuW(m, MF_STRING | (g_pets[i].rope ? MF_CHECKED : 0), IDM_ROPE + i, CHARS[i].name); any = 1; }
    if (!any) AppendMenuW(m, MF_STRING | MF_GRAYED, 0, L"Nobody is here");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    { HMENU ls = CreatePopupMenu(); for (int k = 0; k < ROPE_LENS; k++) AppendMenuW(ls, MF_STRING | (k == g_rope_k ? MF_CHECKED : 0), IDM_ROPE_LEN + k, ROPE_LEN_NAME[k]); AppendMenuW(m, MF_POPUP, (UINT_PTR)ls, L"Rope length"); }
    AppendMenuW(m, MF_STRING, IDM_ROPE_CLEAR, L"Untie everyone");
    return m;
}
static HMENU physics_menu(void)
{
    HMENU m = CreatePopupMenu();
    for (int g = 0; g < 5; g++) {
        HMENU s = CreatePopupMenu();
        for (int o = 0; o < 5 && SET_OPT[g][o]; o++) AppendMenuW(s, MF_STRING | (o == g_set_sel[g] ? MF_CHECKED : 0), IDM_SET + g * 10 + o, SET_OPT[g][o]);
        AppendMenuW(m, MF_POPUP, (UINT_PTR)s, SET_NAME[g]);
    }
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING | (g_cgrab ? MF_CHECKED : 0), IDM_CGRAB, L"Friends may grab the cursor");
    AppendMenuW(m, MF_STRING | (g_winmove ? MF_CHECKED : 0), IDM_WINMOVE, L"Friends may mess with your windows");
    return m;
}
static HMENU accessories_menu(Pet *p)
{
    HMENU am = CreatePopupMenu(), cm = CreatePopupMenu();
    static const wchar_t *slot_title[SLOT_COUNT] = { L"Head", L"Face", L"Neck", L"Back" };
    for (int sl = 0; sl < SLOT_COUNT; sl++) {
        if (sl) AppendMenuW(am, MF_SEPARATOR, 0, NULL);
        AppendMenuW(am, MF_STRING | MF_GRAYED, 0, slot_title[sl]);
        for (int i = 0; i < ACC_COUNT; i++)
            if (cw_acc[i].slot == sl)
                AppendMenuW(am, MF_STRING | (p->acc[sl] == i && !(p->cworn && p->cslot == sl) ? MF_CHECKED : 0), IDM_ACC + i, cw_acc[i].name);
    }
    AppendMenuW(am, MF_SEPARATOR, 0, NULL);
    AppendMenuW(cm, MF_STRING, IDM_CUSTOM_LOAD, p->cimg ? L"Choose a different image..." : L"Choose an image...");
    if (p->cimg) {
        AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
        AppendMenuW(cm, MF_STRING | (p->cworn && p->cslot == SLOT_HEAD ? MF_CHECKED : 0), IDM_CSLOT + SLOT_HEAD, L"Wear it on the head");
        AppendMenuW(cm, MF_STRING | (p->cworn && p->cslot == SLOT_FACE ? MF_CHECKED : 0), IDM_CSLOT + SLOT_FACE, L"Wear it on the face");
        AppendMenuW(cm, MF_STRING | (p->cworn && p->cslot == SLOT_NECK ? MF_CHECKED : 0), IDM_CSLOT + SLOT_NECK, L"Wear it on the neck");
        AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
        AppendMenuW(cm, MF_STRING | (p->csize == 0 ? MF_CHECKED : 0), IDM_CSIZE + 0, L"Small");
        AppendMenuW(cm, MF_STRING | (p->csize == 1 ? MF_CHECKED : 0), IDM_CSIZE + 1, L"Medium");
        AppendMenuW(cm, MF_STRING | (p->csize == 2 ? MF_CHECKED : 0), IDM_CSIZE + 2, L"Big");
        AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
        AppendMenuW(cm, MF_STRING, IDM_CUSTOM_DEL, L"Remove custom image");
    }
    AppendMenuW(am, MF_POPUP, (UINT_PTR)cm, L"Custom image");
    AppendMenuW(am, MF_STRING | (p->evil ? MF_CHECKED : 0), IDM_EVIL, L"Evil Gotham");
    AppendMenuW(am, MF_STRING | (p->bee ? MF_CHECKED : 0), IDM_BEE, L"Basic Bee (pet)");
    AppendMenuW(am, MF_STRING | (p->cat ? MF_CHECKED : 0), IDM_CAT, L"Basic Cat (pet)");
    AppendMenuW(am, MF_STRING, IDM_ACC_CLEAR, L"Take everything off");
    return am;
}
static void show_menu(Pet *p)
{
    if (g_gun) stop_firing();        /* the menu comes in gun mode, too */
    POINT pt; GetCursorPos(&pt);
    HMENU m = CreatePopupMenu(), sz = CreatePopupMenu(), fr = CreatePopupMenu();
    wchar_t buf[128];
    if (p && p->dead) {
        swprintf(buf, 128, L"%ls (down)", CHARS[p->who].name);
        AppendMenuW(m, MF_STRING | MF_GRAYED, 0, buf);
        AppendMenuW(m, MF_SEPARATOR, 0, NULL);
        swprintf(buf, 128, L"Revive %ls", CHARS[p->who].name);
        AppendMenuW(m, MF_STRING | MF_DEFAULT, IDM_REVIVE, buf);
        AppendMenuW(m, MF_POPUP, (UINT_PTR)accessories_menu(p), L"Accessories");
    } else if (p) {
        AppendMenuW(m, MF_STRING | MF_GRAYED, 0, CHARS[p->who].name);
        AppendMenuW(m, MF_SEPARATOR, 0, NULL);
        if (p->nwounds) { swprintf(buf, 128, L"Patch up %ls", CHARS[p->who].name); AppendMenuW(m, MF_STRING, IDM_PATCH, buf); }
        { wchar_t t[96]; swprintf(t, 96, L"Talk to %ls...", CHARS[p->who].name); AppendMenuW(m, MF_STRING, IDM_TALKTO, t); AppendMenuW(m, MF_STRING, IDM_TALKALL, L"Talk to everyone..."); AppendMenuW(m, MF_STRING, IDM_PERSONA, L"Edit personality..."); }
        if (p->who == WHO_VERITY) AppendMenuW(m, MF_STRING, IDM_HELLO, L"Say his voice line");
        if (can_rampage(p)) AppendMenuW(m, MF_STRING, IDM_RAMPAGE, L"Go on a rampage (cheese pull)");
        AppendMenuW(m, MF_STRING, IDM_RKO, L"RKO somebody");
        if (alter_item(p)) AppendMenuW(m, MF_STRING, IDM_ZANDRO, alter_item(p));
        if (round_one(p)) AppendMenuW(m, MF_STRING, IDM_ROLL, L"Roll super fast");
        if (round_one(p)) AppendMenuW(m, MF_STRING, IDM_BOUNCE, L"Bounce all over the screen");
        if (g_zap && p->who == WHO_BREAD) AppendMenuW(m, MF_STRING, IDM_ZAPNOW, L"Zap somebody (toaster)");
        if (p->who == WHO_SUNDS) AppendMenuW(m, MF_STRING, IDM_BONES, L"Throw bones at somebody");
        if (p->who == WHO_SUNDS) AppendMenuW(m, MF_STRING, IDM_GASTER, L"Gaster blasters (with green hats)");
        if (g_kill && p->who == WHO_CLOCKWISE) AppendMenuW(m, MF_STRING, IDM_KILLNOW, L"Kill somebody (for real)");
        if (ai_busy()) AppendMenuW(m, MF_STRING, IDM_AISTOP, L"Stop what you're doing");
        for (int i = 0, n = mod_menu_build(p); i < n; ) {
            int g = g_mline[i].g; HMENU to = g ? CreatePopupMenu() : m;
            for (; i < n && g_mline[i].g == g; i++) AppendMenuW(to, MF_STRING | (g_mline[i].on ? MF_CHECKED : 0), g_mline[i].cmd, g_mline[i].t);
            if (g) AppendMenuW(m, MF_POPUP, (UINT_PTR)to, g_mline_g[g]);
        }
        AppendMenuW(m, MF_STRING, IDM_SAY, L"Say something");
        AppendMenuW(m, MF_STRING, IDM_WAVE, L"Wave");
        AppendMenuW(m, MF_STRING, IDM_SIT, L"Sit down");
        AppendMenuW(m, MF_STRING, IDM_FOLLOW, L"Follow my cursor");
        AppendMenuW(m, MF_STRING, IDM_JUMP, L"Jump onto a window");
        AppendMenuW(m, MF_STRING, IDM_HANG, L"Hang from a window");
        AppendMenuW(m, MF_STRING, IDM_EDGE, L"Sit on a ledge");
        AppendMenuW(m, MF_STRING, IDM_CLIMB_UP, L"Climb a wall");
        AppendMenuW(m, MF_STRING, IDM_CLIMB_DOWN, L"Climb down and hang underneath");
        if (p->who == WHO_CLOCKWISE)
            AppendMenuW(m, MF_STRING, IDM_HEAD, p->set == SET_CLOCK ? L"Switch to teen head" : L"Switch to clock head");
        HMENU hm = CreatePopupMenu();
        int anyone = 0;
        for (int i = 0; i < WHO_COUNT; i++) {
            if (i == p->who || !g_pets[i].alive) continue;
            AppendMenuW(hm, MF_STRING, IDM_WITH + i, CHARS[i].name);
            anyone = 1;
        }
        if (!anyone) AppendMenuW(hm, MF_STRING | MF_GRAYED, 0, L"Nobody else is here (Bring a friend)");
        AppendMenuW(hm, MF_SEPARATOR, 0, NULL);
        AppendMenuW(hm, MF_STRING, IDM_WITH_N + 2, L"With 2 people"); AppendMenuW(hm, MF_STRING, IDM_WITH_N + 3, L"With 3 people");
        AppendMenuW(hm, MF_STRING, IDM_WITH_N + 4, L"With 4 people"); AppendMenuW(hm, MF_STRING, IDM_WITH_N, L"With a lot of people");
        AppendMenuW(m, MF_POPUP, (UINT_PTR)hm, L"Hang out with");
        AppendMenuW(m, MF_POPUP, (UINT_PTR)accessories_menu(p), L"Accessories");
    }
    AppendMenuW(m, MF_POPUP, (UINT_PTR)gun_menu(), L"Gun");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)rope_menu(), L"Rope on my cursor");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)physics_menu(), L"Physics toys");
    int any = 0;
    for (int k = 0, i; k < WHO_COUNT; k++)
        if (i = who_nth(k), !g_pets[i].alive && who_exists(i)) { AppendMenuW(fr, MF_STRING, IDM_BRING + i, CHARS[i].name); any = 1; }
    if (!any) AppendMenuW(fr, MF_STRING | MF_GRAYED, 0, L"Everyone's here");
    if (any) {
        HMENU all = CreatePopupMenu(); AppendMenuW(all, MF_STRING | MF_GRAYED, 0, L"You will probably lag really bad!");
        AppendMenuW(all, MF_STRING, IDM_BRING_HALF, L"Bring just half instead"); AppendMenuW(all, MF_STRING, IDM_BRING_ALL, L"Bring them all anyway");
        AppendMenuW(fr, MF_POPUP, (UINT_PTR)all, L"Bring all friends");
    }
    AppendMenuW(m, MF_POPUP, (UINT_PTR)fr, L"Bring a friend");
    AppendMenuW(sz, MF_STRING | (g_size == SIZE_TINY ? MF_CHECKED : 0), IDM_TINY, L"Tiny");
    AppendMenuW(sz, MF_STRING | (g_size == SIZE_MEDIUM ? MF_CHECKED : 0), IDM_MEDIUM, L"Medium");
    AppendMenuW(sz, MF_STRING | (g_size == SIZE_BIG ? MF_CHECKED : 0), IDM_BIG, L"Big");
    AppendMenuW(m, MF_POPUP, (UINT_PTR)sz, L"Size");
    AppendMenuW(m, MF_STRING | (g_discord_on ? MF_CHECKED : 0), IDM_DISCORD, L"Discord status");
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    if (p) { swprintf(buf, 128, L"Bye %ls", CHARS[p->who].name); AppendMenuW(m, MF_STRING, IDM_BYE_ONE, buf); }
    if (p) AppendMenuW(m, MF_STRING | (is_starter(p->who) ? MF_CHECKED : 0), IDM_MAKE_DEFAULT, L"Starts with app");
    if (p) { swprintf(buf, 128, L"Bye friends (everyone but %ls)", CHARS[p->who].name); AppendMenuW(m, MF_STRING, IDM_BYE_OTHERS, buf); }
    AppendMenuW(m, MF_STRING, IDM_STUDIO, L"Settings and character creator...");
    AppendMenuW(m, MF_STRING, IDM_BYE_ALL, L"Bye everyone");
    AppendMenuW(m, MF_STRING, IDM_QUIT, L"Quit Clockwise");
    HWND owner = p ? PW(p)->wnd : g_ctl;
    SetForegroundWindow(owner);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_NONOTIFY, pt.x, pt.y, 0, owner, NULL);
    PostMessageW(owner, WM_NULL, 0, 0);
    DestroyMenu(m);
    if (!cmd) return;
    if (cmd == IDM_TALKTO) { if (p) ai_menu_talk(p); return; }
    if (cmd == IDM_AISTOP) { ai_request("aistop", ""); return; }
    if (cmd == IDM_CUSTOM_LOAD) { if (p) choose_custom_image(p); return; }
    if (cmd == IDM_BRING_ALL) { g_bring = 1; g_bring_left = 0; return; }
    if (cmd == IDM_STUDIO) { open_studio(); return; }
    handle_cmd(p, cmd);
}

/* ------------------------------------------------------------------ timing: physics at a fixed 60 Hz, behaviour every 30 ms */
static LARGE_INTEGER g_qpf;
static long long g_next, g_frame_q;
static double g_acc_tick;
static void raise_window(HWND h) { if (h && IsWindow(h)) SetWindowPos(h, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE); }
/* blood and ropes first, then the pets, so the pets end up in front of them */
static void raise_all(void)
{
    for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used) raise_window(g_gore[i].wnd);
    if (g_rope_wnd && IsWindowVisible(g_rope_wnd)) raise_window(g_rope_wnd);
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && g_pets[i].pdat) raise_window(PW(&g_pets[i])->wnd);
}
/* Many games make their fullscreen window always-on-top too, and the last one to ask is in front. While the app being used covers a whole
   screen, look whether any pet has ended up behind it and put them back at once. (A game that owns the screen exclusively cannot be covered.) */
static int behind_fullscreen(void)
{
    HWND f = GetForegroundWindow(); DWORD pid = 0; RECT r; wchar_t cls[64] = L"";
    if (!f) return 0;
    GetWindowThreadProcessId(f, &pid); GetClassNameW(f, cls, 64);
    if (pid == g_pid || !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW") || !GetWindowRect(f, &r)) return 0;
    MONITORINFO mi; mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(MonitorFromWindow(f, MONITOR_DEFAULTTONEAREST), &mi)) return 0;
    if (r.left > mi.rcMonitor.left || r.top > mi.rcMonitor.top || r.right < mi.rcMonitor.right || r.bottom < mi.rcMonitor.bottom) return 0;
    int guard = 0;
    for (HWND h = GetWindow(f, GW_HWNDNEXT); h && guard++ < 2000; h = GetWindow(h, GW_HWNDNEXT)) if (pet_of(h)) return 1;
    return 0;
}
static void run_frames(void)
{
    static int busy;
    if (busy) return;
    busy = 1;
    { static int r_was; int r = (GetAsyncKeyState('R') & 0x8000) ? 1 : 0; if (r && !r_was) rope_key(); r_was = r; }      /* R while holding a friend: tie him to a rope */
    LARGE_INTEGER now; QueryPerformanceCounter(&now);
    int guard = 0;
    while (now.QuadPart >= g_next && guard++ < catch_up() && !g_quit) {
        g_next += g_frame_q;
        g_acc_tick += FRAME_DT * 1000.0;
        int legacy = 0, refreshed = 0;
        if (g_acc_tick >= TICK_MS) { g_acc_tick -= TICK_MS; legacy = 1; }
        if (legacy) { refreshed = (++g_tick % 2) == 0; if (refreshed) refresh_plats(); }
        core_frame(legacy, refreshed); win_click_tick();
        if (legacy) {
            gore_tick(refreshed);
            if (g_firing) {
                if (!g_gun || GetCapture() != g_fire_wnd) stop_firing();     /* button-up / lost capture also stop it */
                else if (WEAPONS[g_weapon].rate && ++g_fire_t % WEAPONS[g_weapon].rate == 0) fire();
            }
            if (g_tick % 70 == 0 || (refreshed && behind_fullscreen())) raise_all();      /* stay on top of other always-on-top windows */
        }
    }
    if (now.QuadPart >= g_next) g_next = now.QuadPart + g_frame_q;     /* fell behind (sleep, heavy load): skip, don't spiral */
    busy = 0;
    /* Update Discord Rich Presence */
    discord_tick();
    cw_http_poll();
    box_tick();
}

/* ------------------------------------------------------------------ input */
static LRESULT CALLBACK pet_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_NCCREATE) {
        SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)((CREATESTRUCTW *)lp)->lpCreateParams);
        return DefWindowProcW(h, msg, wp, lp);
    }
    Pet *p = (Pet *)GetWindowLongPtrW(h, GWLP_USERDATA);
    if (p && p->who >= GHOST0) {
        if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
        if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK || msg == WM_RBUTTONUP) { POINT q; GetCursorPos(&q); if (thing_click(p->who, q.x, q.y, msg == WM_RBUTTONUP ? 2 : 1)) return 0; }
    }
    if (!p || !p->alive) return DefWindowProcW(h, msg, wp, lp);
    POINT c; GetCursorPos(&c);
    switch (msg) {
    case WM_MOUSEACTIVATE:
        return MA_NOACTIVATE;
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK:
        if (p->st == ST_BYE) return 0;
        if (g_gun) { g_firing = 1; g_fire_t = 0; g_fire_wnd = h; SetCapture(h); fire(); return 0; }
        if (msg == WM_LBUTTONDBLCLK && on_ground(p) && !p->rb_on) { pet_hop(p); return 0; }
        if (g_ai.pen) return 0;                             /* his own pen */
        p->pressed = 1; p->down_x = c.x; p->down_y = c.y;
        SetCapture(h);
        if (p->rb_on && (p->st == ST_FALL || p->st == ST_RAGDOLL || p->st == ST_WHANG || p->st == ST_EDGE)) begin_drag(p);   /* caught in mid-air */
        return 0;
    case WM_MOUSEMOVE:
        if (p->pressed && !p->dragging) { if (abs(c.x - p->down_x) + abs(c.y - p->down_y) > 6) begin_drag(p); }
        else if (!p->pressed) rub(p, c.x, c.y);
        return 0;
    case WM_LBUTTONUP:
        if (g_firing) { stop_firing(); return 0; }
        if (p->dragging) end_drag(p);
        else if (p->pressed) poke(p);
        p->pressed = 0;
        if (GetCapture() == h) ReleaseCapture();
        return 0;
    case WM_CAPTURECHANGED:
        if (g_fire_wnd == h) { g_firing = 0; g_fire_wnd = NULL; }
        if (p->dragging) end_drag(p);
        p->pressed = 0;
        return 0;
    case WM_RBUTTONUP:
        if (p->st != ST_BYE) show_menu(p);
        return 0;
    case WM_SETCURSOR:
        SetCursor(LoadCursor(NULL, g_gun ? IDC_CROSS : p->dragging ? IDC_SIZEALL : IDC_HAND));
        return TRUE;
    case WM_DPICHANGED:
        return 0;
    case WM_CLOSE:
        begin_bye(p);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static void tray_add(void)
{
    memset(&g_nid, 0, sizeof(g_nid));
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_ctl; g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAY;
    g_nid.hIcon = (HICON)LoadImageW(g_inst, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0);
    wcscpy(g_nid.szTip, L"Clockwise & family - click to open, right-click for friends");
    Shell_NotifyIconW(NIM_ADD, &g_nid);
}

static LRESULT CALLBACK ctl_proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_TIMER:
        if (wp == TIMER_ID) run_frames();           /* keeps them moving while a menu or a dialog is open */
        return 0;
    case WM_AIDONE: ai_message((AiMsg *)lp); return 0;
    case WM_TRAY:
        if (lp == WM_RBUTTONUP || lp == WM_CONTEXTMENU) show_menu(NULL);
        else if (lp == WM_LBUTTONUP) open_studio();
        else if (lp == NIN_BALLOONUSERCLICK) { g_ui_goto = "updates"; g_ui_front++; open_studio(); }
        return 0;
    case WM_QUERYENDSESSION:
        return TRUE;
    case WM_ENDSESSION:
        if (wp) Shell_NotifyIconW(NIM_DELETE, &g_nid);
        return 0;
    case WM_DESTROY:
        KillTimer(h, TIMER_ID);
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        PostQuitMessage(0);
        return 0;
    default:
        if (msg == g_taskbar_created && g_taskbar_created) { tray_add(); return 0; }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE prev, LPSTR cmd, int show)
{
    (void)prev; (void)cmd; (void)show;
    g_inst = hi;
    g_pid = GetCurrentProcessId();
    srand((unsigned)(GetTickCount() ^ (GetCurrentProcessId() << 8)));
    bl_seed_state ^= GetTickCount() * 2654435761u;
    settings_init();
    timeBeginPeriod(1);
    for (int k = 0; k < GUN_COUNT; k++) g_snd[k] = make_bang(k);

    WNDCLASSEXW wc; memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = pet_proc;
    wc.style = CS_DBLCLKS;
    wc.hInstance = hi;
    wc.hCursor = LoadCursor(NULL, IDC_HAND);
    wc.hIcon = LoadIconW(hi, MAKEINTRESOURCEW(1));
    wc.lpszClassName = L"ClockwiseFamilyPet";
    RegisterClassExW(&wc);
    WNDCLASSEXW wb = wc;
    wb.lpfnWndProc = DefWindowProcW; wb.style = 0; wb.lpszClassName = L"ClockwiseFamilyBubble";
    RegisterClassExW(&wb);
    WNDCLASSEXW wg = wb;
    wg.lpszClassName = L"ClockwiseFamilyBlood";
    RegisterClassExW(&wg);
    WNDCLASSEXW wk = wb;
    wk.lpfnWndProc = ctl_proc; wk.lpszClassName = L"ClockwiseFamilyCtl";
    RegisterClassExW(&wk);

    g_ctl = CreateWindowExW(WS_EX_TOOLWINDOW, wk.lpszClassName, L"Clockwise & family", WS_POPUP, 0, 0, 0, 0, NULL, NULL, hi, NULL);
    if (!g_ctl) return 1;
    g_taskbar_created = RegisterWindowMessageW(L"TaskbarCreated");
    tray_add();

    if (!load_art()) {
        MessageBoxW(NULL, L"The built-in art is missing or damaged. Please download Clockwise.exe again.", L"Clockwise & family", MB_OK | MB_ICONINFORMATION);
        return 0;
    }
#ifdef CW_MODS
    g_plat_keys = game_keys;
#endif
    core_init();
    if (ini_get(L"General", L"size", -1) < 0) g_size = SIZE_BIG;    /* Big until another size is picked */
    refresh_plats();
    spawn_starters();

    QueryPerformanceFrequency(&g_qpf);
    g_frame_q = g_qpf.QuadPart / 60;
    LARGE_INTEGER now; QueryPerformanceCounter(&now); g_next = now.QuadPart;
    discord_init();
    update_tidy();
    if (ini_get(L"General", L"studio_open", 1)) open_studio();
    SetTimer(g_ctl, TIMER_ID, 15, NULL);

    MSG msg;
    while (!g_quit) {
        QueryPerformanceCounter(&now);
        long long wait = g_next - now.QuadPart;
        DWORD ms = wait > 0 ? (DWORD)((wait * 1000 + g_qpf.QuadPart - 1) / g_qpf.QuadPart) : 0;
        MsgWaitForMultipleObjectsEx(0, NULL, ms, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) { g_quit = 1; break; }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (!g_quit) run_frames();
    }
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive) despawn(&g_pets[i]);
    discord_shutdown();
    Shell_NotifyIconW(NIM_DELETE, &g_nid);
    timeEndPeriod(1);
    return 0;
}
