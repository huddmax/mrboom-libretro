#!/bin/bash
# Compiles the game and builds a self-contained "Mr Boom.app" next to this repository.
# Everything is inside the app: macOS blocks apps opened from Finder from reading Downloads.
set -euo pipefail
REPO="$(cd "$(dirname "$0")/../.." && pwd)"
APP="${1:-$REPO/../Mr Boom.app}"
cd "$REPO"
[ -e libretro-common/include/file/file_path.h ] || git submodule update --init --depth 1
export LIBRARY_PATH="$(brew --prefix)/lib"
rm -f sdl2/sdl2.o mrboom # headers are not tracked by the Makefile
make -j6 mrboom LIBSDL2=1

TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
C="$TMP/Mr Boom.app/Contents"
mkdir -p "$C/MacOS" "$C/Resources/Assets/hd"
cp mrboom "$C/MacOS/mrboom"
cp Assets/hd/screens.zip "$C/Resources/Assets/hd/"
cp Assets/mac/mrboom.icns "$C/Resources/AppIcon.icns"
cat > "$C/Info.plist" <<'P'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleName</key><string>Mr Boom</string>
<key>CFBundleIdentifier</key><string>local.mrboom.game</string>
<key>CFBundleExecutable</key><string>mrboom</string>
<key>CFBundleIconFile</key><string>AppIcon</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleVersion</key><string>4</string>
<key>NSHighResolutionCapable</key><true/>
<key>NSBluetoothAlwaysUsageDescription</key><string>Usar controles Bluetooth no jogo.</string>
</dict></plist>
P
codesign --force --sign - "$TMP/Mr Boom.app"
rm -rf "$APP"
mv "$TMP/Mr Boom.app" "$APP"
touch "$APP"
echo "OK: $APP"
