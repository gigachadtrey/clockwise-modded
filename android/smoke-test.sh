#!/bin/sh
# CI only: install the APK on a throwaway emulator, let the pets out, poke one, and fail if the app died.
set -e
trap 'rc=$?; [ $rc = 0 ] || { echo "---- why"; adb logcat -d | grep -A30 -E "FATAL EXCEPTION|Fatal signal|>>> mod.clockwise" | head -60; adb logcat -d | grep -E "mod.clockwise|AndroidRuntime|Clockwise|DEBUG   |ActivityTaskManager" | tail -60; }; exit $rc' EXIT
SDK=$ANDROID_HOME; IMG="system-images;android-34;google_apis;x86_64"
yes | "$SDK/cmdline-tools/latest/bin/sdkmanager" "$IMG" emulator platform-tools >/dev/null
export ANDROID_AVD_HOME="$HOME/avd"; mkdir -p "$ANDROID_AVD_HOME"
echo no | "$SDK/cmdline-tools/latest/bin/avdmanager" create avd -n t -k "$IMG" -d pixel_6 --force
export PATH="$SDK/platform-tools:$PATH"
"$SDK/emulator/emulator" -avd t -no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot >emu.log 2>&1 &
timeout 300 adb wait-for-device || { cat emu.log; exit 1; }
timeout 600 sh -c 'until [ "$(adb shell getprop sys.boot_completed | tr -d "\r")" = 1 ]; do sleep 3; done' || { cat emu.log; exit 1; }
sleep 20
adb install Clockwise-android.apk
adb shell appops set mod.clockwise SYSTEM_ALERT_WINDOW allow
adb shell pm grant mod.clockwise android.permission.POST_NOTIFICATIONS
adb logcat -c
adb shell am start -W -n mod.clockwise/.MainActivity
sleep 3
python3 android/tap.py "Start"
sleep 25
adb shell dumpsys window windows | grep -A14 "Window #.*mod.clockwise" | grep -E "Window #|mAttrs|Requested" | head -20
# drag whichever little window is a pet across the screen
P=$(adb shell dumpsys window windows | grep -A30 "Window #.*mod.clockwise" | grep -oE " frame=\[[0-9-]+,[0-9-]+\]\[[0-9-]+,[0-9-]+\]" | tail -1 | grep -oE "[0-9-]+" | python3 -c 'import sys; a=[int(v) for v in sys.stdin.read().split()]; print((a[0]+a[2])//2,(a[1]+a[3])//2)' || echo "540 1800")
echo "pet at $P"
adb shell input swipe $P 300 600 250
sleep 20
# the invisible window over the pet must receive touches
sleep 5
AT=$(adb logcat -d -s Clockwise | grep -oE "at=[0-9-]+,[0-9-]+" | tail -1 | cut -c4- | tr , " ")
echo "touching the pet at $AT"
adb shell input swipe $AT $AT 100
sleep 2
adb logcat -d -s Clockwise | grep -q "touched " && echo "touch reached the pet" || { echo "touch did not reach the pet"; exit 1; }
# the app's settings button must open the menu
adb shell am start -W -n mod.clockwise/.MainActivity
sleep 3
python3 android/tap.py "Friends and settings"
sleep 5
adb shell uiautomator dump /sdcard/u.xml >/dev/null
adb shell cat /sdcard/u.xml | grep -q "Bring a friend" && echo "settings menu opened" || { echo "settings menu did not open"; exit 1; }
# how fast is it with everyone out?
python3 android/tap.py "Bring a friend"
sleep 2
for i in 1 2 3 4 5 6; do adb shell input swipe 540 1700 540 700 200; done
python3 android/tap.py "Bring all friends"
adb shell input keyevent HOME
sleep 60
echo "---- speed"; adb logcat -d -s Clockwise | grep fps= | tail -8
adb logcat -d -s Clockwise AndroidRuntime DEBUG libc | tail -40
# the solid layer (accessibility service) must start too
adb shell am force-stop mod.clockwise
adb shell am start -W -n mod.clockwise/.MainActivity
sleep 5
adb shell settings put secure enabled_accessibility_services mod.clockwise/mod.clockwise.SmoothService
adb shell settings put secure accessibility_enabled 1
sleep 15
adb shell dumpsys accessibility | grep -iE "Bound services|Enabled services|Binding services|Crashed" || true
python3 android/tap.py "Start"
sleep 20
adb logcat -d -s Clockwise | grep "layer=" 
adb logcat -d -s Clockwise | grep -q "layer=accessibility"
adb shell pidof mod.clockwise || { echo "the app is not running"; exit 1; }
! adb logcat -d | grep -E "FATAL EXCEPTION|Fatal signal|ANR in mod.clockwise"
adb logcat -d -s Clockwise | grep -q "started"
adb logcat -d -s Clockwise | grep -q "alive frames"
