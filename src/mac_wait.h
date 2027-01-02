/* Nothing here may hold up the pets: what has to wait for another program does that on a queue of its own. Included by main_macos.m,
 * and by tests/mac_freeze.m. */
#pragma once
/* ------------------------------------------------------------------ moving another app's window (Accessibility) */
/* Every question is answered by the app the window belongs to, so one that hangs or is busy lets us wait. The limit counts for the one element
 * it is set on, not for the windows that come from it: those would wait six seconds, each time. */
extern AXError _AXUIElementGetWindow(AXUIElementRef el, CGWindowID *wid);
#define NUDGES 16
static struct { CGWindowID w; int dx, dy, dw, dh; } g_nudge[NUDGES];      /* what is still to be done, added up for each window */
static int g_nudge_on; static double g_nudge_k = 1;
static NSLock *g_nudge_lock;
static int nudge_do(CGWindowID w, int dx, int dy, int dw, int dh)         /* (on the queue) 0 = the app does not answer */
{
    static CGWindowID cached; static AXUIElementRef el; AXError e; double k = g_nudge_k;
    if (cached != w || !el) {
        if (el) { CFRelease(el); el = NULL; }
        NSArray *list = CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionIncludingWindow, w));
        pid_t pid = [[list.firstObject objectForKey:(id)kCGWindowOwnerPID] intValue];
        if (!pid) return 1;
        AXUIElementRef app = AXUIElementCreateApplication(pid); CFTypeRef wins = NULL;
        AXUIElementSetMessagingTimeout(app, 0.5f);
        e = AXUIElementCopyAttributeValue(app, kAXWindowsAttribute, &wins);
        if (e == kAXErrorSuccess && wins) {
            for (id o in (__bridge NSArray *)wins) {
                CGWindowID id_ = 0;
                if (_AXUIElementGetWindow((__bridge AXUIElementRef)o, &id_) == kAXErrorSuccess && id_ == w) { el = (AXUIElementRef)CFRetain((__bridge CFTypeRef)o); break; }
            }
        }
        if (wins) CFRelease(wins);
        CFRelease(app);
        if (!el) return e != kAXErrorCannotComplete;
        AXUIElementSetMessagingTimeout(el, 0.5f); cached = w;
    }
    CFTypeRef pv = NULL, sv = NULL; CGPoint pt; CGSize sz;
    if ((e = AXUIElementCopyAttributeValue(el, kAXPositionAttribute, &pv)) != kAXErrorSuccess || !pv) { CFRelease(el); el = NULL; return e != kAXErrorCannotComplete; }
    if ((e = AXUIElementCopyAttributeValue(el, kAXSizeAttribute, &sv)) != kAXErrorSuccess || !sv) { CFRelease(pv); return e != kAXErrorCannotComplete; }
    AXValueGetValue((AXValueRef)pv, kAXValueCGPointType, &pt); AXValueGetValue((AXValueRef)sv, kAXValueCGSizeType, &sz);
    CFRelease(pv); CFRelease(sv); e = kAXErrorSuccess;
    if (dx || dy) { pt.x += dx / k; pt.y += dy / k; AXValueRef v = AXValueCreate(kAXValueCGPointType, &pt); e = AXUIElementSetAttributeValue(el, kAXPositionAttribute, v); CFRelease(v); }
    if (e != kAXErrorCannotComplete && (dw || dh)) { sz.width += dw / k; sz.height += dh / k; AXValueRef v = AXValueCreate(kAXValueCGSizeType, &sz); e = AXUIElementSetAttributeValue(el, kAXSizeAttribute, v); CFRelease(v); }
    return e != kAXErrorCannotComplete;
}
static void nudge_drain(void)
{
    static CGWindowID stuck; static double until;            /* an app that does not answer is left alone for a while */
    for (;;) @autoreleasepool {
        [g_nudge_lock lock];
        int i = 0; while (i < NUDGES && !g_nudge[i].w) i++;
        if (i == NUDGES) { g_nudge_on = 0; [g_nudge_lock unlock]; return; }
        __typeof__(g_nudge[0]) n = g_nudge[i]; g_nudge[i].w = 0;
        [g_nudge_lock unlock];
        if (n.w == stuck && CACurrentMediaTime() < until) continue;
        if (!nudge_do(n.w, n.dx, n.dy, n.dw, n.dh)) { stuck = n.w; until = CACurrentMediaTime() + 5; }
    }
}
static void mac_nudge(CGWindowID w, int dx, int dy, int dw, int dh, double k)      /* returns at once */
{
    static dispatch_queue_t q; if (!q) { q = dispatch_queue_create("clockwise.nudge", DISPATCH_QUEUE_SERIAL); g_nudge_lock = [NSLock new]; }
    if (!w) return;
    [g_nudge_lock lock];
    int i = 0, start = 0; while (i < NUDGES && g_nudge[i].w != w) i++;
    if (i == NUDGES) { i = 0; while (i < NUDGES && g_nudge[i].w) i++; if (i < NUDGES) { memset(&g_nudge[i], 0, sizeof g_nudge[i]); g_nudge[i].w = w; } }
    if (i < NUDGES) { g_nudge[i].dx += dx; g_nudge[i].dy += dy; g_nudge[i].dw += dw; g_nudge[i].dh += dh; g_nudge_k = k; start = !g_nudge_on; g_nudge_on = 1; }
    [g_nudge_lock unlock];
    if (start) dispatch_async(q, ^{ nudge_drain(); });
}

/* ------------------------------------------------------------------ a picture of the screen */
/* macOS may take seconds over one. Runs work elsewhere and then done on the main thread; 0 = the one before is still at it, nothing was started */
static int mac_apart(void (^work)(void), void (^done)(void))
{
    static int busy; if (busy) return 0;                                  /* (main thread only) */
    busy = 1;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{ @autoreleasepool { work(); } dispatch_async(dispatch_get_main_queue(), ^{ busy = 0; done(); }); });
    return 1;
}

/* ------------------------------------------------------------------ when it freezes all the same */
/* If the pets have stood still for four seconds, macOS's own "sample" writes down what the program was doing, into
 * ~/Library/Logs/Clockwise-freeze.txt. It stays on this Mac. At most three times a run. */
static _Atomic double g_beat;
static void mac_beat(void) { g_beat = CACurrentMediaTime(); }            /* (this clock stands still while the Mac sleeps) */
static void mac_watch(NSString *file)
{
    mac_beat();
    dispatch_queue_t q = dispatch_queue_create("clockwise.watch", dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL, QOS_CLASS_UTILITY, 0));
    static dispatch_source_t t; static int n; static double told;
    t = dispatch_source_create(DISPATCH_SOURCE_TYPE_TIMER, 0, 0, q);
    dispatch_source_set_timer(t, dispatch_time(DISPATCH_TIME_NOW, NSEC_PER_SEC), NSEC_PER_SEC, NSEC_PER_SEC / 4);
    dispatch_source_set_event_handler(t, ^{
        double b = g_beat; if (CACurrentMediaTime() - b < 4 || b == told || n >= 3) return;
        told = b; n++;
        NSTask *s = [NSTask new]; s.executableURL = [NSURL fileURLWithPath:@"/usr/bin/sample"]; s.arguments = @[ [NSString stringWithFormat:@"%d", getpid()], @"1", @"-file", file ];
        s.standardOutput = NSFileHandle.fileHandleWithNullDevice; s.standardError = NSFileHandle.fileHandleWithNullDevice;
        [NSFileManager.defaultManager createDirectoryAtPath:file.stringByDeletingLastPathComponent withIntermediateDirectories:YES attributes:nil error:NULL];
        [s launchAndReturnError:NULL];
    });
    dispatch_resume(t);
}
