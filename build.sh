#!/usr/bin/env bash
# Builds ERUltrawide.asi and the release zip. Needs zig (e.g. `pip install ziglang`) and curl/unzip/zip.
set -euo pipefail
cd "$(dirname "$0")"
if [ -z "${ZIG:-}" ]; then command -v zig >/dev/null && ZIG=zig || ZIG="python3 -m ziglang"; fi
UAL_VERSION=v9.7.4
VERSION=$(grep -oP '#define ERU_VERSION "\K[^"]+' src/ERUltrawide.c)

rm -rf build && mkdir -p build/pkg/scripts
$ZIG cc -target x86_64-windows-gnu -O2 -shared -s -o build/pkg/scripts/ERUltrawide.asi src/ERUltrawide.c -luser32 -lversion
rm -f build/pkg/scripts/ERUltrawide.lib
cp src/ERUltrawide.ini build/pkg/scripts/

curl -sSL -o build/ual.zip "https://github.com/ThirteenAG/Ultimate-ASI-Loader/releases/download/$UAL_VERSION/Ultimate-ASI-Loader_x64.zip"
unzip -qjo build/ual.zip dinput8.dll -d build/pkg
cp LICENSE build/pkg/LICENSE-ERUltrawide.txt
curl -sSL -o build/pkg/LICENSE-UltimateASILoader.txt https://raw.githubusercontent.com/ThirteenAG/Ultimate-ASI-Loader/master/license

(cd build/pkg && zip -qr "../ERUltrawide-$VERSION.zip" .)
echo "build/ERUltrawide-$VERSION.zip"
