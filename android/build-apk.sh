#!/bin/sh
# Builds Clockwise-android.apk with the plain Android SDK + NDK tools (no Gradle, nothing downloaded).
# Needs ANDROID_HOME (with platforms + build-tools), ANDROID_NDK_HOME, a JDK, and zip. Run from anywhere:  sh android/build-apk.sh
set -e
cd "$(dirname "$0")/.."
: "${ANDROID_HOME:?set ANDROID_HOME}" "${ANDROID_NDK_HOME:?set ANDROID_NDK_HOME}"
BT=$(ls -d "$ANDROID_HOME"/build-tools/* | sort -V | tail -1)
JAR=$(ls "$ANDROID_HOME"/platforms/android-3[4-9]*/android.jar | sort -V | head -1)
TC=$(ls -d "$ANDROID_NDK_HOME"/toolchains/llvm/prebuilt/* | head -1)/bin
VERSION=${VERSION:-1.0}; CODE=${CODE:-1}
rm -rf android-out && mkdir -p android-out/gen android-out/classes android-out/dex

for pair in arm64-v8a:aarch64-linux-android26 armeabi-v7a:armv7a-linux-androideabi26 x86_64:x86_64-linux-android26; do
    abi=${pair%:*}; t=${pair#*:}
    mkdir -p "android-out/lib/$abi"
    "$TC/clang" --target="$t" -O2 -shared -fPIC -Wno-comment -Isrc android/main_android.c src/frames_data.c src/art_blobs.c src/puff.c \
        -lm -Wl,-z,max-page-size=16384 -s -o "android-out/lib/$abi/libclockwise.so"
done

"$BT/aapt2" compile --dir android/res -o android-out/res.zip
"$BT/aapt2" link -I "$JAR" --manifest android/AndroidManifest.xml --min-sdk-version 26 --target-sdk-version 34 \
    --version-name "$VERSION" --version-code "$CODE" --java android-out/gen -o android-out/base.apk android-out/res.zip
[ -f android/src/mod/clockwise/MainActivity.java ] || { echo "the Java sources are missing"; exit 1; }
javac --release 11 -classpath "$JAR" -d android-out/classes $(find android/src android-out/gen -name '*.java')
"$BT/d8" --min-api 26 --lib "$JAR" --output android-out/dex $(find android-out/classes -name '*.class')
cp android-out/dex/classes.dex android-out/
(cd android-out && zip -q base.apk classes.dex lib/*/libclockwise.so)
"$BT/zipalign" -f 4 android-out/base.apk android-out/aligned.apk

# signed with a key made on the spot (nothing secret is kept in this public repo). A newer build therefore needs the old one uninstalled first.
keytool -genkeypair -keystore android-out/key.jks -storepass clockwise -keypass clockwise -alias k -keyalg RSA -keysize 2048 -validity 10000 -dname CN=Clockwise
"$BT/apksigner" sign --ks android-out/key.jks --ks-pass pass:clockwise --out Clockwise-android.apk android-out/aligned.apk
"$BT/apksigner" verify Clockwise-android.apk
ls -la Clockwise-android.apk
