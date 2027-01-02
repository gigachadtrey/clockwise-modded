/* An app that hangs must not hang the pets. For CI: needs Accessibility. Runs itself as the other app. */
#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#include <signal.h>
#include "../src/mac_wait.h"
static int bad;
#define OK(x) do { int o_ = (x); printf("%s %s\n", o_ ? "ok  " : "FAIL", #x); bad += !o_; } while (0)
static CGWindowID wid(pid_t p, CGRect *r)
{
    NSArray *l = CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly, kCGNullWindowID));
    for (NSDictionary *d in l) if ([d[(id)kCGWindowOwnerPID] intValue] == p && ![d[(id)kCGWindowLayer] intValue]) { CGRectMakeWithDictionaryRepresentation((__bridge CFDictionaryRef)d[(id)kCGWindowBounds], r); return [d[(id)kCGWindowNumber] unsignedIntValue]; }
    return 0;
}
int main(int c, char **v)
{
    @autoreleasepool {
        setvbuf(stdout, NULL, _IONBF, 0);
        if (c > 1) {
            [NSApplication sharedApplication]; [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
            NSWindow *w = [[NSWindow alloc] initWithContentRect:NSMakeRect(200, 200, 300, 200) styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskResizable backing:NSBackingStoreBuffered defer:NO];
            [w orderFrontRegardless]; [NSApp run]; return 0;
        }
        printf("trusted %d\n", AXIsProcessTrusted()); if (!AXIsProcessTrusted()) return 2;
        NSTask *t = [NSTask new]; t.executableURL = [NSURL fileURLWithPath:@(v[0])]; t.arguments = @[ @"other" ]; [t launchAndReturnError:NULL]; sleep(4);
        pid_t p = t.processIdentifier; CGRect a, b; CGWindowID w = wid(p, &a); OK(w != 0);
        for (int i = 0; i < 10; i++) { mac_nudge(w, 4, 2, 0, 0, 1); usleep(20000); }
        mac_nudge(w, 0, 0, 30, 0, 1); sleep(2); wid(p, &b); printf("moved %.0f %.0f wider %.0f\n", b.origin.x - a.origin.x, b.origin.y - a.origin.y, b.size.width - a.size.width);
        OK(b.origin.x - a.origin.x == 40 && b.origin.y - a.origin.y == 20 && b.size.width - a.size.width == 30);
        /* how it was: the window asked directly, with the limit on the app only */
        AXUIElementRef app = AXUIElementCreateApplication(p), el = NULL; CFTypeRef l = NULL, x = NULL; AXUIElementSetMessagingTimeout(app, 0.05f);
        AXUIElementCopyAttributeValue(app, kAXWindowsAttribute, &l); if (l && CFArrayGetCount(l)) el = (AXUIElementRef)CFArrayGetValueAtIndex(l, 0); OK(el != NULL);
        kill(p, SIGSTOP); double t0 = CACurrentMediaTime(); if (el) AXUIElementCopyAttributeValue(el, kAXPositionAttribute, &x);
        printf("the old way waited %.2f s\n", CACurrentMediaTime() - t0);
        double most = 0; for (int i = 0; i < 300; i++) { t0 = CACurrentMediaTime(); mac_nudge(w, 1, 0, 0, 0, 1); double d = CACurrentMediaTime() - t0; if (d > most) most = d; usleep(10000); }
        printf("now at most %.4f s\n", most); OK(most < 0.02);
        kill(p, SIGCONT); sleep(6); wid(p, &a); mac_nudge(w, 5, 0, 0, 0, 1); sleep(2); wid(p, &b); OK(b.origin.x - a.origin.x == 5);      /* and it goes on */
        kill(p, SIGKILL);
        __block int done = 0, other = 0; t0 = CACurrentMediaTime(); OK(mac_apart(^{ sleep(3); }, ^{ done = 1; })); OK(!mac_apart(^{ other = 1; }, ^{ other = 1; }));      /* a picture that takes three seconds */
        printf("asking took %.4f s\n", CACurrentMediaTime() - t0); OK(CACurrentMediaTime() - t0 < 0.05);
        [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:4.5]]; OK(done && !other); OK(mac_apart(^{ other = 1; }, ^{ done = 2; })); [NSRunLoop.mainRunLoop runUntilDate:[NSDate dateWithTimeIntervalSinceNow:1]]; OK(done == 2 && other);
        NSString *f = @"/tmp/cwfreeze/log.txt"; mac_watch(f); for (int i = 0; i < 20; i++) { mac_beat(); usleep(100000); } OK(![NSFileManager.defaultManager fileExistsAtPath:f]);
        NSString *s = nil; int k = 0; for (; k < 90 && ![s containsString:@"main"]; k++) { sleep(1); s = [NSString stringWithContentsOfFile:f encoding:NSUTF8StringEncoding error:NULL]; } printf("after %d s\n", k); printf("log: %lu characters\n", (unsigned long)s.length); OK([s containsString:@"main"]);
        printf("%d bad\n", bad); return bad != 0;
    }
}
