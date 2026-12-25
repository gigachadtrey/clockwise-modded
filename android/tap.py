"""CI helper: tap the button with this label on the emulator; says what is on screen if it is not there."""
import re, subprocess, sys, time
want, seen = sys.argv[1].lower(), []
for attempt in range(8):
    subprocess.run("adb shell uiautomator dump /sdcard/u.xml", shell=True, capture_output=True)
    xml = subprocess.run("adb shell cat /sdcard/u.xml", shell=True, capture_output=True, text=True).stdout
    seen = []
    for node in re.findall(r'<node (?:[^>"]|"[^"]*")*>', xml):
        label = re.search(r' text="([^"]*)"', node)
        box = re.search(r'bounds="\[(-?\d+),(-?\d+)\]\[(-?\d+),(-?\d+)\]"', node)
        if not label or not box:         # some views come without a label or a place: they are not the button
            continue
        text, a = label.group(1), list(map(int, box.groups()))
        if text:
            seen.append(text)
        if text.lower().rstrip(" \u25b8") == want:
            subprocess.run("adb shell input tap %d %d" % ((a[0] + a[2]) // 2, (a[1] + a[3]) // 2), shell=True)
            sys.exit(0)
    for t in seen:                       # a slow emulator likes to claim something "isn't responding"
        if t.lower() == "wait":
            subprocess.run([sys.executable, __file__, "Wait"])
    time.sleep(4)
print("no button '%s'; on screen: %s" % (want, seen))
sys.exit(1)
