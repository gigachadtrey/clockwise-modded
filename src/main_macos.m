/*
 * Clockwise & family -- desktop pets for macOS.
 * This file is only the Mac side: windows, drawing, speech bubbles, menus, the menu-bar icon, input, timing,
 * the blood layer and sounds. Everything the pets do lives in core.h (shared with the Windows build's main.c).
 *
 *   Right-click a pet (or the menu-bar icon) for the menu: friends, hanging out, accessories, gun, physics toys, size, bye.
 *   Click = poke, drag = pick up (throw by letting go mid-swing), rub over the head = pet, double-click = hop.
 *   Settings, outfits and physics toys are saved in the user defaults of com.clockwise.desktop-pets.
 *
 * Coordinates are points, origin at the top-left of the primary display, y down.
 */
#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#import <WebKit/WebKit.h>
#include <stdint.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/un.h>

typedef uintptr_t Window;          /* other apps: CGWindowID; our pets: a serial number */
#define CW_CURSOR_GRAB 1
#define CW_ROPE 1
#define CW_AI 1
#define CW_MODS 1
#define CW_ASSET "Clockwise-macos-universal-intel-arm.zip"
static double g_hands_off;           /* until then no pet takes clicks: one of them is pressing a button */
#include "core.h"
#include "ui.h"
#include "httpd.h"
#include "mac_wait.h"
static void open_studio(void);
#include "icon_png.h"

/* ------------------------------------------------------------------ Discord Rich Presence IPC */
/* Discord IPC frame: 4-byte LE opcode, 4-byte LE length, then JSON.
   Opcodes: 0 handshake, 1 frame, 2 close, 3 ping, 4 pong.
   Flow: connect to discord-ipc-N, send handshake, wait for the READY frame,
   only then send SET_ACTIVITY. Pings must be answered with pongs. */
#define DISCORD_IPC_MAX 4096
static int g_discord_sock = -1;
static int g_discord_state;                      /* 0 = offline, 1 = handshake sent, 2 = ready */
static int g_discord_assets = 1;
static time_t g_discord_retry_at, g_discord_handshake_at, g_discord_last_set;
static long long g_discord_start_ms;
static unsigned char g_discord_rx[DISCORD_IPC_MAX];
static int g_discord_rxlen;
#ifdef MSG_NOSIGNAL
#define CW_SEND_FLAGS MSG_NOSIGNAL
#else
#define CW_SEND_FLAGS 0
#endif

static const char *discord_client_id(void)
{
    const char *e = getenv("CLOCKWISE_DISCORD_CLIENT_ID");
    return (e && *e) ? e : "1586507911167737905";
}

static int discord_send(int op, const char *json)
{
    if (g_discord_sock < 0) return 0;
    size_t len = strlen(json);
    unsigned char hdr[8];
    uint32_t o = (uint32_t)op, l = (uint32_t)len;
    memcpy(hdr, &o, 4); memcpy(hdr + 4, &l, 4);
    if (send(g_discord_sock, hdr, 8, CW_SEND_FLAGS) != 8) return 0;
    if (send(g_discord_sock, json, len, CW_SEND_FLAGS) != (ssize_t)len) return 0;
    return 1;
}

static void discord_close(void)
{
    if (g_discord_sock >= 0) close(g_discord_sock);
    g_discord_sock = -1;
    g_discord_state = 0;
    g_discord_rxlen = 0;
}

/* a button under the status. (Discord shows it to everybody else, not on your own profile) */
#define DISCORD_BUTTONS "\"buttons\":[{\"label\":\"Download\",\"url\":\"https://github.com/gigachadtrey/clockwise-modded/releases\"}]"
static void discord_send_activity(void)
{
    if (!g_discord_start_ms) g_discord_start_ms = (long long)time(NULL) * 1000LL;
    char json[768];
    if (g_discord_assets)
        snprintf(json, sizeof json,
            "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":%d,\"activity\":{"
            "\"state\":\"Playing with desktop pets\",\"details\":\"Clockwise & family\","
            "\"assets\":{\"large_image\":\"clockwise\",\"large_text\":\"Clockwise\"},"
            "\"timestamps\":{\"start\":%lld},\"instance\":false," DISCORD_BUTTONS "}},\"nonce\":\"cw-1\"}",
            (int)getpid(), g_discord_start_ms);
    else
        snprintf(json, sizeof json,
            "{\"cmd\":\"SET_ACTIVITY\",\"args\":{\"pid\":%d,\"activity\":{"
            "\"state\":\"Playing with desktop pets\",\"details\":\"Clockwise & family\","
            "\"timestamps\":{\"start\":%lld},\"instance\":false," DISCORD_BUTTONS "}},\"nonce\":\"cw-1\"}",
            (int)getpid(), g_discord_start_ms);
    g_discord_last_set = time(NULL);
    if (!discord_send(1, json)) discord_close();
}

static int discord_try_path(const char *path)
{
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd < 0) return 0;
    int nosig = 1; setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &nosig, sizeof nosig);
    fcntl(fd, F_SETFL, O_NONBLOCK);              /* a Discord that hangs must not hang the pets: what does not fit is dropped and it connects again */
    struct sockaddr_un addr;
    memset(&addr, 0, sizeof addr);
    addr.sun_family = AF_UNIX;
    if (strlen(path) >= sizeof(addr.sun_path)) { close(fd); return 0; }
    strcpy(addr.sun_path, path);
    if (connect(fd, (struct sockaddr *)&addr, sizeof addr) != 0) { close(fd); return 0; }
    g_discord_sock = fd;
    return 1;
}

static int discord_connect(void)
{
    const char *tmp = getenv("TMPDIR");
    const char *home = getenv("HOME");
    for (int i = 0; i < 10; i++) {
        char path[512];
        int ok = 0;
        if (tmp && *tmp) { snprintf(path, sizeof path, "%s/discord-ipc-%d", tmp, i); ok = discord_try_path(path); }
        if (!ok && tmp && *tmp) { snprintf(path, sizeof path, "%s/.discord/discord-ipc-%d", tmp, i); ok = discord_try_path(path); }
        if (!ok && home && *home) { snprintf(path, sizeof path, "%s/.discord/ipc-%d", home, i); ok = discord_try_path(path); }
        if (!ok) { snprintf(path, sizeof path, "/tmp/discord-ipc-%d", i); ok = discord_try_path(path); }
        if (!ok) continue;
        g_discord_rxlen = 0;
        g_discord_state = 1;
        char json[128];
        snprintf(json, sizeof json, "{\"v\":1,\"client_id\":\"%s\"}", discord_client_id());
        if (!discord_send(0, json)) { discord_close(); continue; }
        g_discord_handshake_at = time(NULL);
        return 1;
    }
    return 0;
}

static void discord_frame(uint32_t op, char *msg)
{
    if (op == 3) { if (!discord_send(4, msg)) discord_close(); return; }   /* ping -> pong */
    if (op == 2) { discord_close(); return; }                              /* closed by Discord */
    if (op != 1) return;                                                   /* frame (READY / command replies) */
    if (strstr(msg, "\"READY\"")) {
        g_discord_state = 2;
        discord_send_activity();
        return;
    }
    if (g_discord_state == 1) { discord_close(); return; }                 /* handshake refused */
    if (strstr(msg, "\"evt\":\"ERROR\"") || strstr(msg, "\"evt\": \"ERROR\"")) {
        if (g_discord_assets) { g_discord_assets = 0; discord_send_activity(); }   /* no art asset on the app: text only */
        return;
    }
    /* SET_ACTIVITY replies echo the accepted activity. If our large_image is missing from the echo,
       the Discord app has no art asset saved under that name (Discord silently drops images it doesn't
       know) - resend once without assets so the presence still says something useful. */
    if (g_discord_assets && strstr(msg, "SET_ACTIVITY") && strstr(msg, "\"application_id\"") &&
        !strstr(msg, "\"large_image\"")) {
        g_discord_assets = 0;
        discord_send_activity();
    }
}

/* Non-blocking read of Discord's replies: answers pings, catches close/ERROR frames and READY. */
static void discord_poll(void)
{
    while (g_discord_sock >= 0) {
        if (g_discord_rxlen >= (int)sizeof g_discord_rx) { discord_close(); return; }
        ssize_t n = recv(g_discord_sock, g_discord_rx + g_discord_rxlen,
                         sizeof g_discord_rx - (size_t)g_discord_rxlen, MSG_DONTWAIT);
        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) break;
            if (errno == EINTR) continue;
            discord_close();
            return;
        }
        if (n == 0) { discord_close(); return; }
        g_discord_rxlen += (int)n;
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
        if (g_discord_sock < 0) return;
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
    time_t now = time(NULL);
    if (g_discord_sock < 0) {
        if (now < g_discord_retry_at) return;
        if (!discord_connect()) { g_discord_retry_at = now + 3; return; }
        return;                                   /* wait for READY on a later tick */
    }
    discord_poll();
    if (g_discord_sock < 0) { g_discord_retry_at = now + 3; return; }
    if (g_discord_state == 1 && now - g_discord_handshake_at > 5) {
        discord_close();
        g_discord_retry_at = now + 3;
        return;
    }
    if (g_discord_state == 2 && now - g_discord_last_set >= 15)
        discord_send_activity();                  /* periodic refresh */
}

/* ------------------------------------------------------------------ small helpers */
static NSString *wstr(const wchar_t *w)
{
    NSString *s = [[NSString alloc] initWithBytes:w length:wcslen(w) * sizeof(wchar_t) encoding:NSUTF32LittleEndianStringEncoding];
    return s ? s : @"";
}
static void wcopy(NSString *s, wchar_t *out, int cap)
{
    NSData *d = [s dataUsingEncoding:NSUTF32LittleEndianStringEncoding];
    int n = (int)(d.length / sizeof(wchar_t));
    if (n > cap - 1) n = cap - 1;
    if (n > 0) memcpy(out, d.bytes, (size_t)n * sizeof(wchar_t));
    out[n < 0 ? 0 : n] = 0;
}
static CGFloat primary_height(void) { return NSScreen.screens.count ? NSScreen.screens[0].frame.size.height : 0; }
/* The engine works in the screen's own pixels, so the pets are sharp on Retina; macOS counts in points. g_k pixels a point, everything
   that crosses over is converted: here and in ai_mac.h. */
static double mac_k(void)
{
    static double k;
    if (!k && NSScreen.screens.count) { k = 1; for (NSScreen *s in NSScreen.screens) if (s.backingScaleFactor > k) k = s.backingScaleFactor; }
    return k ? k : 1;
}
static NSRect cocoa_rect(int x, int y, int w, int h) { double k = mac_k(); return NSMakeRect(x / k, primary_height() - (y + h) / k, w / k, h / k); }
static NSPoint cocoa_point(double x, double y) { double k = mac_k(); return NSMakePoint(x / k, primary_height() - y / k); }
static CGPoint cg_point(double x, double y) { double k = mac_k(); return CGPointMake(x / k, y / k); }
#ifdef CW_MODS
static unsigned game_keys(void)      /* for cw.keys() of the mods: these nine and no others */
{
    static const CGKeyCode K[9] = { 123, 124, 126, 125, 13, 0, 1, 2, 49 }; unsigned b = 0;
    for (int i = 0; i < 9; i++) if (CGEventSourceKeyState(kCGEventSourceStateCombinedSessionState, K[i])) b |= 1u << i;
    return b;
}
#endif
static void pointer_pos(int *x, int *y)
{
    NSPoint m = [NSEvent mouseLocation];
    *x = (int)lround(m.x * mac_k());
    *y = (int)lround((primary_height() - m.y) * mac_k());
}
static void cursor_warp(int x, int y)
{
    static int once;
    if (!once) { once = 1; CGSetLocalEventsSuppressionInterval(0.0); }   /* otherwise the mouse is dead for 0.25 s after a warp */
    CGWarpMouseCursorPosition(cg_point(x, y));
}
static int mouse_buttons(void) { return (int)[NSEvent pressedMouseButtons]; }
/* premultiplied BGRA, row 0 = top */
static CGImageRef image_from_bits(const uint32_t *bits, int W, int H)
{
    CFDataRef data = CFDataCreate(NULL, (const UInt8 *)bits, (CFIndex)W * H * 4);
    CGDataProviderRef prov = CGDataProviderCreateWithCFData(data);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGImageRef im = CGImageCreate(W, H, 8, 32, (size_t)W * 4, cs, kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little,
                                  prov, NULL, false, kCGRenderingIntentDefault);
    CGColorSpaceRelease(cs); CGDataProviderRelease(prov); CFRelease(data);
    return im;
}

/* ------------------------------------------------------------------ settings */
static NSString *ini_key(const wchar_t *sec, const wchar_t *key) { return [NSString stringWithFormat:@"%@.%@", wstr(sec), wstr(key)]; }
/* physics toys saved by the previous Mac version */
static int old_conf_get(const wchar_t *key, int def)
{
    NSString *path = [NSHomeDirectory() stringByAppendingPathComponent:@"Library/Application Support/Clockwise/clockwise.conf"];
    NSString *text = [NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:NULL];
    NSString *want = [wstr(key) stringByAppendingString:@"="];
    for (NSString *line in [text componentsSeparatedByString:@"\n"])
        if ([line hasPrefix:want]) return [[line substringFromIndex:want.length] intValue];
    return def;
}
static int ini_get(const wchar_t *sec, const wchar_t *key, int def)
{
    id v = [NSUserDefaults.standardUserDefaults objectForKey:ini_key(sec, key)];
    if (v) return [v intValue];
    return wcscmp(sec, L"Physics") ? def : old_conf_get(key, def);
}
static void ini_put(const wchar_t *sec, const wchar_t *key, int v) { [NSUserDefaults.standardUserDefaults setInteger:v forKey:ini_key(sec, key)]; }
static void ini_gets(const wchar_t *sec, const wchar_t *key, wchar_t *out, int cap)
{
    NSString *v = [NSUserDefaults.standardUserDefaults stringForKey:ini_key(sec, key)];
    wcopy(v ? v : @"", out, cap);
}
static void ini_puts(const wchar_t *sec, const wchar_t *key, const wchar_t *v) { [NSUserDefaults.standardUserDefaults setObject:wstr(v) forKey:ini_key(sec, key)]; }

/* ------------------------------------------------------------------ windows of our own */
@interface CWPanel : NSPanel
@end
@implementation CWPanel
- (BOOL)canBecomeKeyWindow { return NO; }
- (BOOL)canBecomeMainWindow { return NO; }
- (NSRect)constrainFrameRect:(NSRect)r toScreen:(NSScreen *)s { (void)s; return r; }   /* may hang off any edge */
@end

@interface CWView : NSView { @public int who; }     /* -1: not a pet */
@end

static void pet_mouse_down(int who, int clicks);
static void pet_mouse_dragged(int who);
static void pet_mouse_up(int who);
static void queue_menu(int who);

@implementation CWView
- (BOOL)acceptsFirstMouse:(NSEvent *)e { (void)e; return YES; }
- (void)mouseDown:(NSEvent *)e
{
    if (e.modifierFlags & NSEventModifierFlagControl) { queue_menu(who); return; }
    pet_mouse_down(who, (int)e.clickCount);
}
- (void)mouseDragged:(NSEvent *)e { (void)e; pet_mouse_dragged(who); }
- (void)mouseUp:(NSEvent *)e { (void)e; pet_mouse_up(who); }
- (void)rightMouseDown:(NSEvent *)e { (void)e; queue_menu(who); }
@end

static NSInteger g_level = NSStatusWindowLevel;       /* the pets' own level; bubbles are one above it, blood and ropes one below */
static CWPanel *new_panel(NSInteger level, int who)
{
    CWPanel *p = [[CWPanel alloc] initWithContentRect:cocoa_rect(0, 0, 10, 10)
                                            styleMask:NSWindowStyleMaskBorderless | NSWindowStyleMaskNonactivatingPanel
                                              backing:NSBackingStoreBuffered defer:NO];
    p.opaque = NO; p.backgroundColor = NSColor.clearColor; p.hasShadow = NO;
    p.level = level;
    p.collectionBehavior = NSWindowCollectionBehaviorCanJoinAllSpaces | NSWindowCollectionBehaviorStationary |
                           NSWindowCollectionBehaviorFullScreenAuxiliary | NSWindowCollectionBehaviorIgnoresCycle;
    p.hidesOnDeactivate = NO; p.releasedWhenClosed = NO; p.animationBehavior = NSWindowAnimationBehaviorNone;
    p.ignoresMouseEvents = YES;
    CWView *v = [[CWView alloc] initWithFrame:NSMakeRect(0, 0, 10, 10)];
    v->who = who; v.wantsLayer = YES;
    v.layer.contentsGravity = kCAGravityResize;
    p.contentView = v;
    return p;
}
static void panel_picture(CWPanel *panel, const uint32_t *bits, int W, int H)
{
    CGImageRef im = image_from_bits(bits, W, H);
    panel.contentView.layer.contents = (__bridge id)im;
    CGImageRelease(im);
}

typedef struct {
    void *wnd, *bub;                               /* CWPanel (retained) */
    uint32_t *bits; int w, h, x, y;                /* what is on screen, for clicks */
    uint32_t *bbits; int bbw, bbh, bx, by;         /* bubble picture (backing pixels) and place */
} PetWin;
#define PW(p) ((PetWin *)(p)->pdat)
#define PANEL(v) ((__bridge CWPanel *)(v))

static uintptr_t g_next_wid = 0x7F000001u;
static int g_quit;
static int g_firing, g_fire_t, g_fire_who = -1;

/* is the point on a visible pixel of this pet? */
static int pet_opaque_at(Pet *p, int x, int y)
{
    PetWin *w = PW(p);
    if (!w || !w->bits) return 0;
    int ix = x - w->x, iy = y - w->y;
    if (ix < 0 || iy < 0 || ix >= w->w || iy >= w->h) return 0;
    return (w->bits[(size_t)iy * w->w + ix] >> 24) > 60;
}
static Pet *pet_at(int x, int y)
{
    NSInteger num = [NSWindow windowNumberAtPoint:cocoa_point(x, y) belowWindowWithWindowNumber:0];
    Pet *first = NULL;
    for (int i = 0; i < WHO_COUNT; i++) {
        Pet *p = &g_pets[i];
        if (!p->alive || !pet_opaque_at(p, x, y)) continue;
        if (PANEL(PW(p)->wnd).windowNumber == num) return p;
        if (!first) first = p;
    }
    return first;
}

static void plat_present(Pet *p, const uint32_t *bits, int W, int H, int x, int y, int alpha)
{
    PetWin *w = PW(p);
    if (!w || W <= 0 || H <= 0) return;
    if (W != w->w || H != w->h) w->bits = (uint32_t *)realloc(w->bits, (size_t)W * H * 4);
    memcpy(w->bits, bits, (size_t)W * H * 4);
    w->w = W; w->h = H; w->x = x; w->y = y;
    CWPanel *panel = PANEL(w->wnd);
    [panel setFrame:cocoa_rect(x, y, W, H) display:NO];
    panel_picture(panel, w->bits, W, H);
    panel.alphaValue = (alpha < 0 ? 0 : alpha > 255 ? 255 : alpha) / 255.0;
}
/* ------------------------------------------------------------------ rope overlay: one click-through panel over every screen */
@interface CWRopeView : NSView { @public int n[ROPE_IDS]; CGPoint pt[ROPE_IDS][ROPE_N]; }
@end
@implementation CWRopeView
- (BOOL)isFlipped { return NO; }
- (void)drawRect:(NSRect)r
{
    (void)r;
    CGContextRef g = NSGraphicsContext.currentContext.CGContext;
    CGContextSetLineCap(g, kCGLineCapRound); CGContextSetLineJoin(g, kCGLineJoinRound);
    for (int i = 0; i < ROPE_IDS; i++) {
        if (!n[i]) continue;
        if (i >= WHO_COUNT + FX_BEAMS) { CGContextSetRGBFillColor(g, 0.59, 0.52, 0.44, 1); for (int k = 0; k < n[i]; k++) CGContextFillEllipseInRect(g, CGRectMake(pt[i][k].x - 2, pt[i][k].y - 2, 4, 4)); continue; }
        if (i >= WHO_COUNT) {
            for (int pass = 0; pass < 2; pass++) {
                if (!pass) CGContextSetRGBStrokeColor(g, 1, 0.08, 0.08, 0.95); else CGContextSetRGBStrokeColor(g, 1, 0.88, 0.84, 1);
                CGContextSetLineWidth(g, pass ? 2 : 6); CGContextBeginPath(g); CGContextMoveToPoint(g, pt[i][0].x, pt[i][0].y); CGContextAddLineToPoint(g, pt[i][1].x, pt[i][1].y); CGContextStrokePath(g);
            }
            continue;
        }
        for (int pass = 0; pass < 2; pass++) {
            CGContextSetStrokeColorSpace(g, CGColorSpaceCreateDeviceRGB());
            if (pass == 0) CGContextSetRGBStrokeColor(g, 0.23, 0.16, 0.08, 1); else CGContextSetRGBStrokeColor(g, 0.78, 0.60, 0.32, 1);
            CGContextSetLineWidth(g, pass == 0 ? 5 : 3);
            CGContextBeginPath(g);
            CGContextMoveToPoint(g, pt[i][0].x, pt[i][0].y);
            for (int k = 1; k < n[i]; k++) CGContextAddLineToPoint(g, pt[i][k].x, pt[i][k].y);
            CGContextStrokePath(g);
        }
        CGContextSetRGBFillColor(g, 0.78, 0.60, 0.32, 1); CGContextFillEllipseInRect(g, CGRectMake(pt[i][0].x - 5, pt[i][0].y - 5, 10, 10));
        CGContextSetRGBStrokeColor(g, 0.23, 0.16, 0.08, 1); CGContextSetLineWidth(g, 1.5); CGContextStrokeEllipseInRect(g, CGRectMake(pt[i][0].x - 5, pt[i][0].y - 5, 10, 10));
    }
}
@end
static CWPanel *g_rope_panel; static CWRopeView *g_rope_view; static NSRect g_rope_frame; static int g_rope_dirty;
static void plat_rope(int id, const int *xy, int cnt)
{
    if (id < 0) {
        if (!g_rope_dirty) return;
        g_rope_dirty = 0;
        int any = 0; for (int i = 0; i < ROPE_IDS; i++) if (g_rope_view && g_rope_view->n[i]) any = 1;
        if (g_rope_panel) { if (any) { [g_rope_panel orderFrontRegardless]; [g_rope_view setNeedsDisplay:YES]; } else [g_rope_panel orderOut:nil]; }
        return;
    }
    if (!g_rope_panel) {
        NSRect u = NSZeroRect; for (NSScreen *s in NSScreen.screens) u = NSUnionRect(u, s.frame);
        g_rope_frame = u;
        g_rope_panel = new_panel(g_level - 1, -1);
        [g_rope_panel setFrame:u display:NO];
        g_rope_view = [[CWRopeView alloc] initWithFrame:NSMakeRect(0, 0, u.size.width, u.size.height)];
        g_rope_panel.contentView = g_rope_view;
    }
    if (!cnt) { if (g_rope_view->n[id]) { g_rope_view->n[id] = 0; g_rope_dirty = 1; } return; }
    double H = primary_height();
    for (int k = 0; k < cnt && k < ROPE_N; k++) g_rope_view->pt[id][k] = CGPointMake(xy[k * 2] / mac_k() - g_rope_frame.origin.x, (H - xy[k * 2 + 1] / mac_k()) - g_rope_frame.origin.y);
    g_rope_view->n[id] = cnt; g_rope_dirty = 1;
}

static void plat_move(Pet *p, int x, int y)
{
    PetWin *w = PW(p);
    if (!w) return;
    w->x = x; w->y = y;
    [PANEL(w->wnd) setFrame:cocoa_rect(x, y, w->w, w->h) display:NO];
    PANEL(w->wnd).alphaValue = p->alpha / 255.0;
}

/* ------------------------------------------------------------------ speech bubbles */
static void plat_bubble_place(Pet *p)
{
    PetWin *w = PW(p);
    if (!w || p->b_life <= 0 || !w->bbits) return;
    double hx, hy; head_center(p, &hx, &hy);
    hy -= FS(p)->head_top10 * 0.1 * p->s + bubble_lift(p);
    int x = (int)lround(hx - p->b_w / 2.0), y = (int)lround(hy - p->b_h - 2 * p->s);
    if (x < p->work_l) x = p->work_l;
    if (x + p->b_w > p->work_r) x = p->work_r - p->b_w;
    if (y < p->work_t) y = p->work_t;
    w->bx = x; w->by = y;
    [PANEL(w->bub) setFrame:cocoa_rect(x, y, p->b_w, p->b_h) display:NO];
    PANEL(w->bub).alphaValue = p->alpha / 255.0;
}
static void plat_bubble_hide(Pet *p) { if (PW(p)) [PANEL(PW(p)->bub) orderOut:nil]; }
static void plat_say(Pet *p, const wchar_t *text, int ticks)
{
    PetWin *w = PW(p);
    if (!w) return;
    double sc = mac_k();                                                           /* crisp text on Retina */
    double fs = g_size < 0.9 ? 0.9 : (g_size > 1.2 ? 1.2 : g_size), k = sc;
    NSMutableParagraphStyle *ps = [NSMutableParagraphStyle new];
    ps.alignment = NSTextAlignmentCenter;
    NSDictionary *attr = @{ NSFontAttributeName: [NSFont systemFontOfSize:13.0 * k * fs weight:NSFontWeightSemibold],
                            NSForegroundColorAttributeName: [NSColor colorWithSRGBRed:34 / 255.0 green:30 / 255.0 blue:42 / 255.0 alpha:1],
                            NSParagraphStyleAttributeName: ps };
    NSString *str = wstr(text);
    NSRect tr = [str boundingRectWithSize:NSMakeSize(190 * k, 10000) options:NSStringDrawingUsesLineFragmentOrigin attributes:attr];
    int tw = (int)ceil(tr.size.width) + 1, th = (int)ceil(tr.size.height);
    int padx = (int)lround(10 * k), pady = (int)lround(5 * k), tail = (int)lround(9 * k), m = 2;
    int bw = tw + 2 * padx, bh = th + 2 * pady;
    if (bw < (int)(34 * k)) bw = (int)(34 * k);
    int W = bw + 2 * m, H = bh + tail + 2 * m;
    free(w->bbits);
    w->bbits = (uint32_t *)malloc((size_t)W * H * 4); w->bbw = W; w->bbh = H;
    for (int i = 0; i < W * H; i++) w->bbits[i] = 0xFFFFFFFFu;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef cg = CGBitmapContextCreate(w->bbits, W, H, 8, (size_t)W * 4, cs, kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little);
    CGColorSpaceRelease(cs);
    CGContextTranslateCTM(cg, 0, H); CGContextScaleCTM(cg, 1, -1);
    [NSGraphicsContext saveGraphicsState];
    NSGraphicsContext.currentContext = [NSGraphicsContext graphicsContextWithCGContext:cg flipped:YES];
    [str drawWithRect:NSMakeRect(m + (bw - tw) / 2, m + pady, tw, th) options:NSStringDrawingUsesLineFragmentOrigin attributes:attr];
    [NSGraphicsContext restoreGraphicsState];
    CGContextRelease(cg);
    bubble_shape(w->bbits, W, H, m, bw, bh, k);
    p->b_w = W; p->b_h = H; p->b_life = ticks * 3;    /* stays up 3x as long, or until the next line */
    panel_picture(PANEL(w->bub), w->bbits, W, H);
    plat_bubble_place(p);
    [PANEL(w->bub) orderFrontRegardless];
}

/* ------------------------------------------------------------------ pet windows */
static void plat_pet_create(Pet *p)
{
    PetWin *w = (PetWin *)calloc(1, sizeof(PetWin));
    p->pdat = w;
    w->wnd = (__bridge_retained void *)new_panel(g_level, p->who);
    w->bub = (__bridge_retained void *)new_panel(g_level + 1, -1);
    p->wnd = g_next_wid++; p->bub = g_next_wid++;
    [PANEL(w->wnd) orderFrontRegardless];
}
static int plat_button(void) { return (NSEvent.pressedMouseButtons & 1) != 0; }
static void plat_ghost_top(Pet *p) { PetWin *w = PW(p); if (w) [PANEL(w->wnd) orderFrontRegardless]; }
static void plat_ghost_touch(Pet *p, int on) { PetWin *w = PW(p); if (w && !on) PANEL(w->wnd).ignoresMouseEvents = YES; }      /* (on: only while the pointer is over it, see poll_pointer) */
static void plat_pet_destroy(Pet *p)
{
    PetWin *w = PW(p);
    if (!w) return;
    if (g_fire_who == p->who) { g_firing = 0; g_fire_who = -1; }
    CWPanel *a = (__bridge_transfer CWPanel *)w->wnd, *b = (__bridge_transfer CWPanel *)w->bub;
    [a orderOut:nil]; [b orderOut:nil];
    free(w->bits); free(w->bbits); free(w); p->pdat = NULL;
}

/* his screen: work area (without the menu bar and Dock) and its whole rectangle */
static void screen_rects(NSScreen *s, int out_work[4], int out_full[4])
{
    NSRect r[2] = { s.visibleFrame, s.frame };
    int *o[2] = { out_work, out_full };
    for (int i = 0; i < 2; i++) {
        double k = mac_k();
        o[i][0] = (int)lround(r[i].origin.x * k);
        o[i][1] = (int)lround((primary_height() - (r[i].origin.y + r[i].size.height)) * k);
        o[i][2] = (int)lround((r[i].origin.x + r[i].size.width) * k);
        o[i][3] = (int)lround((primary_height() - r[i].origin.y) * k);
    }
}
static int plat_mon_at(double x, double y, int work[4], int mon[4])
{
    NSPoint c = cocoa_point(x, y);
    for (NSScreen *s in NSScreen.screens) if (NSPointInRect(c, s.frame)) { screen_rects(s, work, mon); return 1; }
    return 0;
}
static void plat_pet_monitor(Pet *p)
{
    NSPoint c = cocoa_point(p->px, p->py - 60 * p->s);
    NSScreen *best = NSScreen.screens.firstObject;
    for (NSScreen *s in NSScreen.screens) if (NSPointInRect(c, s.frame)) { best = s; break; }
    if (p->dpi_k != mac_k()) { p->dpi_k = mac_k(); if (p->pdat && p->s > 0) rescale(p); }       /* pixels a point, see mac_k */
    if (!best) return;
    int w[4], f[4]; screen_rects(best, w, f);
    p->work_l = w[0]; p->work_t = w[1]; p->work_r = w[2]; p->work_b = w[3];
    p->mon_l = f[0]; p->mon_t = f[1]; p->mon_r = f[2]; p->mon_b = f[3];
}
static void plat_quit(void) { g_quit = 1; }

/* ------------------------------------------------------------------ other apps' windows */
static int info_rect(NSDictionary *d, int *x0, int *yt, int *x1, int *yb)
{
    CGRect r;
    CFDictionaryRef b = (__bridge CFDictionaryRef)d[(id)kCGWindowBounds];
    if (!b || !CGRectMakeWithDictionaryRepresentation(b, &r)) return 0;
    double k = mac_k();
    *x0 = (int)lround(r.origin.x * k); *yt = (int)lround(r.origin.y * k);
    *x1 = (int)lround((r.origin.x + r.size.width) * k); *yb = (int)lround((r.origin.y + r.size.height) * k);
    return 1;
}
static int win_rect(Window w, int *x0, int *yt, int *x1, int *yb)
{
    if (!w) return 0;
    NSArray *list = CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionIncludingWindow, (CGWindowID)w));
    NSDictionary *d = list.firstObject;
    if (!d || ![d[(id)kCGWindowIsOnscreen] boolValue]) return 0;          /* closed or minimised */
    return info_rect(d, x0, yt, x1, yb);
}
/* Moving another app's window takes the Accessibility permission (System Settings > Privacy & Security). We ask once. */
static void plat_win_nudge(Window w, int dx, int dy, int dw, int dh)
{
    static int asked;
    if (!AXIsProcessTrusted()) {
        if (!asked) { asked = 1; AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)@{ (__bridge id)kAXTrustedCheckOptionPrompt : @YES }); }
        return;
    }
    mac_nudge((CGWindowID)w, dx, dy, dw, dh, mac_k());
}
/* Some games fill the screen with a window that sits above status windows, which hid the pets. While the app in front does that, go one
   step above it. (Apps in a fullscreen Space need nothing: new_panel lets the pets join those.) */
static NSInteger level_wanted(NSArray *list, pid_t front)
{
    NSInteger want = NSStatusWindowLevel;
    for (NSDictionary *d in list) {
        int layer = [d[(id)kCGWindowLayer] intValue], x0, yt, x1, yb;
        if (layer < NSStatusWindowLevel - 1 || layer > CGShieldingWindowLevel() - 10 || [d[(id)kCGWindowOwnerPID] intValue] != front) continue;
        if ([d[(id)kCGWindowAlpha] doubleValue] < 0.5 || !info_rect(d, &x0, &yt, &x1, &yb)) continue;
        for (NSScreen *s in NSScreen.screens) if (x1 - x0 >= s.frame.size.width * mac_k() && yb - yt >= (s.frame.size.height - 40) * mac_k() && layer + 2 > want) want = layer + 2;     /* (+ 2: the blood goes above it too) */
    }
    return want;
}
static void set_level(NSInteger want);
static void refresh_plats(void)
{
    plats_begin();
    static int checked;              /* ask for Accessibility at start, not at the first shove */
    if (!checked) { checked = 1; if (ini_get(L"General", L"move_windows", 1) && !AXIsProcessTrusted()) AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)@{ (__bridge id)kAXTrustedCheckOptionPrompt : @YES }); }
    NSArray *list = CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly | kCGWindowListExcludeDesktopElements, kCGNullWindowID));
    int me = getpid();
    set_level(level_wanted(list, NSWorkspace.sharedWorkspace.frontmostApplication.processIdentifier));
    for (NSDictionary *d in list) {                                  /* front to back */
        int layer = [d[(id)kCGWindowLayer] intValue];
        if (layer != 0 || [d[(id)kCGWindowOwnerPID] intValue] == me) continue;
        if ([d[(id)kCGWindowAlpha] doubleValue] < 0.5) continue;
        int x0, yt, x1, yb;
        if (!info_rect(d, &x0, &yt, &x1, &yb) || x1 - x0 < 40 || yb - yt < 30) continue;
        plats_window((Window)[d[(id)kCGWindowNumber] unsignedIntValue], x0, yt, x1, yb, 1);
    }
    if (NSScreen.screens.count) {
        int w[4], f[4]; screen_rects(NSScreen.screens[0], w, f);
        work_l = w[0]; work_t = w[1]; work_r = w[2]; work_b = w[3];
    }
}

/* ------------------------------------------------------------------ blood layer: a click-through window per screen */
typedef struct { int used, idle, x, y, w, h; void *wnd; uint32_t *bits; Blood *b; } Gore;
#define MAX_GORE 6
static Gore g_gore[MAX_GORE];
static void set_level(NSInteger want)
{
    if (want == g_level) return;
    g_level = want;
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && g_pets[i].pdat) { PANEL(PW(&g_pets[i])->wnd).level = want; PANEL(PW(&g_pets[i])->bub).level = want + 1; }
    for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used) PANEL(g_gore[i].wnd).level = want - 1;
    if (g_rope_panel) g_rope_panel.level = want - 1;
}

static void gore_free(Gore *g)
{
    if (!g->used) return;
    CWPanel *p = (__bridge_transfer CWPanel *)g->wnd;
    [p orderOut:nil];
    free(g->bits); free(g->b);
    memset(g, 0, sizeof(*g));
}
static Gore *gore_for(Pet *p)
{
    int x = p->work_l, y = p->work_t, w = p->work_r - p->work_l, h = p->work_b - p->work_t;
    for (int i = 0; i < MAX_GORE; i++)
        if (g_gore[i].used && g_gore[i].x == x && g_gore[i].y == y && g_gore[i].w == w && g_gore[i].h == h) { g_gore[i].idle = 0; return &g_gore[i]; }
    for (int i = 0; i < MAX_GORE; i++) {
        Gore *g = &g_gore[i];
        if (g->used || w <= 0 || h <= 0) continue;
        g->bits = (uint32_t *)calloc((size_t)w * h, 4);
        g->b = (Blood *)malloc(sizeof(Blood));
        if (!g->bits || !g->b) { free(g->bits); free(g->b); memset(g, 0, sizeof(*g)); return NULL; }
        bl_init(g->b, w, h, (float)p->s);
        g->b->dirty = 0;
        g->x = x; g->y = y; g->w = w; g->h = h; g->used = 1;
        CWPanel *panel = new_panel(g_level - 1, -1);        /* the pets stay in front of the blood */
        [panel setFrame:cocoa_rect(x, y, w, h) display:NO];
        [panel orderFrontRegardless];
        g->wnd = (__bridge_retained void *)panel;
        return g;
    }
    return NULL;
}
static Blood *plat_blood(Pet *p, float *ox, float *oy)
{
    Gore *g = gore_for(p);
    if (!g) return NULL;
    *ox = (float)g->x; *oy = (float)g->y;
    return g->b;
}
static void plat_blood_release(Pet *p) { for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used) bl_release(g_gore[i].b, p); }
static void plat_blood_clear(void) { for (int i = 0; i < MAX_GORE; i++) if (g_gore[i].used) bl_clear(g_gore[i].b); }

/* stains on a window move with it; if its top edge is gone (closed, minimised, covered) they go too */
static void gore_track(Gore *g)
{
    Blood *b = g->b;
    void *done[48]; int nd = 0;
    for (int i = 0; i < BL_MAXS; i++) {
        BSplat *sp = &b->sp[i];
        if (!sp->used || !sp->tag) continue;
        void *tag = sp->tag;
        int seen = 0;
        for (int k = 0; k < nd; k++) if (done[k] == tag) seen = 1;
        if (seen) continue;
        if (nd < 48) done[nd++] = tag;
        int x0, yt, x1, yb;
        if (!win_rect((Window)tag, &x0, &yt, &x1, &yb)) { bl_drop_tag(b, tag); continue; }
        float cx = (float)(x0 - g->x), cy = (float)(yt - g->y), dx = 0, dy = 0;
        int have = 0;
        for (int k = 0; k < BL_MAXS && !have; k++)
            if (b->sp[k].used && b->sp[k].tag == tag && !isnan(b->sp[k].refx)) { dx = cx - b->sp[k].refx; dy = cy - b->sp[k].refy; have = 1; }
        if (have && (fabsf(dx) > 0.5f || fabsf(dy) > 0.5f)) bl_move_tag(b, tag, dx, dy);
        for (int k = 0; k < BL_MAXS; k++) {
            BSplat *q = &b->sp[k];
            if (!q->used || q->tag != tag) continue;
            if (isnan(q->refx)) { q->refx = cx; q->refy = cy; }
            float X = q->x + g->x, Y = q->y + g->y;
            int on = 0;
            for (int j = 0; j < g_nplats && !on; j++)
                if (g_plats[j].win == (Window)tag && g_plats[j].x0 - 2 <= X && X <= g_plats[j].x1 + 2 && fabsf((float)g_plats[j].y - Y) < 3) on = 1;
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
            if (q->y <= g->y + 2 || q->y >= g->y + g->h - 2 || q->x1 < g->x || q->x0 > g->x + g->w) continue;
            rp[n].x0 = (float)(q->x0 - g->x); rp[n].x1 = (float)(q->x1 - g->x); rp[n].y = (float)(q->y - g->y); rp[n].tag = (void *)q->win;
            n++;
        }
        bl_step(g->b, rp, n);
        if (refreshed) gore_track(g);
        int r[4];
        if (bl_draw(g->b, g->bits, r)) panel_picture(PANEL(g->wnd), g->bits, g->w, g->h);
        if (bl_busy(g->b)) g->idle = 0;
        else if (++g->idle > 400) gore_free(g);       /* all dried up: give the memory back */
    }
}

/* ------------------------------------------------------------------ gunshots (made up on the spot, no sound files) */
static NSSound *g_snd[GUN_COUNT];
static void put16(uint8_t *b, int v) { b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *b, uint32_t v) { b[0] = (uint8_t)v; b[1] = (uint8_t)(v >> 8); b[2] = (uint8_t)(v >> 16); b[3] = (uint8_t)(v >> 24); }
static NSData *make_bang(int kind)
{
    const int sr = 22050;
    float dur = kind == GUN_SHOTGUN ? 0.6f : kind == GUN_MACHINE ? 0.12f : 0.36f;
    float body = kind == GUN_SHOTGUN ? 7.5f : kind == GUN_MACHINE ? 34.0f : 13.0f;
    int n = (int)(sr * dur);
    NSMutableData *data = [NSMutableData dataWithLength:44 + (size_t)n * 2];
    uint8_t *buf = (uint8_t *)data.mutableBytes;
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
    return data;
}
static void plat_evil_sound(int which)
{
    static NSSound *s[EVIL_SOUNDS];
    if (!s[which]) s[which] = [[NSSound alloc] initWithData:[NSData dataWithBytes:EVIL_WAV(which) length:EVIL_LEN(which)]];
    [s[which] stop]; [s[which] play];
}
#ifdef CW_MODS
static void plat_mod_sound(int slot, const unsigned char *wav, size_t n)
{
    static NSSound *s[MOD_SOUNDS];
    [s[slot] stop]; if (!wav) { s[slot] = nil; return; }
    if (!s[slot]) s[slot] = [[NSSound alloc] initWithData:[NSData dataWithBytes:wav length:n]];
    [s[slot] play];
}
#endif
static void plat_shot_sound(int weapon)
{
    if (!g_gun_sound || !g_snd[weapon]) return;
    for (int k = 0; k < GUN_COUNT; k++) [g_snd[k] stop];
    [g_snd[weapon] play];
}
/* bang: whoever is under the cursor gets hit */
static void fire(void)
{
    int x, y; pointer_pos(&x, &y);
    plat_shot_sound(g_weapon);
    Pet *p = pet_at(x, y);
    if (p) shoot_pet(p, x, y);
}
static void stop_firing(void) { g_firing = 0; g_fire_who = -1; }

/* ------------------------------------------------------------------ custom accessory pictures */
static uint32_t *plat_load_image(const wchar_t *path, int *ow, int *oh)
{
    NSImage *img = [[NSImage alloc] initWithContentsOfFile:wstr(path)];
    CGImageRef cg = img ? [img CGImageForProposedRect:NULL context:nil hints:nil] : NULL;
    if (!cg) return NULL;
    size_t w = CGImageGetWidth(cg), h = CGImageGetHeight(cg);
    if (!w || !h || w > 8192 || h > 8192) return NULL;
    if (w > 512 || h > 512) {                        /* keep it reasonable: longest side at most 512 px */
        double k = 512.0 / (w > h ? w : h);
        w = (size_t)(w * k + 0.5); h = (size_t)(h * k + 0.5);
        if (w < 1) w = 1;
        if (h < 1) h = 1;
    }
    uint32_t *out = (uint32_t *)calloc(w * h, 4);
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    CGContextRef ctx = CGBitmapContextCreate(out, w, h, 8, w * 4, cs, kCGImageAlphaPremultipliedFirst | kCGBitmapByteOrder32Little);
    CGColorSpaceRelease(cs);
    CGContextSetInterpolationQuality(ctx, kCGInterpolationHigh);
    CGContextDrawImage(ctx, CGRectMake(0, 0, w, h), cg);
    CGContextRelease(ctx);
    *ow = (int)w; *oh = (int)h;
    return out;
}
static void choose_custom_image(Pet *p)
{
    NSOpenPanel *op = [NSOpenPanel openPanel];
    op.message = @"Pick an accessory picture (a PNG with a transparent background looks best)";
    op.allowedFileTypes = @[ @"png", @"jpg", @"jpeg", @"gif", @"bmp", @"tiff", @"heic" ];
    op.level = g_level + 2;
    [NSApp activateIgnoringOtherApps:YES];
    if ([op runModal] != NSModalResponseOK || !p->alive) return;
    wchar_t path[260];
    wcopy(op.URL.path, path, 260);
    if (!custom_set(p, path)) {
        NSAlert *a = [NSAlert new];
        a.messageText = @"Couldn't open that picture.";
        [a runModal];
    }
}

/* ------------------------------------------------------------------ the right-click menu */
static int g_menu_cmd;
#define IDM_BRING_ALL 700          /* Mac menu only; the ids in core.h stop below this */
static void bring_all(Pet *near_pet)
{
    (void)near_pet; g_bring = 1; g_bring_left = 0;
}
@interface CWMenuTarget : NSObject
- (void)pick:(NSMenuItem *)it;
@end
@implementation CWMenuTarget
- (void)pick:(NSMenuItem *)it { g_menu_cmd = (int)it.tag; }
@end
static CWMenuTarget *g_menu_target;

static NSMenu *new_menu(void) { NSMenu *m = [[NSMenu alloc] initWithTitle:@""]; m.autoenablesItems = NO; return m; }
static void add_item(NSMenu *m, NSString *title, int cmd, int checked)
{
    NSMenuItem *it = [m addItemWithTitle:title action:@selector(pick:) keyEquivalent:@""];
    it.target = g_menu_target; it.tag = cmd; it.state = checked ? NSControlStateValueOn : NSControlStateValueOff;
}
static void add_label(NSMenu *m, NSString *title) { [m addItemWithTitle:title action:NULL keyEquivalent:@""].enabled = NO; }
static void add_sep(NSMenu *m) { [m addItem:NSMenuItem.separatorItem]; }
static void add_sub(NSMenu *m, NSString *title, NSMenu *sub) { [m addItemWithTitle:title action:NULL keyEquivalent:@""].submenu = sub; }

static NSMenu *gun_menu(void)
{
    NSMenu *g = new_menu();
    add_item(g, @"Gun mode (click them to shoot)", IDM_GUN, g_gun);
    add_sep(g);
    for (int w = 0; w < GUN_COUNT; w++)
        add_item(g, w == GUN_MACHINE ? @"Machine gun (hold the button)" : wstr(WEAPONS[w].name), IDM_WEAPON + w, g_weapon == w);
    add_sep(g);
    add_item(g, @"Gunshot sound", IDM_GUNSND, g_gun_sound);
    add_item(g, @"Clean up the blood", IDM_CLEAN, 0);
    add_item(g, @"Revive and patch up everyone", IDM_REVIVE_ALL, 0);
    return g;
}
static NSMenu *rope_menu(void)
{
    rope_note_click();                                                   /* the rope hangs from where you right-clicked */
    NSMenu *m = new_menu();
    int any = 0;
    for (int i = 0; i < WHO_COUNT; i++) if (g_pets[i].alive && !g_pets[i].dead) { add_item(m, wstr(CHARS[i].name), IDM_ROPE + i, g_pets[i].rope); any = 1; }
    if (!any) add_item(m, @"Nobody is here", 0, 0);
    add_sep(m);
    { NSMenu *ls = new_menu(); for (int k = 0; k < ROPE_LENS; k++) add_item(ls, wstr(ROPE_LEN_NAME[k]), IDM_ROPE_LEN + k, k == g_rope_k); add_sub(m, @"Rope length", ls); }
    add_item(m, @"Untie everyone", IDM_ROPE_CLEAR, 0);
    return m;
}
static NSMenu *physics_menu(void)
{
    NSMenu *m = new_menu();
    for (int g = 0; g < 5; g++) {
        NSMenu *s = new_menu();
        for (int o = 0; o < 5 && SET_OPT[g][o]; o++) add_item(s, wstr(SET_OPT[g][o]), IDM_SET + g * 10 + o, o == g_set_sel[g]);
        add_sub(m, wstr(SET_NAME[g]), s);
    }
    add_sep(m);
    add_item(m, @"Friends may grab the cursor", IDM_CGRAB, g_cgrab);
    add_item(m, @"Friends may mess with your windows", IDM_WINMOVE, g_winmove);
    return m;
}
static NSMenu *accessories_menu(Pet *p)
{
    NSMenu *am = new_menu(), *cm = new_menu();
    NSArray *slot_title = @[ @"Head", @"Face", @"Neck", @"Back" ];
    for (int sl = 0; sl < SLOT_COUNT; sl++) {
        if (sl) add_sep(am);
        add_label(am, slot_title[sl]);
        for (int i = 0; i < ACC_COUNT; i++)
            if (cw_acc[i].slot == sl)
                add_item(am, wstr(cw_acc[i].name), IDM_ACC + i, p->acc[sl] == i && !(p->cworn && p->cslot == sl));
    }
    add_sep(am);
    add_item(cm, p->cimg ? @"Choose a different image..." : @"Choose an image...", IDM_CUSTOM_LOAD, 0);
    if (p->cimg) {
        add_sep(cm);
        add_item(cm, @"Wear it on the head", IDM_CSLOT + SLOT_HEAD, p->cworn && p->cslot == SLOT_HEAD);
        add_item(cm, @"Wear it on the face", IDM_CSLOT + SLOT_FACE, p->cworn && p->cslot == SLOT_FACE);
        add_item(cm, @"Wear it on the neck", IDM_CSLOT + SLOT_NECK, p->cworn && p->cslot == SLOT_NECK);
        add_sep(cm);
        add_item(cm, @"Small", IDM_CSIZE + 0, p->csize == 0);
        add_item(cm, @"Medium", IDM_CSIZE + 1, p->csize == 1);
        add_item(cm, @"Big", IDM_CSIZE + 2, p->csize == 2);
        add_sep(cm);
        add_item(cm, @"Remove custom image", IDM_CUSTOM_DEL, 0);
    }
    add_sub(am, @"Custom image", cm);
    add_item(am, @"Evil Gotham", IDM_EVIL, p->evil);
    add_item(am, @"Basic Bee (pet)", IDM_BEE, p->bee);
    add_item(am, @"Basic Cat (pet)", IDM_CAT, p->cat);
    add_item(am, @"Take everything off", IDM_ACC_CLEAR, 0);
    return am;
}
static NSMenu *build_menu(Pet *p)
{
    NSMenu *m = new_menu(), *sz = new_menu(), *fr = new_menu();
    NSString *name = p ? wstr(CHARS[p->who].name) : nil;
    if (p && p->dead) {
        add_label(m, [name stringByAppendingString:@" (down)"]);
        add_sep(m);
        add_item(m, [@"Revive " stringByAppendingString:name], IDM_REVIVE, 0);
        add_sub(m, @"Accessories", accessories_menu(p));
    } else if (p) {
        add_label(m, name);
        add_sep(m);
        if (p->nwounds) add_item(m, [@"Patch up " stringByAppendingString:name], IDM_PATCH, 0);
        add_item(m, [NSString stringWithFormat:@"Talk to %@...", name], IDM_TALKTO, 0); add_item(m, @"Talk to everyone...", IDM_TALKALL, 0); add_item(m, @"Edit personality...", IDM_PERSONA, 0);
        if (p->who == WHO_VERITY) add_item(m, @"Say his voice line", IDM_HELLO, 0);
        if (can_rampage(p)) add_item(m, @"Go on a rampage (cheese pull)", IDM_RAMPAGE, 0);
        add_item(m, @"RKO somebody", IDM_RKO, 0);
        if (p->who == WHO_GURT) add_item(m, zd_on(p) ? @"Turn back into Gurt" : @"Turn into Evil Gurt", IDM_ZANDRO, 0);
        if (p->who == WHO_CIRCUIT) add_item(m, zd_on(p) ? @"Turn back into Circuit" : @"Turn into the Zandronum Demon", IDM_ZANDRO, 0);
        if (round_one(p)) add_item(m, @"Roll super fast", IDM_ROLL, 0);
        if (round_one(p)) add_item(m, @"Bounce all over the screen", IDM_BOUNCE, 0);
        if (g_zap && p->who == WHO_BREAD) add_item(m, @"Zap somebody (toaster)", IDM_ZAPNOW, 0);
        if (p->who == WHO_SUNDS) add_item(m, @"Throw bones at somebody", IDM_BONES, 0);
        if (p->who == WHO_SUNDS) add_item(m, @"Gaster blasters (with green hats)", IDM_GASTER, 0);
        if (g_kill && p->who == WHO_CLOCKWISE) add_item(m, @"Kill somebody (for real)", IDM_KILLNOW, 0);
        if (ai_busy()) add_item(m, @"Stop what you're doing", IDM_AISTOP, 0);
        for (int i = 0, n = mod_menu_build(p); i < n; ) {
            int g = g_mline[i].g; NSMenu *to = g ? new_menu() : m;
            for (; i < n && g_mline[i].g == g; i++) add_item(to, wstr(g_mline[i].t), g_mline[i].cmd, g_mline[i].on);
            if (g) add_sub(m, wstr(g_mline_g[g]), to);
        }
        add_item(m, @"Say something", IDM_SAY, 0);
        add_item(m, @"Wave", IDM_WAVE, 0);
        add_item(m, @"Sit down", IDM_SIT, 0);
        add_item(m, @"Follow my cursor", IDM_FOLLOW, 0);
        add_item(m, @"Jump onto a window", IDM_JUMP, 0);
        add_item(m, @"Hang from a window", IDM_HANG, 0);
        add_item(m, @"Sit on a ledge", IDM_EDGE, 0);
        add_item(m, @"Climb a wall", IDM_CLIMB_UP, 0);
        add_item(m, @"Climb down and hang underneath", IDM_CLIMB_DOWN, 0);
        if (p->who == WHO_CLOCKWISE)
            add_item(m, p->set == SET_CLOCK ? @"Switch to teen head" : @"Switch to clock head", IDM_HEAD, 0);
        NSMenu *hm = new_menu();
        int anyone = 0;
        for (int i = 0; i < WHO_COUNT; i++) {
            if (i == p->who || !g_pets[i].alive) continue;
            add_item(hm, wstr(CHARS[i].name), IDM_WITH + i, 0);
            anyone = 1;
        }
        if (!anyone) add_label(hm, @"Nobody else is here (Bring a friend)");
        add_sep(hm);
        add_item(hm, @"With 2 people", IDM_WITH_N + 2, 0); add_item(hm, @"With 3 people", IDM_WITH_N + 3, 0);
        add_item(hm, @"With 4 people", IDM_WITH_N + 4, 0); add_item(hm, @"With a lot of people", IDM_WITH_N, 0);
        add_sub(m, @"Hang out with", hm);
        add_sub(m, @"Accessories", accessories_menu(p));
    }
    add_sub(m, @"Gun", gun_menu());
    add_sub(m, @"Rope on my cursor", rope_menu());
    add_sub(m, @"Physics toys", physics_menu());
    int any = 0;
    for (int k = 0, i; k < WHO_COUNT; k++)
        if (i = who_nth(k), !g_pets[i].alive && who_exists(i)) { add_item(fr, wstr(CHARS[i].name), IDM_BRING + i, 0); any = 1; }
    if (!any) add_label(fr, @"Everyone's here");
    else { NSMenu *all = new_menu(); add_label(all, @"You will probably lag really bad!"); add_item(all, @"Bring just half instead", IDM_BRING_HALF, 0); add_item(all, @"Bring them all anyway", IDM_BRING_ALL, 0); add_sep(fr); add_sub(fr, @"Bring all friends", all); }
    add_sub(m, @"Bring a friend", fr);
    add_item(sz, @"Tiny", IDM_TINY, g_size == SIZE_TINY);
    add_item(sz, @"Medium", IDM_MEDIUM, g_size == SIZE_MEDIUM);
    add_item(sz, @"Big", IDM_BIG, g_size == SIZE_BIG);
    add_sub(m, @"Size", sz);
    add_item(m, @"Discord status", IDM_DISCORD, g_discord_on);
    add_sep(m);
    if (p) add_item(m, [@"Bye " stringByAppendingString:name], IDM_BYE_ONE, 0);
    if (p) add_item(m, @"Starts with app", IDM_MAKE_DEFAULT, is_starter(p->who));
    if (p) add_item(m, [NSString stringWithFormat:@"Bye friends (everyone but %@)", name], IDM_BYE_OTHERS, 0);
    add_item(m, @"Settings and character creator...", IDM_STUDIO, 0);
    add_item(m, @"Bye everyone", IDM_BYE_ALL, 0);
    add_item(m, @"Quit Clockwise", IDM_QUIT, 0);
    return m;
}
static void show_menu(Pet *p)
{
    if (g_gun) stop_firing();        /* the menu comes in gun mode, too */
    static int open;
    if (open || (p && (!p->alive || p->st == ST_BYE))) return;
    open = 1;
    NSMenu *m = build_menu(p);
    g_menu_cmd = 0;
    [NSApp activateIgnoringOtherApps:YES];
    [m popUpMenuPositioningItem:nil atLocation:[NSEvent mouseLocation] inView:nil];   /* returns when closed */
    open = 0;
    int cmd = g_menu_cmd;
    if (!cmd || (p && !p->alive)) return;
    if (cmd == IDM_CUSTOM_LOAD) { if (p) choose_custom_image(p); return; }
    if (cmd == IDM_BRING_ALL) { bring_all(p); return; }
    if (cmd == IDM_STUDIO) { open_studio(); return; }
    if (cmd == IDM_TALKTO) { if (p) ai_menu_talk(p); return; }
    if (cmd == IDM_AISTOP) { ai_request("aistop", ""); return; }
    handle_cmd(p, cmd);
}
/* open the menu after the current event has been handled */
/* ------------------------------------------------------------------ the settings and character creator window */
static int plat_custom_file(int slot, char *path, int cap)
{
    NSString *dir = [NSSearchPathForDirectoriesInDomains(NSApplicationSupportDirectory, NSUserDomainMask, YES).firstObject stringByAppendingPathComponent:@"Clockwise"];
    if (!dir) return 0;
    [NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:NULL];
    snprintf(path, (size_t)cap, "%s/custom%d.cwc", dir.fileSystemRepresentation, slot);
    return 1;
}
/* the picture on the clipboard as a base64 PNG: a copied image, or a copied picture file */
static NSString *clipboard_png(void)
{
    NSPasteboard *pb = NSPasteboard.generalPasteboard;
    NSImage *img = nil;
    NSArray<NSURL *> *urls = [pb readObjectsForClasses:@[ NSURL.class ] options:@{ NSPasteboardURLReadingFileURLsOnlyKey : @YES }];
    if (urls.count) img = [[NSImage alloc] initWithContentsOfURL:urls.firstObject];   /* a file: not its icon */
    else img = [[NSImage alloc] initWithPasteboard:pb];
    NSData *tiff = img.TIFFRepresentation;
    NSData *png = tiff ? [[NSBitmapImageRep imageRepWithData:tiff] representationUsingType:NSBitmapImageFileTypePNG properties:@{}] : nil;
    return png ? [png base64EncodedStringWithOptions:0] : @"";
}
@interface CWStudio : NSObject <WKScriptMessageHandler, WKUIDelegate, WKNavigationDelegate, NSWindowDelegate>
@property (strong) NSWindow *window;
@property (strong) WKWebView *web;
@end
@implementation CWStudio
/* an ordinary app (Cmd+Tab, Dock icon) only while the window is open; the pets alone stay out of the way */
- (void)windowWillClose:(NSNotification *)n { (void)n; [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory]; }
- (void)userContentController:(WKUserContentController *)c didReceiveScriptMessage:(WKScriptMessage *)m
{
    (void)c;
    if (![m.body isKindOfClass:NSDictionary.class]) return;
    NSNumber *num = m.body[@"id"]; NSString *req = m.body[@"req"];
    if (![num isKindOfClass:NSNumber.class] || ![req isKindOfClass:NSString.class]) return;
    if ([req isEqualToString:@"paste"]) {          /* only when the page asks, from a button or Cmd+V */
        [self.web evaluateJavaScript:[NSString stringWithFormat:@"cwReply(%d,{data:'%@'})", num.intValue, clipboard_png()] completionHandler:nil];
        return;
    }
    if ([req hasPrefix:@"export "]) {              /* "export NAME" and the file: where should it go? */
        NSRange nl = [req rangeOfString:@"\n"];
        [self.web evaluateJavaScript:[NSString stringWithFormat:@"cwReply(%d,{})", num.intValue] completionHandler:nil];
        if (nl.location == NSNotFound) return;
        NSData *d = [[NSData alloc] initWithBase64EncodedString:[req substringFromIndex:nl.location + 1] options:0];
        NSSavePanel *sp = [NSSavePanel savePanel];
        sp.nameFieldStringValue = [req substringWithRange:NSMakeRange(7, nl.location - 7)];
        [sp beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse r) { if (r == NSModalResponseOK && d) [d writeToURL:sp.URL atomically:YES]; }];
        return;
    }
    char *reply = cw_ui_call(req.UTF8String);
    [self.web evaluateJavaScript:[NSString stringWithFormat:@"cwReply(%d,%s)", num.intValue, reply] completionHandler:nil];
    free(reply);
}
- (void)webView:(WKWebView *)v runOpenPanelWithParameters:(WKOpenPanelParameters *)pars initiatedByFrame:(WKFrameInfo *)fr completionHandler:(void (^)(NSArray<NSURL *> *))done
{
    (void)v; (void)fr;
    NSOpenPanel *o = [NSOpenPanel openPanel];
    o.canChooseDirectories = NO; o.allowsMultipleSelection = pars.allowsMultipleSelection;
    [o beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse r) { done(r == NSModalResponseOK ? o.URLs : nil); }];
}
- (void)webView:(WKWebView *)v decidePolicyForNavigationAction:(WKNavigationAction *)a decisionHandler:(void (^)(WKNavigationActionPolicy))done
{
    (void)v;                                  /* only our own page, nowhere else */
    done([a.request.URL.absoluteString isEqualToString:@"about:blank"] ? WKNavigationActionPolicyAllow : WKNavigationActionPolicyCancel);
}
@end
static CWStudio *g_studio;
static void add_edit_menu(void)               /* without one, copy and paste do nothing in the text boxes */
{
    NSMenu *bar = [[NSMenu alloc] initWithTitle:@""], *app = [[NSMenu alloc] initWithTitle:@"Clockwise"], *edit = [[NSMenu alloc] initWithTitle:@"Edit"], *win = [[NSMenu alloc] initWithTitle:@"Window"];
    [app addItemWithTitle:@"Hide Clockwise" action:@selector(hide:) keyEquivalent:@"h"];
    [app addItemWithTitle:@"Quit Clockwise" action:@selector(terminate:) keyEquivalent:@"q"];
    [edit addItemWithTitle:@"Undo" action:@selector(undo:) keyEquivalent:@"z"];
    [edit addItemWithTitle:@"Redo" action:@selector(redo:) keyEquivalent:@"Z"];
    [edit addItemWithTitle:@"Cut" action:@selector(cut:) keyEquivalent:@"x"];
    [edit addItemWithTitle:@"Copy" action:@selector(copy:) keyEquivalent:@"c"];
    [edit addItemWithTitle:@"Paste" action:@selector(paste:) keyEquivalent:@"v"];
    [edit addItemWithTitle:@"Select All" action:@selector(selectAll:) keyEquivalent:@"a"];
    [win addItemWithTitle:@"Close" action:@selector(performClose:) keyEquivalent:@"w"];
    for (NSMenu *m in @[ app, edit, win ]) [bar addItemWithTitle:m.title action:NULL keyEquivalent:@""].submenu = m;
    NSApp.mainMenu = bar;
}
/* the egui window (studio/) is a program of its own inside the app; it asks us things over 127.0.0.1 */
static NSTask *g_egui;
static int open_egui(void)
{
    if (g_egui.running) {
        NSRunningApplication *app = [NSRunningApplication runningApplicationWithProcessIdentifier:g_egui.processIdentifier];
        g_ui_front++;                               /* it also raises (and un-minimises) itself when it reads this */
        if (@available(macOS 14.0, *)) [NSApp yieldActivationToApplication:app];
        [app unhide]; [app activateWithOptions:NSApplicationActivateAllWindows];
        return 1;
    }
    NSURL *exe = [NSBundle.mainBundle.executableURL.URLByDeletingLastPathComponent URLByAppendingPathComponent:@"ClockwiseStudio"];
    const char *url = [NSFileManager.defaultManager isExecutableFileAtPath:exe.path] ? cw_http_start() : NULL;
    if (!url) return 0;
    NSTask *t = [NSTask new];
    t.executableURL = exe;
    NSMutableDictionary *env = [NSProcessInfo.processInfo.environment mutableCopy];
    env[@"CLOCKWISE_URL"] = @(url);                 /* not on the command line, where anyone could read it */
    t.environment = env;
    if (![t launchAndReturnError:NULL]) return 0;
    g_egui = t;
    return 1;
}
static void open_studio(void)
{
    if (open_egui()) return;                        /* built without it: the web page instead */
    if (!g_studio) {
        g_studio = [CWStudio new];
        NSWindow *w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 1180, 840)
                                                  styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskResizable | NSWindowStyleMaskMiniaturizable
                                                    backing:NSBackingStoreBuffered defer:NO];
        w.title = @"Clockwise"; w.releasedWhenClosed = NO; w.delegate = g_studio; w.contentMinSize = NSMakeSize(420, 400);
        WKWebViewConfiguration *cfg = [WKWebViewConfiguration new];
        [cfg.userContentController addScriptMessageHandler:g_studio name:@"cw"];
        WKWebView *v = [[WKWebView alloc] initWithFrame:w.contentLayoutRect configuration:cfg];
        v.UIDelegate = g_studio; v.navigationDelegate = g_studio;
        v.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable;
        w.contentView = v;
        g_studio.window = w; g_studio.web = v;
        char *page = cw_ui_call("html");
        [v loadHTMLString:[NSString stringWithUTF8String:page] baseURL:nil];
        free(page);
        [w center];
        add_edit_menu();
    }
    [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
    [NSApp activateIgnoringOtherApps:YES];
    [g_studio.window makeKeyAndOrderFront:nil];
}

#include "ai_mac.h"

static void queue_menu(int who)
{
    if (who >= GHOST0) { int x, y; pointer_pos(&x, &y); thing_click(who, x, y, 2); return; }
    dispatch_async(dispatch_get_main_queue(), ^{ show_menu(who >= 0 ? &g_pets[who] : NULL); });
}

/* ------------------------------------------------------------------ input */
static void pet_mouse_down(int who, int clicks)
{
    if (who < 0) return;
    if (who >= GHOST0) { int x, y; pointer_pos(&x, &y); thing_click(who, x, y, 1); return; }
    Pet *p = &g_pets[who];
    if (!p->alive || p->st == ST_BYE) return;
    if (g_gun) { g_firing = 1; g_fire_t = 0; g_fire_who = who; fire(); return; }
    if (clicks == 2 && on_ground(p) && !p->rb_on) { pet_hop(p); return; }
    int x, y; pointer_pos(&x, &y);
    if (g_ai.pen) return;                             /* his own pen */
    p->pressed = 1; p->down_x = x; p->down_y = y;
    if (p->rb_on && (p->st == ST_FALL || p->st == ST_RAGDOLL || p->st == ST_WHANG || p->st == ST_EDGE)) begin_drag(p);   /* caught in mid-air */
}
static void pet_mouse_dragged(int who)
{
    if (who < 0 || who >= GHOST0) return;
    Pet *p = &g_pets[who];
    if (!p->alive || !p->pressed || p->dragging) return;
    int x, y; pointer_pos(&x, &y);
    if (abs(x - p->down_x) + abs(y - p->down_y) > 6) begin_drag(p);
}
static void pet_mouse_up(int who)
{
    if (g_firing) { stop_firing(); return; }
    if (who < 0 || who >= GHOST0) return;
    Pet *p = &g_pets[who];
    if (!p->alive) return;
    if (p->dragging) end_drag(p);
    else if (p->pressed) poke(p);
    p->pressed = 0;
}
/* every timer pass: catch lost button-ups, petting, and let clicks through everything but the pets themselves */
static void poll_pointer(void)
{
    static int lx = -100000, ly = -100000;
    int x, y; pointer_pos(&x, &y);
    int down = (NSEvent.pressedMouseButtons & 1) != 0;
    if (!down) {
        if (g_firing) stop_firing();
        for (int i = 0; i < WHO_COUNT; i++)
            if (g_pets[i].alive && (g_pets[i].pressed || (g_pets[i].dragging && g_pets[i].cg != 1))) pet_mouse_up(i);   /* (a pet hanging from the pointer on his own is not a drag) */
    }
    if (g_debug && getenv("CLOCKWISE_TEST_ROPE") && g_frame == 300) { rope_note_click(); rope_attach(&g_pets[0], 170 * g_pets[0].s); }
    {   static int r_was;                                                 /* R while holding a friend: tie him to a rope */
        int r = (CGEventSourceKeyState(kCGEventSourceStateCombinedSessionState, 15) || CGEventSourceKeyState(kCGEventSourceStateHIDSystemState, 15)) ? 1 : 0;
        if (r && !r_was) rope_key();
        r_was = r;
    }
    Pet *over = CACurrentMediaTime() < g_hands_off ? NULL : pet_at(x, y);
    for (int i = 0; i < WHO_COUNT; i++) {
        Pet *p = &g_pets[i];
        if (!p->alive || !p->pdat) continue;
        BOOL through = !(p == over || p->pressed || (p->dragging && !p->rope && p->cg != 1) || g_fire_who == i);   /* (a friend on a rope or hanging from the pointer only takes clicks on his own pixels) */
        if (PANEL(PW(p)->wnd).ignoresMouseEvents != through) PANEL(PW(p)->wnd).ignoresMouseEvents = through;
    }
    for (int k = 0; k < MOD_THINGS; k++) if (g_thing[k].m && g_thing[k].tap && g_thing[k].w.pdat) {      /* what a mod lets you click */
        BOOL through = over || !pet_opaque_at(&g_thing[k].w, x, y); if (PANEL(PW(&g_thing[k].w)->wnd).ignoresMouseEvents != through) PANEL(PW(&g_thing[k].w)->wnd).ignoresMouseEvents = through;
    }
    if (over && !down && (x != lx || y != ly)) rub(over, x, y);
    lx = x; ly = y;
}

/* ------------------------------------------------------------------ timing: physics at a fixed 60 Hz, behaviour every 30 ms */
static double g_next, g_acc_tick;
static void run_frames(void)
{
    static int busy;
    if (busy) return;
    busy = 1;
    @autoreleasepool {
        poll_pointer();
        [CATransaction begin];
        [CATransaction setDisableActions:YES];
        double now = CACurrentMediaTime();
        int guard = 0;
        while (now >= g_next && guard++ < catch_up() && !g_quit) {
            g_next += FRAME_REAL;
            g_acc_tick += FRAME_DT * 1000.0;
            int legacy = 0, refreshed = 0;
            if (g_acc_tick >= TICK_MS) { g_acc_tick -= TICK_MS; legacy = 1; }
            if (legacy) { refreshed = (++g_tick % 2) == 0; if (refreshed) refresh_plats(); }
            core_frame(legacy, refreshed);
            if (legacy) {
                gore_tick(refreshed);
                if (g_firing) {
                    if (!g_gun) stop_firing();
                    else if (WEAPONS[g_weapon].rate && ++g_fire_t % WEAPONS[g_weapon].rate == 0) fire();
                }
            }
        }
        if (now >= g_next) g_next = now + FRAME_REAL;     /* fell behind (sleep, heavy load): skip, don't spiral */
        [CATransaction commit];
    }
    busy = 0;
    if (g_quit) [NSApp terminate:nil];
}

/* ------------------------------------------------------------------ menu-bar icon */
static void wave_all(void)
{
    for (int i = 0; i < WHO_COUNT; i++)
        if (g_pets[i].alive && on_ground(&g_pets[i])) { end_inter(&g_pets[i]); set_state(&g_pets[i], ST_WAVE, 54); }
}
@interface CWApp : NSObject <NSApplicationDelegate>
@property (strong) NSStatusItem *status;
@end
@implementation CWApp
- (void)tick:(NSTimer *)t { (void)t; mac_beat(); run_frames(); cw_http_poll(); discord_tick(); ai_mac_tick(); }
- (void)statusClicked:(id)sender
{
    (void)sender;
    NSEvent *e = NSApp.currentEvent;
    if (e.type == NSEventTypeRightMouseUp || (e.modifierFlags & NSEventModifierFlagControl)) queue_menu(-1);
    else if (e.modifierFlags & NSEventModifierFlagOption) wave_all();
    else open_studio();
}
- (BOOL)applicationShouldHandleReopen:(NSApplication *)a hasVisibleWindows:(BOOL)v { (void)a; (void)v; open_studio(); return NO; }
- (void)applicationWillTerminate:(NSNotification *)n { (void)n; if (g_egui.running) [g_egui terminate]; [NSUserDefaults.standardUserDefaults synchronize]; }
@end

static void status_init(CWApp *app)
{
    /* on a full menu bar macOS hides the newest (leftmost) items: start near the right instead (Cmd-drag moves it) */
    NSString *pos = @"NSStatusItem Preferred Position clockwise";
    if (![NSUserDefaults.standardUserDefaults objectForKey:pos]) [NSUserDefaults.standardUserDefaults setDouble:250 forKey:pos];
    app.status = [NSStatusBar.systemStatusBar statusItemWithLength:NSSquareStatusItemLength];
    app.status.autosaveName = @"clockwise";
    NSImage *im = [[NSImage alloc] initWithData:[NSData dataWithBytes:clockwise_icon_png length:clockwise_icon_png_len]];
    if (im) { im.size = NSMakeSize(18, 18); app.status.button.image = im; }
    else app.status.button.title = @"C";
    app.status.button.target = app;
    app.status.button.action = @selector(statusClicked:);
    [app.status.button sendActionOn:NSEventMaskLeftMouseUp | NSEventMaskRightMouseUp];
    app.status.button.toolTip = @"Clockwise & family: click to open, right-click for friends or to say bye";
}

#ifdef CLOCKWISE_TESTHOOK
#include "../tests/mac_hook.h"
#endif

int main(int argc, char **argv)
{
    @autoreleasepool {
        if (argc > 1 && mac_helper(argv[1], argc > 2 ? argv[2] : NULL)) return 0;
        g_debug = getenv("CLOCKWISE_DEBUG") != NULL;
        double size_arg = 0;
        for (int i = 1; i < argc; i++) {
            if (!strcmp(argv[i], "tiny")) size_arg = SIZE_TINY;
            else if (!strcmp(argv[i], "medium")) size_arg = SIZE_MEDIUM;
            else if (!strcmp(argv[i], "big")) size_arg = SIZE_BIG;
            else if (!strncmp(argv[i], "--scale=", 8)) { double v = atof(argv[i] + 8); if (v > 0.2 && v < 4) size_arg = v; }
            else if (!strcmp(argv[i], "--help") || !strcmp(argv[i], "-h")) { printf("usage: %s [tiny|medium|big] [--scale=F]\n", argv[0]); return 0; }
        }
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];   /* menu-bar app: no Dock icon */
        if (!NSScreen.screens.count) { fprintf(stderr, "Clockwise: no screen\n"); return 1; }
        srand((unsigned)(time(NULL) ^ (getpid() << 8)));
        bl_seed_state ^= (uint32_t)time(NULL) * 2654435761u;
        for (int k = 0; k < GUN_COUNT; k++) g_snd[k] = [[NSSound alloc] initWithData:make_bang(k)];
        g_menu_target = [CWMenuTarget new];
        static CWApp *app;
        app = [CWApp new];
        NSApp.delegate = app;
        /* keep the 60 Hz timer honest: no App Nap */
        static id activity;
        activity = [NSProcessInfo.processInfo beginActivityWithOptions:NSActivityUserInitiatedAllowingIdleSystemSleep | NSActivityLatencyCritical
                                                                reason:@"desktop pets animation"];
#ifdef CW_MODS
        g_plat_keys = game_keys;
#endif
        core_init();
        {   void (^onkey)(NSEvent *) = ^(NSEvent *e) { if (e.keyCode == 15 && !e.isARepeat) dispatch_async(dispatch_get_main_queue(), ^{ rope_key(); }); };     /* R, whatever app has the keyboard */
            [NSEvent addGlobalMonitorForEventsMatchingMask:NSEventMaskKeyDown handler:onkey];
            [NSEvent addLocalMonitorForEventsMatchingMask:NSEventMaskKeyDown handler:^NSEvent *(NSEvent *e) { onkey(e); return e; }]; }
        if (ini_get(L"General", L"size", -1) < 0) g_size = SIZE_BIG;    /* Big until another size is picked */
        if (size_arg > 0) g_size = size_arg;
        refresh_plats();
        spawn_starters();
        status_init(app);
        g_next = CACurrentMediaTime();
        discord_init();
        if (ini_get(L"General", L"studio_open", 1) && !g_debug) dispatch_async(dispatch_get_main_queue(), ^{ open_studio(); });
        NSTimer *timer = [NSTimer timerWithTimeInterval:FRAME_REAL target:app selector:@selector(tick:) userInfo:nil repeats:YES];
        [NSRunLoop.mainRunLoop addTimer:timer forMode:NSRunLoopCommonModes];    /* keeps them moving while a menu or dialog is open */
#ifdef CLOCKWISE_TESTHOOK
        hook_start();
#endif
        mac_watch([NSHomeDirectory() stringByAppendingPathComponent:@"Library/Logs/Clockwise-freeze.txt"]);
        [NSApp run];
    }
    discord_shutdown();
    return 0;
}
