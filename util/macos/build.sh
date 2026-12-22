#!/bin/bash
# Run from the source root after staging the Win32 build and shared data.
set -eu
wine=${1:?Provide the path to Wine Stable.app/Contents/Resources/wine}
stage=${2:-release/ko}
app="$stage/SyndWarsFX.app"
contents="$app/Contents"
res="$contents/Resources"
game="$res/Game"
test -x "$wine/bin/wine"
test -f "$stage/windows/syndwarsfx.exe"
test -f "$stage/linux/language/kor/guitext.dat"
test -f "$stage/bflib_test_hangul.exe"
mkdir -p "$contents/MacOS" "$game"
swiftc -O -target arm64-apple-macos13.0 util/macos/Launcher.swift -o "$contents/MacOS/SyndWarsFX"
cp res/syndwarsfx.icns "$res/"
cp util/macos/Info.plist "$contents/"
bash -n util/macos/repair.sh
cp util/macos/repair.sh "$res/"
cp -R "$stage/linux/conf" "$stage/linux/language" "$game/"
cp "$stage/windows/"*.dll "$stage/windows/syndwarsfx.exe" "$stage/bflib_test_hangul.exe" "$game/"
cp AUTHORS COPYING GPL3 bflibrary/Galmuri-OFL.md "$res/"
cp -R "$stage/windows/licenses" "$res/"
ditto "$wine" "$res/Wine"
sed -n '/^CD="/,/^MouseCapture="/p' util/install | sed -e 's/^Language=.*/Language="kor"/' -e 's/\\\\/\\/g' > "$game/config.ini"
grep -q '^Language="kor"' "$game/config.ini"
codesign --force --sign - "$app"
codesign --verify --strict "$app"
