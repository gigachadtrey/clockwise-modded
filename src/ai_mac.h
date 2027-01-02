/* Pet AI and updates on the Mac: NSURLSession for the web, the accessibility API to see what is on the screen (on a queue of its own: a slow
 * program must not hold up the pets), CGEvent to press and type, and the panels that ask. Included by main_macos.m. */
#pragma once
#import <ApplicationServices/ApplicationServices.h>
#import <UserNotifications/UserNotifications.h>
#import <Carbon/Carbon.h>          /* IsSecureEventInputEnabled */
#include <dlfcn.h>

/* ------------------------------------------------------------------ the web, notifications */
static NSURLSession *mac_web(void)
{
    static NSURLSession *s;
    if (!s) { NSURLSessionConfiguration *c = NSURLSessionConfiguration.ephemeralSessionConfiguration; c.timeoutIntervalForRequest = 75; s = [NSURLSession sessionWithConfiguration:c]; }
    return s;
}
static void plat_http(int tag, const char *url, const char *key, const char *body)
{
    NSURL *u = [NSURL URLWithString:@(url)];
    if (!u.host) { dispatch_async(dispatch_get_main_queue(), ^{ cw_http_done(tag, 0, ""); }); return; }
    NSMutableURLRequest *r = [NSMutableURLRequest requestWithURL:u];
    [r setValue:@"Clockwise" forHTTPHeaderField:@"User-Agent"];
    if ((tag & 15) == HT_WEB) [r setValue:@WEB_ACCEPT forHTTPHeaderField:@"Accept"];
    if (body) { r.HTTPMethod = @"POST"; r.HTTPBody = [NSData dataWithBytes:body length:strlen(body)]; [r setValue:@"application/json" forHTTPHeaderField:@"Content-Type"]; }
    if (key && key[0]) [r setValue:[NSString stringWithFormat:@"Bearer %s", key] forHTTPHeaderField:@"Authorization"];
    [[mac_web() dataTaskWithRequest:r completionHandler:^(NSData *d, NSURLResponse *resp, NSError *e) {
        int st = e || ![resp isKindOfClass:NSHTTPURLResponse.class] ? 0 : (int)((NSHTTPURLResponse *)resp).statusCode;
        NSMutableData *z = [NSMutableData dataWithData:d ? d : NSData.data]; [z appendBytes:"" length:1];
        dispatch_async(dispatch_get_main_queue(), ^{ cw_http_done(tag, st, (const char *)z.bytes); });
    }] resume];
}
static void plat_open_url(const char *url) { NSURL *u = [NSURL URLWithString:@(url)]; if (u) [NSWorkspace.sharedWorkspace openURL:u]; }
@interface CWNote : NSObject <UNUserNotificationCenterDelegate>
@end
@implementation CWNote
- (void)userNotificationCenter:(UNUserNotificationCenter *)c didReceiveNotificationResponse:(UNNotificationResponse *)r withCompletionHandler:(void (^)(void))done
{
    (void)c; NSString *mod = r.notification.request.content.userInfo[@"mod"]; BOOL gone = [r.actionIdentifier isEqualToString:UNNotificationDismissActionIdentifier];
    if (!gone) dispatch_async(dispatch_get_main_queue(), ^{ if (mod) mods_see(mod.UTF8String); else { g_ui_goto = "updates"; open_studio(); } });
    done();
}
@end
/* the Permissions page: everything macOS wants to be asked for */
static int g_mac_note;                    /* 0 not known yet, 1 allowed, 2 refused, 3 never asked */
static void mac_note_look(void)
{
    if (!NSBundle.mainBundle.bundleIdentifier) return;
    [UNUserNotificationCenter.currentNotificationCenter getNotificationSettingsWithCompletionHandler:^(UNNotificationSettings *s) {
        int v = s.authorizationStatus == UNAuthorizationStatusNotDetermined ? 3 : s.authorizationStatus == UNAuthorizationStatusDenied ? 2 : 1;
        dispatch_async(dispatch_get_main_queue(), ^{ g_mac_note = v; });
    }];
}
/* Accessibility counts at once. Screen recording a program is only told about when it starts, so a second copy of us that runs for a moment
 * (mac_helper, before anything else in main) asks again, and also reads the window names and takes the pictures until the next real start. */
static int g_rec_late;                    /* allowed since we started: only a helper may do it */
static CFTimeInterval g_rec_asked = -1e9;
static int mac_records_self(void) { if (@available(macOS 11.0, *)) return CGPreflightScreenCaptureAccess(); return 1; }
static uint32_t *mac_grab(CGDirectDisplayID d, int *W, int *H)
{
    CGImageRef (*shoot)(CGDirectDisplayID) = (CGImageRef (*)(CGDirectDisplayID))dlsym(RTLD_DEFAULT, "CGDisplayCreateImage"), im = NULL;
    if (shoot) im = shoot(d);
    CGRect r = CGDisplayBounds(d); int w = *W = (int)r.size.width, h = *H = (int)r.size.height;
    uint32_t *px = im && w > 0 && h > 0 ? calloc((size_t)w * h, 4) : NULL;
    if (px) {
        CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
        CGContextRef c = CGBitmapContextCreate(px, (size_t)w, (size_t)h, 8, (size_t)w * 4, cs, (CGBitmapInfo)kCGImageAlphaNoneSkipFirst | kCGBitmapByteOrder32Little);
        if (c) { CGContextSetInterpolationQuality(c, kCGInterpolationHigh); CGContextDrawImage(c, CGRectMake(0, 0, w, h), im); CGContextRelease(c); }
        else { free(px); px = NULL; }
        CGColorSpaceRelease(cs);
    }
    if (im) CGImageRelease(im);
    return px;
}
/* in the helper: writes the answer to its output and is done */
static int mac_helper(const char *what, const char *arg)
{
    if (!strcmp(what, "--mac-ax")) printf("%d\n", AXIsProcessTrusted() ? 1 : 0);
    else if (!strcmp(what, "--mac-records")) printf("%d\n", mac_records_self());
    else if (!strcmp(what, "--mac-names")) {
        NSArray *list = CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly | kCGWindowListExcludeDesktopElements, kCGNullWindowID));
        NSMutableDictionary *o = [NSMutableDictionary new];
        for (NSDictionary *w in list) if ([w[(id)kCGWindowName] length]) o[[w[(id)kCGWindowNumber] stringValue]] = w[(id)kCGWindowName];
        NSData *d = [NSJSONSerialization dataWithJSONObject:o options:0 error:NULL]; fwrite(d.bytes, 1, d.length, stdout);
    } else if (!strcmp(what, "--mac-shot")) {
        int s[2]; uint32_t *px = mac_records_self() ? mac_grab((CGDirectDisplayID)strtoul(arg ? arg : "0", NULL, 10), &s[0], &s[1]) : NULL;
        if (px) { fwrite(s, sizeof s, 1, stdout); fwrite(px, 4, (size_t)s[0] * s[1], stdout); }
    } else return 0;
    fflush(stdout); return 1;
}
static void mac_ask_helper(NSArray *args, void (^done)(NSData *))      /* done: on the main thread, nil if it did not work */
{
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        NSTask *t = [NSTask new]; NSPipe *p = [NSPipe new]; NSData *d = nil;
        t.executableURL = NSBundle.mainBundle.executableURL; t.arguments = args; t.standardOutput = p; t.standardError = NSFileHandle.fileHandleWithNullDevice; t.standardInput = NSFileHandle.fileHandleWithNullDevice;
        if ([t launchAndReturnError:NULL]) {
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 8 * NSEC_PER_SEC), dispatch_get_global_queue(QOS_CLASS_UTILITY, 0), ^{ if (t.running) [t terminate]; });
            d = [p.fileHandleForReading readDataToEndOfFile]; [t waitUntilExit]; if (t.terminationStatus) d = nil;
        }
        dispatch_async(dispatch_get_main_queue(), ^{ done(d); });
    });
}
static void mac_rec_look(void (^then)(void))
{
    static int busy;
    if (mac_records_self()) { g_rec_late = 0; if (then) then(); return; }
    if (busy && !then) return;
    busy++;
    mac_ask_helper(@[ @"--mac-records" ], ^(NSData *d) { busy--; if (d.length) g_rec_late = *(const char *)d.bytes == '1'; if (then) then(); });
}
static int mac_records(void)               /* for the pages, which ask all the time: often right after the user was sent to the switch, now and then otherwise */
{
    static CFTimeInterval last = -1e9; CFTimeInterval now = CACurrentMediaTime();
    if (mac_records_self()) return 1;
    if (now - last > (g_rec_late ? 30 : now - g_rec_asked < 600 ? 2 : 10)) { last = now; mac_rec_look(nil); }
    return g_rec_late;
}
static void mac_perms(UiStr *u) { mac_note_look(); ui_add(u, "\"mac\":{\"ax\":%d,\"rec\":%d,\"note\":%d},", AXIsProcessTrusted() ? 1 : 0, mac_records(), g_mac_note); }
static void mac_perm(const char *what)     /* macOS puts us in its list when we ask; then its page is opened, the switch is the user's */
{
    if (!strncmp(what, "ax", 2)) {
        AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)@{ (__bridge id)kAXTrustedCheckOptionPrompt : @NO });
        plat_open_url("x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility");
    } else if (!strncmp(what, "rec", 3)) {
        g_rec_asked = CACurrentMediaTime();
        if (@available(macOS 11.0, *)) CGRequestScreenCaptureAccess();
        plat_open_url("x-apple.systempreferences:com.apple.preference.security?Privacy_ScreenCapture");
    } else if (!strncmp(what, "note", 4) && NSBundle.mainBundle.bundleIdentifier) {
        if (g_mac_note == 2) plat_open_url("x-apple.systempreferences:com.apple.preference.notifications");
        else [UNUserNotificationCenter.currentNotificationCenter requestAuthorizationWithOptions:UNAuthorizationOptionAlert completionHandler:^(BOOL ok, NSError *e) { (void)ok; (void)e; mac_note_look(); }];
    }
}
static void mac_notify(const char *title, const char *text, const char *mod)
{
    if (!NSBundle.mainBundle.bundleIdentifier) return;                 /* the bare program: there is nobody to notify as */
    static CWNote *del; if (!del) del = [CWNote new];
    NSString *t = @(title), *b = @(text), *mid = mod ? @(mod) : nil; UNUserNotificationCenter *c = UNUserNotificationCenter.currentNotificationCenter;
    c.delegate = del;
    [c setNotificationCategories:[NSSet setWithObject:[UNNotificationCategory categoryWithIdentifier:@"mod" actions:@[ [UNNotificationAction actionWithIdentifier:@"more" title:@"See more" options:UNNotificationActionOptionForeground] ] intentIdentifiers:@[] options:0]]];
    [c requestAuthorizationWithOptions:UNAuthorizationOptionAlert completionHandler:^(BOOL ok, NSError *e) {
        (void)e; if (!ok) return;
        UNMutableNotificationContent *n = [UNMutableNotificationContent new]; n.title = t; n.body = b;
        if (mid) { n.userInfo = @{ @"mod": mid }; n.categoryIdentifier = @"mod"; }
        [c addNotificationRequest:[UNNotificationRequest requestWithIdentifier:mid ? [@"mod-" stringByAppendingString:mid] : @"update" content:n trigger:nil] withCompletionHandler:nil];
    }];
}
static void plat_notify(const char *title, const char *text) { mac_notify(title, text, NULL); }
static void plat_mod_notice(const char *title, const char *text, const char *id) { mac_notify(title, text, id); }
static void plat_mod_page(void) { g_ui_front++; open_studio(); }

#include <spawn.h>
/* ------------------------------------------------------------------ updates: the new app takes the place of this one */
static int mac_unpack(NSURL *zip)
{
    NSFileManager *fm = NSFileManager.defaultManager; NSString *me = NSBundle.mainBundle.bundlePath;
    if (![me hasSuffix:@".app"] || [me containsString:@"/AppTranslocation/"]) return 0;       /* macOS runs it from a read-only copy until it has been moved */
    NSURL *tmp = [fm URLForDirectory:NSItemReplacementDirectory inDomain:NSUserDomainMask appropriateForURL:NSBundle.mainBundle.bundleURL create:YES error:NULL];
    if (!tmp) return 0;
    NSTask *t = [NSTask new]; t.executableURL = [NSURL fileURLWithPath:@"/usr/bin/ditto"]; t.arguments = @[ @"-x", @"-k", zip.path, tmp.path ];
    if (![t launchAndReturnError:NULL]) return 0;
    [t waitUntilExit];
    NSURL *app = nil;
    for (NSURL *u in [fm enumeratorAtURL:tmp includingPropertiesForKeys:nil options:NSDirectoryEnumerationSkipsPackageDescendants errorHandler:nil]) if ([u.lastPathComponent isEqualToString:@"Clockwise.app"]) { app = u; break; }
    int ok = !t.terminationStatus && app && [[NSBundle bundleWithURL:app].bundleIdentifier isEqualToString:NSBundle.mainBundle.bundleIdentifier] &&
             [fm isExecutableFileAtPath:[app.path stringByAppendingPathComponent:@"Contents/MacOS/Clockwise"]] &&
             [fm replaceItemAtURL:NSBundle.mainBundle.bundleURL withItemAtURL:app backupItemName:nil options:NSFileManagerItemReplacementUsingNewMetadataOnly resultingItemURL:NULL error:NULL];
    [fm removeItemAtURL:tmp error:NULL];
    return ok;
}
static void mac_fetch(NSURL *url, int n)       /* n: how often it has failed. A connection that drops is no reason to give up */
{
    __block NSTimer *look; NSURLSessionDownloadTask *dl = [mac_web() downloadTaskWithURL:url completionHandler:^(NSURL *file, NSURLResponse *r, NSError *e) {
        int got = !e && file && [r isKindOfClass:NSHTTPURLResponse.class] && ((NSHTTPURLResponse *)r).statusCode == 200, ok = got && mac_unpack(file);
        if (!ok) NSLog(@"update: %@ (HTTP %ld), %s", e.localizedDescription ?: @"no error", [r isKindOfClass:NSHTTPURLResponse.class] ? (long)((NSHTTPURLResponse *)r).statusCode : 0L, got ? "could not put it in place" : "not downloaded");
        dispatch_async(dispatch_get_main_queue(), ^{
            [look invalidate];
            if (!got && n < 3) dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (n + 1) * 2 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ g_up.got = 0; mac_fetch(url, n + 1); });
            else g_up.st = ok ? UP_READY : UP_FAILED;
        });
    }];
    [dl resume];
    look = [NSTimer scheduledTimerWithTimeInterval:0.25 repeats:YES block:^(NSTimer *t) { g_up.got = dl.countOfBytesReceived; if (dl.state != NSURLSessionTaskStateRunning) [t invalidate]; }];
}
static int plat_update(const char *url)
{
    if (!url) {
        /* In a session of its own: what belongs to an app can go down together with it. macOS may still count the old one as
         * running for a moment and then "open" only wakes that, so ask for a new one (-n) and look whether it is there. */
        static const char *const SH = "i=0; while kill -0 \"$1\" 2>/dev/null && [ $i -lt 50 ]; do sleep 0.2; i=$((i+1)); done; kill -9 \"$1\" 2>/dev/null; sleep 0.5; "
            "for n in 1 2 3 4 5; do /usr/bin/open -n \"$0\"; sleep 2; /usr/bin/pgrep -f \"$0/Contents/MacOS/Clockwise\\$\" >/dev/null && exit; done";
        char pid[16]; snprintf(pid, sizeof pid, "%d", getpid());
        char *av[] = { (char *)"/bin/sh", (char *)"-c", (char *)SH, (char *)NSBundle.mainBundle.bundlePath.fileSystemRepresentation, pid, NULL };
        extern char **environ; posix_spawnattr_t a; pid_t child; posix_spawnattr_init(&a); posix_spawnattr_setflags(&a, POSIX_SPAWN_SETSID | POSIX_SPAWN_CLOEXEC_DEFAULT);
        int bad = posix_spawn(&child, av[0], NULL, &a, av, environ); posix_spawnattr_destroy(&a);
        if (bad) g_up.st = UP_READY; else [NSApp terminate:nil];
        return 1;
    }
    NSURL *u = [NSURL URLWithString:@(url)]; dispatch_async(dispatch_get_main_queue(), ^{ mac_fetch(u, 0); });
    return 1;
}

/* ------------------------------------------------------------------ seeing */
#include <dlfcn.h>
static pid_t g_target; static unsigned g_look_n;
static int plat_ai_caps(void) { return AIC_NAMES | (AXIsProcessTrusted() ? AIC_CONTENT | AIC_ACT | AIC_HOLD : 0) | AIC_SEE; }
static void mac_clean(NSMutableString *o, NSString *s, NSUInteger cap)
{
    if (s.length > cap) s = [s substringWithRange:[s rangeOfComposedCharacterSequencesForRange:NSMakeRange(0, cap)]];
    [o appendString:[[s componentsSeparatedByCharactersInSet:NSCharacterSet.controlCharacterSet] componentsJoinedByString:@" "]];
}
static const char *mac_role(NSString *r)
{
    static NSDictionary *d; static dispatch_once_t once;
    dispatch_once(&once, ^{ d = @{ @"AXButton" : @"button", @"AXCheckBox" : @"check box", @"AXRadioButton" : @"radio button", @"AXTextField" : @"text box", @"AXTextArea" : @"text box", @"AXComboBox" : @"text box",
        @"AXPopUpButton" : @"combo box", @"AXMenuButton" : @"button", @"AXLink" : @"link", @"AXMenuItem" : @"menu item", @"AXStaticText" : @"text", @"AXHeading" : @"text", @"AXSlider" : @"slider", @"AXDisclosureTriangle" : @"button" }; });
    return [d[r] UTF8String];
}
typedef struct { int nodes, out; CFAbsoluteTime until; CGRect win; int typed, bare, paged; } MacLook;
static void mac_walk(AXUIElementRef e, NSMutableString *o, MacLook *l, int depth)
{
    if (depth > 45 || l->nodes++ > 5000 || l->out >= AI_ELS || CFAbsoluteTimeGetCurrent() > l->until) return;
    static NSArray *want; static dispatch_once_t once;
    dispatch_once(&once, ^{ want = @[ @"AXRole", @"AXSubrole", @"AXTitle", @"AXDescription", @"AXValue", @"AXPosition", @"AXSize", @"AXEnabled", @"AXChildren", @"AXPlaceholderValue", @"AXHelp", @"AXURL", @"AXDOMIdentifier", @"AXDOMClassList", @"AXSelected" ]; });
    CFArrayRef got = NULL;
    if (AXUIElementCopyMultipleAttributeValues(e, (__bridge CFArrayRef)want, 0, &got) != kAXErrorSuccess || !got) return;
    NSArray *v = CFBridgingRelease(got);
    if (v.count < want.count) return;
    NSString *(^str)(int) = ^NSString *(int i) { return [v[(NSUInteger)i] isKindOfClass:NSString.class] ? v[(NSUInteger)i] : @""; };
    CGPoint at = CGPointZero; CGSize size = CGSizeZero; id pv = v[5], sv = v[6];
    if (CFGetTypeID((__bridge CFTypeRef)pv) == AXValueGetTypeID()) AXValueGetValue((__bridge AXValueRef)pv, kAXValueTypeCGPoint, &at);
    if (CFGetTypeID((__bridge CFTypeRef)sv) == AXValueGetTypeID()) AXValueGetValue((__bridge AXValueRef)sv, kAXValueTypeCGSize, &size);
    CGRect r = CGRectIntersection(CGRectMake(at.x, at.y, size.width, size.height), l->win);
    const char *role = mac_role(str(0)); int text = role && !strcmp(role, "text"), box = role && !strcmp(role, "text box");
    BOOL secret = [str(1) isEqualToString:@"AXSecureTextField"], on = ![v[7] isKindOfClass:NSNumber.class] || [v[7] boolValue];
    char more[130] = ""; NSArray *kids = [v[8] isKindOfClass:NSArray.class] ? v[8] : @[];
    NSString *to = [v[11] isKindOfClass:NSURL.class] ? [v[11] absoluteString] : str(11);
    if ([str(0) isEqualToString:@"AXWebArea"] && to.length && !l->paged) { char t[200]; ai_url(t, sizeof t, to.UTF8String); if (t[0]) { [o appendFormat:@"U\t%s\n", t]; l->paged = 1; } }
    if (!text && !secret) {                              /* what the HTML of the page says about it */
        BOOL sel = [v[14] isKindOfClass:NSNumber.class] && [v[14] boolValue], tick = ([str(0) isEqualToString:@"AXCheckBox"] || [str(0) isEqualToString:@"AXRadioButton"]) && [v[4] isKindOfClass:NSNumber.class] && [v[4] intValue] == 1;
        NSArray *cls = [v[13] isKindOfClass:NSArray.class] ? v[13] : nil; NSMutableString *cs = [NSMutableString new]; for (id c in cls) if ([c isKindOfClass:NSString.class]) [cs appendFormat:@"%@ ", c];
        if (role || cs.length || str(12).length) ai_more(more, sizeof more, str(12).UTF8String, cs.UTF8String, role && !strcmp(role, "link") ? to.UTF8String : NULL, !on ? "disabled" : tick ? "on" : sel ? "selected" : "");
        /* icons that are only a picture or a box with a class: a drawing page's tools are often like that */
        if (!role && more[0] && !kids.count && size.width < 200 && size.height < 200 && l->bare < 60 && ([str(0) isEqualToString:@"AXImage"] || [str(0) isEqualToString:@"AXGroup"])) role = "icon";
    }
    if (role && !secret && (on || text || more[0]) && !CGRectIsNull(r) && r.size.width > 3 && r.size.height > 3) {
        NSString *n = str(2).length ? str(2) : str(3).length ? str(3) : text ? str(4) : box ? str(9) : str(10);
        if (box && !n.length) n = @"text box";
        if (!n.length && more[0] && l->bare < 60) { l->bare++; n = [NSString stringWithFormat:@"(no name) %.70s", more]; }
        if (n.length) {
            [o appendFormat:@"E\t%s\t", role]; mac_clean(o, n, 90);
            if (box) { if (str(4).length) { [o appendString:@" (contains: "]; mac_clean(o, str(4), 80); [o appendString:@")"]; } else [o appendString:@" (empty)"]; }
            [o appendFormat:@"\t%d\t%d\t%d\t%d\t%s\n", (int)(r.origin.x * mac_k()), (int)(r.origin.y * mac_k()), (int)(r.size.width * mac_k()), (int)(r.size.height * mac_k()), more]; l->out++;
            if (box && str(4).length && l->typed++ < 5) {        /* the end of it: what was typed last */
                NSString *t = str(4); if (t.length > 600) t = [t substringFromIndex:[t rangeOfComposedCharacterSequenceAtIndex:t.length - 600].location];
                [o appendString:@"T\t"]; mac_clean(o, t, 700); [o appendString:@"\n"];
            }
        }
    }
    if (secret || ![v[8] isKindOfClass:NSArray.class]) return;
    for (id k in v[8]) if (CFGetTypeID((__bridge CFTypeRef)k) == AXUIElementGetTypeID()) mac_walk((__bridge AXUIElementRef)k, o, l, depth + 1);
}
static pid_t g_wins[AI_WINS]; static NSString *g_wint[AI_WINS]; static int g_nwins;       /* the W and M lines: the program, and the title if it is known */
static void mac_look(int content, NSDictionary *names)
{
    NSMutableString *o = [NSMutableString new]; pid_t egui = g_egui.running ? g_egui.processIdentifier : -1; g_target = 0; g_nwins = 0;
    NSArray *list = CFBridgingRelease(CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly | kCGWindowListExcludeDesktopElements, kCGNullWindowID));
    NSMutableSet *seen = [NSMutableSet new], *apps = [NSMutableSet new];
    for (NSDictionary *w in list) {                                    /* front to back */
        pid_t pid = [w[(id)kCGWindowOwnerPID] intValue];
        if ([w[(id)kCGWindowLayer] intValue] || pid == getpid() || pid == egui) continue;
        NSString *own = w[(id)kCGWindowOwnerName], *t = [w[(id)kCGWindowName] length] ? w[(id)kCGWindowName] : names[[w[(id)kCGWindowNumber] stringValue]];          /* (the title is only there with the screen recording permission) */
        if (!g_target) g_target = pid;
        NSString *line = t.length ? [NSString stringWithFormat:@"%@ - %@", t, own] : own;
        if (!line.length || [seen containsObject:line] || g_nwins >= AI_WINS) continue;
        [apps addObject:@(pid)]; g_wins[g_nwins] = pid; g_wint[g_nwins++] = t.length ? t : nil;
        [seen addObject:line]; [o appendString:@"W\t"]; mac_clean(o, line, 150); [o appendString:@"\n"];
    }
    for (NSRunningApplication *a in NSWorkspace.sharedWorkspace.runningApplications) {       /* open, but nothing of it on the screen: minimized or hidden */
        pid_t pid = a.processIdentifier;
        if (a.activationPolicy != NSApplicationActivationPolicyRegular || pid == getpid() || pid == egui || !a.localizedName.length || [apps containsObject:@(pid)] || g_nwins >= AI_WINS) continue;
        g_wins[g_nwins] = pid; g_wint[g_nwins++] = nil; [o appendString:@"M\t"]; mac_clean(o, a.localizedName, 150); [o appendString:@"\n"];
    }
    g_ai_app = g_target;
    if (!content || !g_target || !AXIsProcessTrusted()) { ai_seen(o.UTF8String); return; }
    pid_t pid = g_target; unsigned n = ++g_look_n;
    if ((g_ai.sw & AI_ACT) && !ai_quiet()) [[NSRunningApplication runningApplicationWithProcessIdentifier:pid] activateWithOptions:0];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        AXUIElementRef app = AXUIElementCreateApplication(pid); CFTypeRef win = NULL;
        AXUIElementSetMessagingTimeout(app, 1.0f);
        if (AXUIElementCopyAttributeValue(app, kAXFocusedWindowAttribute, &win) != kAXErrorSuccess || !win) { win = NULL; AXUIElementCopyAttributeValue(app, kAXMainWindowAttribute, &win); }
        if (win) {
            CGPoint at = CGPointZero; CGSize size = CGSizeZero; CFTypeRef v = NULL;
            if (AXUIElementCopyAttributeValue(win, kAXPositionAttribute, &v) == kAXErrorSuccess && v) { AXValueGetValue(v, kAXValueTypeCGPoint, &at); CFRelease(v); v = NULL; }
            if (AXUIElementCopyAttributeValue(win, kAXSizeAttribute, &v) == kAXErrorSuccess && v) { AXValueGetValue(v, kAXValueTypeCGSize, &size); CFRelease(v); }
            MacLook l = { 0, 0, CFAbsoluteTimeGetCurrent() + 3, CGRectMake(at.x, at.y, size.width, size.height) };
            [o appendFormat:@"R\t%d\t%d\t%d\t%d\n", (int)(at.x * mac_k()), (int)(at.y * mac_k()), (int)(size.width * mac_k()), (int)(size.height * mac_k())];
            mac_walk(win, o, &l, 0); CFRelease(win);
        }
        CFRelease(app);
        dispatch_async(dispatch_get_main_queue(), ^{ if (n == g_look_n) ai_seen(o.UTF8String); });
    });
}

static void plat_ai_look(int content)
{
    if (!g_rec_late || mac_records_self()) { mac_look(content, nil); return; }
    mac_ask_helper(@[ @"--mac-names" ], ^(NSData *d) {
        id names = d.length ? [NSJSONSerialization JSONObjectWithData:d options:0 error:NULL] : nil;
        if (g_ai.phase == AP_LOOK) mac_look(content, [names isKindOfClass:NSDictionary.class] ? names : nil);
    });
}

/* the system asks the user once whether we may; without that a picture would only show the wallpaper */
static int plat_ai_save(const unsigned char *png, size_t n, const char *name, char *where, size_t cap)
{
    NSString *d = [NSSearchPathForDirectoriesInDomains(NSPicturesDirectory, NSUserDomainMask, YES).firstObject stringByAppendingPathComponent:@"Clockwise"];
    if (!d) return 0;
    [NSFileManager.defaultManager createDirectoryAtPath:d withIntermediateDirectories:YES attributes:nil error:nil];
    snprintf(where, cap, "%s", d.stringByAbbreviatingWithTildeInPath.UTF8String);
    return png_put([d stringByAppendingPathComponent:@(name)].fileSystemRepresentation, png, n);
}
static void mac_shot_helper(CGDirectDisplayID d, CGRect r);
static void plat_ai_shot(void)
{
    Pet *p = ai_pet(); CGDirectDisplayID d = CGMainDisplayID(); uint32_t n = 0;
    if (p) CGGetDisplaysWithPoint(cg_point((p->mon_l + p->mon_r) / 2.0, (p->mon_t + p->mon_b) / 2.0), 1, &d, &n);
    CGRect r = CGDisplayBounds(d);
    static unsigned asked; unsigned me = ++asked;                         /* (an answer nobody waits for any more must not pass for the next one) */
    __block int may = 0, w = 0, h = 0; __block uint32_t *px = NULL;
    if (!mac_apart(^{ may = mac_records_self(); if (may) px = mac_grab(d, &w, &h); }, ^{
        if (me == asked) { if (may) ai_shot(px, w, h, (int)(r.origin.x * mac_k()), (int)(r.origin.y * mac_k()), (int)(w * mac_k()), (int)(h * mac_k())); else mac_shot_helper(d, r); }
        free(px);
    })) ai_shot(NULL, 0, 0, 0, 0, 0, 0);                                  /* the last picture still hangs: go on without */
}
static void mac_shot_helper(CGDirectDisplayID d, CGRect r)
{
    mac_ask_helper(@[ @"--mac-shot", [NSString stringWithFormat:@"%u", d] ], ^(NSData *got) {
        int s[2] = { 0, 0 }; if (got.length > sizeof s) memcpy(s, got.bytes, sizeof s);
        if (s[0] > 0 && s[1] > 0 && got.length == sizeof s + (size_t)s[0] * s[1] * 4) {
            g_rec_late = 1;
            uint32_t *px = malloc(got.length - sizeof s); memcpy(px, (const char *)got.bytes + sizeof s, got.length - sizeof s);
            ai_shot(px, s[0], s[1], (int)(r.origin.x * mac_k()), (int)(r.origin.y * mac_k()), (int)(s[0] * mac_k()), (int)(s[1] * mac_k())); free(px);
            return;
        }
        g_rec_late = 0; g_rec_asked = CACurrentMediaTime();
        if (@available(macOS 11.0, *)) CGRequestScreenCaptureAccess();
        ai_shot(NULL, 0, 0, 0, 0, 0, 0);
        snprintf(g_ai.note, sizeof g_ai.note, "To look at the screen: System Settings, Privacy and Security, Screen Recording, switch Clockwise on.");
    });
}

/* ------------------------------------------------------------------ doing */
static void mac_after(double s, dispatch_block_t b) { dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(s * NSEC_PER_SEC)), dispatch_get_main_queue(), b); }
static void mac_mouse(CGEventType t, CGPoint at) { CGEventRef e = CGEventCreateMouseEvent(NULL, t, at, kCGMouseButtonLeft); if (e) { if (t != kCGEventMouseMoved) CGEventSetIntegerValueField(e, kCGMouseEventClickState, 1); CGEventPost(kCGHIDEventTap, e); CFRelease(e); } }
static void plat_ai_click(int i, int x, int y)
{
    (void)i;
    if (mouse_buttons()) return;                                       /* never while the user is holding a button */
    CGPoint at = cg_point(x, y); int wx, wy; pointer_pos(&wx, &wy);
    g_hands_off = CACurrentMediaTime() + 0.25;                           /* the pet is right on it: let the click through */
    for (int k = 0; k < WHO_COUNT; k++) if (g_pets[k].alive && g_pets[k].pdat) PANEL(PW(&g_pets[k])->wnd).ignoresMouseEvents = YES;
    int right = g_ai_right;                                              /* (the blocks run later) */
    mac_after(0.04, ^{ mac_mouse(kCGEventMouseMoved, at); mac_mouse(right ? kCGEventRightMouseDown : kCGEventLeftMouseDown, at); });
    mac_after(0.09, ^{ mac_mouse(right ? kCGEventRightMouseUp : kCGEventLeftMouseUp, at); });
    mac_after(0.14, ^{ cursor_warp(wx, wy); });
}
static int plat_ai_pen(int how, int x, int y)
{
    CGPoint at = cg_point(x, y);
    if (how == PEN_DOWN && (mouse_buttons() || NSWorkspace.sharedWorkspace.frontmostApplication.processIdentifier != g_target)) return 0;
    if (how != PEN_UP) {                                 /* he stands on the line: let the pen through, for as long as the line is */
        g_hands_off = CACurrentMediaTime() + 0.25;
        for (int k = 0; k < WHO_COUNT; k++) if (g_pets[k].alive && g_pets[k].pdat) PANEL(PW(&g_pets[k])->wnd).ignoresMouseEvents = YES;
    }
    mac_mouse(how == PEN_DOWN ? kCGEventLeftMouseDown : how == PEN_UP ? kCGEventLeftMouseUp : how == PEN_MOVE ? kCGEventLeftMouseDragged : kCGEventMouseMoved, at);
    return 1;
}
static void plat_ai_front(int i, const char *name)
{
    (void)name; if (i < 0 || i >= g_nwins) return;
    pid_t pid = g_target = g_wins[i]; NSString *want = g_wint[i];
    NSRunningApplication *app = [NSRunningApplication runningApplicationWithProcessIdentifier:pid];
    [app unhide]; [app activateWithOptions:NSApplicationActivateIgnoringOtherApps];
    if (!AXIsProcessTrusted()) return;
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{       /* the right window of that program; without a title the first one */
        AXUIElementRef a = AXUIElementCreateApplication(pid); CFTypeRef list = NULL; AXUIElementSetMessagingTimeout(a, 1.0f);
        if (AXUIElementCopyAttributeValue(a, kAXWindowsAttribute, &list) == kAXErrorSuccess && list) {
            for (id w in (__bridge NSArray *)list) {
                AXUIElementRef e = (__bridge AXUIElementRef)w; CFTypeRef t = NULL; AXUIElementCopyAttributeValue(e, kAXTitleAttribute, &t);
                NSString *title = t ? CFBridgingRelease(t) : nil;
                if (want && ![want isEqual:title]) continue;
                AXUIElementSetAttributeValue(e, kAXMinimizedAttribute, kCFBooleanFalse); AXUIElementPerformAction(e, kAXRaiseAction); break;
            }
            CFRelease(list);
        }
        CFRelease(a);
    });
}
static int typing_ok(void) { return g_target && NSWorkspace.sharedWorkspace.frontmostApplication.processIdentifier == g_target; }     /* only into the program they were looking at */
static void mac_key_with(CGKeyCode k, const UniChar *u, int n, CGEventFlags fl)
{
    for (int down = 1; down >= 0; down--) {
        CGEventRef e = CGEventCreateKeyboardEvent(NULL, k, down); if (!e) return;
        CGEventSetFlags(e, fl); if (n) CGEventKeyboardSetUnicodeString(e, (UniCharCount)n, u);
        CGEventPostToPid(g_target, e); CFRelease(e);
    }
}
static void mac_key(CGKeyCode k, const UniChar *u, int n) { mac_key_with(k, u, n, 0); }
static int plat_ai_hold(const char *k, int down)
{
    static pid_t to; static CGEventFlags mod;            /* what went down is let go in the same program */
    if (!k) return typing_ok();
    if (down) { if (!typing_ok() || IsSecureEventInputEnabled()) return 0; to = g_target; }
    static const CGKeyCode V[] = { 36, 48, 53, 51, 49, 126, 125, 123, 124, 116, 121, 117, 56, 59 };        /* in the order of HOLD_NAME */
    static const unsigned char L[] = { 0, 11, 8, 2, 14, 3, 5, 4, 34, 38, 40, 37, 46, 45, 31, 35, 12, 15, 1, 17, 32, 9, 13, 7, 16, 6 }, D[] = { 29, 18, 19, 20, 21, 23, 22, 26, 28, 25 };
    int c = -1; if (!k[1]) c = k[0] >= 'a' && k[0] <= 'z' ? L[k[0] - 'a'] : k[0] >= '0' && k[0] <= '9' ? D[k[0] - '0'] : -1;
    else for (size_t i = 0; i < sizeof V / sizeof *V; i++) if (!strcmp(HOLD_NAME[i], k)) c = V[i];
    if (c < 0) return 1;
    CGEventFlags f = c == 56 ? kCGEventFlagMaskShift : c == 59 ? kCGEventFlagMaskControl : 0; if (down) mod |= f; else mod &= ~f;
    CGEventRef e = CGEventCreateKeyboardEvent(NULL, (CGKeyCode)c, down != 0); if (!e) return 1;
    CGEventSetFlags(e, mod); CGEventPostToPid(to, e); CFRelease(e); return 1;
}
static void plat_ai_key(const char *k)
{
    static const struct { const char *k; CGKeyCode c; UniChar u; } ED[] = { { "copy", 8, 'c' }, { "cut", 7, 'x' }, { "paste", 9, 'v' }, { "selectall", 0, 'a' } };
    for (int i = 0; i < 4; i++) if (!strcmp(ED[i].k, k)) { if (typing_ok() && !IsSecureEventInputEnabled()) mac_key_with(ED[i].c, &ED[i].u, 1, kCGEventFlagMaskCommand); return; }
    static const CGKeyCode V[] = { 36, 48, 53, 51, 49, 126, 125, 123, 124, 116, 121, 117 };        /* in the order of AI_KEYS */
    if (!typing_ok()) return;
    for (size_t i = 0; i < sizeof V / sizeof *V; i++) if (!strcmp(AI_KEYS[i], k)) mac_key(V[i], NULL, 0);
}
static void plat_ai_type(const char *t)
{
    if (!typing_ok() || IsSecureEventInputEnabled()) { snprintf(g_ai.note, sizeof g_ai.note, "Stopped typing: another window came to the front."); ai_end(); return; }      /* (secure input: a password box) */
    NSString *s = @(t);
    [s enumerateSubstringsInRange:NSMakeRange(0, s.length) options:NSStringEnumerationByComposedCharacterSequences usingBlock:^(NSString *c, NSRange r, NSRange er, BOOL *stop) {
        (void)r; (void)er; (void)stop;
        if ([c isEqualToString:@"\n"]) { mac_key(36, NULL, 0); return; }
        if ([c isEqualToString:@"\t"]) { mac_key(48, NULL, 0); return; }
        UniChar u[20]; int n = c.length > 20 ? 20 : (int)c.length; [c getCharacters:u range:NSMakeRange(0, (NSUInteger)n)]; mac_key(0, u, n);
    }];
}

/* ------------------------------------------------------------------ the box you write to a pet in, and the one that asks */
/* a window without a title bar may not be typed in unless it says so; and it takes the keyboard's cut, copy and paste itself */
@interface CWTalkPanel : NSPanel
@end
@implementation CWTalkPanel
- (BOOL)canBecomeKeyWindow { return YES; }
- (BOOL)performKeyEquivalent:(NSEvent *)e
{
    if ((e.modifierFlags & NSEventModifierFlagDeviceIndependentFlagsMask & ~NSEventModifierFlagCapsLock) == NSEventModifierFlagCommand) {
        NSString *k = e.charactersIgnoringModifiers.lowercaseString;
        SEL a = [k isEqualToString:@"v"] ? @selector(paste:) : [k isEqualToString:@"c"] ? @selector(copy:) : [k isEqualToString:@"x"] ? @selector(cut:) : [k isEqualToString:@"a"] ? @selector(selectAll:) : NULL;
        if (a && [NSApp sendAction:a to:nil from:self]) return YES;
    }
    return [super performKeyEquivalent:e];
}
@end
/* the text box is a speech bubble with its tail on the pet */
@interface CWBubble : NSView
@end
@implementation CWBubble
- (void)drawRect:(NSRect)d
{
    (void)d; CGFloat W = self.bounds.size.width, H = self.bounds.size.height, c = W / 2;
    NSBezierPath *b = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(1, 9, W - 2, H - 10) xRadius:11 yRadius:11], *t = [NSBezierPath bezierPath];
    [t moveToPoint:NSMakePoint(c - 7, 10)]; [t lineToPoint:NSMakePoint(c - 2, 1)]; [t lineToPoint:NSMakePoint(c + 5, 10)];
    b.lineWidth = t.lineWidth = 1.8; [[NSColor colorWithSRGBRed:0.17 green:0.16 blue:0.22 alpha:1] setStroke]; [NSColor.whiteColor setFill];
    [b fill]; [b stroke]; [t fill]; [t stroke]; NSRectFill(NSMakeRect(c - 5.5, 9.9, 9, 2));
}
@end
@interface CWBox : NSObject <NSWindowDelegate, NSTextFieldDelegate> { @public int who; BOOL plan; }
@property (strong) NSPanel *panel;
@property (strong) NSTextField *field;
@end
static CWBox *g_box;
/* the menu and the box take the keyboard: the program that had it gets it back */
static pid_t g_was_front;
static void box_kill(void) { BOOL mine = g_box.panel.isKeyWindow; [g_box.panel orderOut:nil]; g_box = nil; if (mine && g_was_front) [[NSRunningApplication runningApplicationWithProcessIdentifier:g_was_front] activateWithOptions:0]; }
@implementation CWBox
- (void)finish:(BOOL)yes
{
    if (g_box != self) return;
    self.panel.delegate = nil; NSString *t = [self.field.stringValue copy]; box_kill();
    if (g_target && plan && yes) [[NSRunningApplication runningApplicationWithProcessIdentifier:g_target] activateWithOptions:0];
    if (plan) { BOOL y = yes; mac_after(y ? 0.3 : 0, ^{ ai_confirm(y); }); }
    else ai_talk(who, yes && t.length ? t.UTF8String : "");
}
- (void)yes:(id)s { (void)s; [self finish:YES]; }
- (void)no:(id)s { (void)s; [self finish:NO]; }
- (BOOL)control:(NSControl *)c textView:(NSTextView *)v doCommandBySelector:(SEL)a
{
    (void)c; (void)v;
    if (a == @selector(insertNewline:)) { [self finish:YES]; return YES; }
    if (a == @selector(cancelOperation:)) { [self finish:NO]; return YES; }
    return NO;
}
- (BOOL)windowShouldClose:(NSWindow *)w { (void)w; [self finish:NO]; return NO; }
@end
static void talk_open(Pet *p)
{
    int W = 290, H = 47, x, y;
    if (!ai_box_at(p->who, (int)(W * mac_k()), (int)(H * mac_k()), &x, &y)) return;
    CWBox *b = [CWBox new]; b->who = p->who; b->plan = NO;
    NSPanel *w = [[CWTalkPanel alloc] initWithContentRect:cocoa_rect(x, y, (int)(W * mac_k()), (int)(H * mac_k())) styleMask:NSWindowStyleMaskBorderless backing:NSBackingStoreBuffered defer:NO];
    w.opaque = NO; w.backgroundColor = NSColor.clearColor; w.hasShadow = NO; w.level = g_level + 2; w.hidesOnDeactivate = NO; w.releasedWhenClosed = NO; w.delegate = b; b.panel = w;
    w.collectionBehavior = NSWindowCollectionBehaviorCanJoinAllSpaces | NSWindowCollectionBehaviorFullScreenAuxiliary;
    w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameAqua];
    w.contentView = [[CWBubble alloc] initWithFrame:NSMakeRect(0, 0, W, H)];
    NSTextField *f = [[NSTextField alloc] initWithFrame:NSMakeRect(11, 18, W - 42, 20)]; b.field = f;
    f.bezeled = NO; f.drawsBackground = NO; f.focusRingType = NSFocusRingTypeNone; f.font = [NSFont systemFontOfSize:13]; f.usesSingleLineMode = YES; f.cell.scrollable = YES; f.delegate = b;
    { char q[200]; box_hint(p, q, sizeof q); NSString *hint = [NSString stringWithUTF8String:q]; f.placeholderString = hint ? hint : @""; }
    NSButton *no = [NSButton buttonWithTitle:@"\u00D7" target:b action:@selector(no:)]; no.bordered = NO; no.frame = NSMakeRect(W - 30, 17, 24, 22);
    [w.contentView addSubview:f]; [w.contentView addSubview:no];
    g_box = b;
    if (!NSApp.mainMenu) add_edit_menu();
    [NSApp activateIgnoringOtherApps:YES]; [w makeKeyAndOrderFront:nil]; [w makeFirstResponder:f];
}
static void box_open(Pet *p, const char *plan)
{
    if (g_box) { [g_box.panel orderOut:nil]; g_box = nil; }
    if (!plan) { talk_open(p); return; }
    CWBox *b = [CWBox new]; b->who = p->who; b->plan = YES;
    NSTextField *l = [NSTextField wrappingLabelWithString:@(plan)];
    CGFloat W = 420, lh = ceil([l sizeThatFits:NSMakeSize(W - 32, 2000)].height), H = lh + 76;
    NSPanel *w = [[NSPanel alloc] initWithContentRect:NSMakeRect(0, 0, W, H) styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable backing:NSBackingStoreBuffered defer:NO];
    w.title = [NSString stringWithFormat:@"%@ wants to do this for you", wstr(CHARS[p->who].name)];
    w.level = g_level + 2; w.hidesOnDeactivate = NO; w.releasedWhenClosed = NO; w.delegate = b; b.panel = w;
    w.collectionBehavior = NSWindowCollectionBehaviorCanJoinAllSpaces | NSWindowCollectionBehaviorFullScreenAuxiliary;
    l.frame = NSMakeRect(16, H - 14 - lh, W - 32, lh); [w.contentView addSubview:l];
    NSButton *yes = [NSButton buttonWithTitle:@"Do it" target:b action:@selector(yes:)], *no = [NSButton buttonWithTitle:@"No" target:b action:@selector(no:)];
    yes.keyEquivalent = @"\r"; no.keyEquivalent = @"\033";
    yes.frame = NSMakeRect(W - 106, 12, 92, 30); no.frame = NSMakeRect(W - 200, 12, 92, 30); [w.contentView addSubview:yes]; [w.contentView addSubview:no];
    NSRect f = w.frame; f.origin.x = fmax(p->work_l / mac_k() + 8, fmin(p->work_r / mac_k() - 8 - f.size.width, p->px / mac_k() - f.size.width / 2));
    f.origin.y = primary_height() - fmax(p->work_t / mac_k() + 8 + f.size.height, (p->py - stand_height(p)) / mac_k() - 60);
    [w setFrameOrigin:f.origin];
    g_box = b;
    if (!NSApp.mainMenu) add_edit_menu();
    [NSApp activateIgnoringOtherApps:YES]; [w makeKeyAndOrderFront:nil];
}
static void plat_ai_talk(Pet *p) { box_open(p, NULL); }
static void plat_ai_confirm(const char *plan) { Pet *p = ai_pet(); if (p) box_open(p, plan); }
static void plat_ai_settings(void) { open_studio(); }
static void ai_mac_tick(void)
{
    static int n; if (!g_box && ++n % 6 == 0) { NSRunningApplication *a = NSWorkspace.sharedWorkspace.frontmostApplication; if (a && a.processIdentifier != getpid()) g_was_front = a.processIdentifier; }
    if (g_box && g_box->plan && g_ai.phase != AP_CONFIRM) box_kill();        /* answered in the settings window */
    if (g_box && !g_box->plan) {                          /* the text box stays above him */
        NSRect f = g_box.panel.frame; int x, y;
        if (!ai_box_at(g_box->who, (int)(f.size.width * mac_k()), (int)(f.size.height * mac_k()), &x, &y)) box_kill();
        else { NSRect n = cocoa_rect(x, y, (int)(f.size.width * mac_k()), (int)(f.size.height * mac_k())); if (fabs(n.origin.x - f.origin.x) + fabs(n.origin.y - f.origin.y) > 2) [g_box.panel setFrameOrigin:n.origin]; }
    }
    static int asked, was; int on = (g_ai.sw & (AI_CONTENT | AI_ACT)) != 0;
    if (on && !was && !asked && !AXIsProcessTrusted()) { asked = 1; AXIsProcessTrustedWithOptions((__bridge CFDictionaryRef)@{ (__bridge id)kAXTrustedCheckOptionPrompt : @YES }); }     /* macOS shows where to allow it */
    was = on;
}
