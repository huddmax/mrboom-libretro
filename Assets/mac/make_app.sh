#!/bin/bash
# Compiles the game and builds a self-contained "Kaboom Family.app" next to this repository.
# Everything is inside the app: macOS blocks apps opened from Finder from reading Downloads.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/../.." && pwd)"
APP="${1:-$REPO/../Kaboom Family.app}"
cd "$REPO"
[ -e libretro-common/include/file/file_path.h ] || git submodule update --init --depth 1
export LIBRARY_PATH="$(brew --prefix)/lib"
rm -f sdl2/sdl2.o mrboom # headers are not tracked by the Makefile
make -j6 mrboom LIBSDL2=1

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
C="$TMP/Kaboom Family.app/Contents"
mkdir -p "$C/MacOS" "$C/Resources/Assets/hd" "$C/Resources/Assets/sfx"
cp mrboom "$C/MacOS/mrboom"
cp Assets/hd/screens.zip "$C/Resources/Assets/hd/"
cp Assets/sfx/arigato-checkout.wav "$C/Resources/Assets/sfx/"
cp Assets/mac/mrboom.icns "$C/Resources/AppIcon.icns"
cat > "$C/Info.plist" <<'P'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleName</key><string>Kaboom Family</string>
<key>CFBundleIdentifier</key><string>local.mrboom.game</string>
<key>CFBundleExecutable</key><string>mrboom</string>
<key>CFBundleIconFile</key><string>AppIcon</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>5</string>
<key>NSHighResolutionCapable</key><true/>
<key>NSBluetoothAlwaysUsageDescription</key><string>Usar controles Bluetooth no jogo.</string>
</dict></plist>
P
codesign --force --sign - "$TMP/Kaboom Family.app"
rm -rf "$APP"
mv "$TMP/Kaboom Family.app" "$APP"
touch "$APP"
echo "OK: $APP"
