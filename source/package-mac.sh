#!/usr/bin/env bash
# Makes DogsOfWar.app from what build-mac.sh compiled and zips it for a release:  bash source/package-mac.sh [version]
#   dist/Dogs-of-War-Atari-ST-Recomp-for-macOS-arm64.zip, with no folder on top (like the Windows ZIP): DogsOfWar.app,
#   recomplauncher.json (RecompLauncher starts the DogsOfWar.app named in start.program) and README-macOS.txt.
# The support files (data, music, shaders, default.json, LICENSE) come from build/, as for the Linux packages.
# SDL2.framework goes inside (Contents/Frameworks). Ad hoc signature (no Apple developer account): macOS blocks the
# downloaded app until it is opened with right click > Open (or the quarantine is removed); README-macOS.txt says how.
# No game data goes in the package: the player's files go to ~/Library/Application Support/Dogs of War/original.
set -euo pipefail
ver="${1:-}"

source_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
project_dir="$(cd -- "$source_dir/.." && pwd)"
build_dir="$project_dir/build"
mac_build="${BUILD:-$project_dir/build-mac}"
out_dir="${OUT:-$project_dir/dist}"
fw="${SDL2_FW:-$project_dir/mac-deps}"
name="Dogs-of-War-Atari-ST-Recomp-for-macOS-arm64"

for path in "$mac_build/dowport" "$build_dir/default.json" "$build_dir/LICENSE" "$build_dir/data" "$build_dir/music" \
    "$build_dir/shaders" "$project_dir/README.md" "$project_dir/CHANGELOG.md" "$project_dir/recomplauncher.json" \
    "$fw/SDL2.framework" "$source_dir/appimage/dogs-of-war.png" "$source_dir/mac/README-macOS.txt" \
    "$source_dir/original/README.txt"; do
    [[ -e "$path" ]] || { printf 'Required file is missing: %s\n' "$path" >&2; exit 1; }
done

stage="$(mktemp -d)"
trap 'rm -rf "$stage"' EXIT
top="$stage/$name"
app="$top/DogsOfWar.app"
res="$app/Contents/Resources"
mkdir -p "$app/Contents/MacOS" "$res" "$app/Contents/Frameworks" "$out_dir"
install -m 755 "$mac_build/dowport" "$app/Contents/MacOS/dowport"
ditto "$fw/SDL2.framework" "$app/Contents/Frameworks/SDL2.framework"
cp -R "$build_dir/data" "$build_dir/music" "$build_dir/shaders" "$res/"
cp "$build_dir/default.json" "$build_dir/LICENSE" "$project_dir/README.md" "$project_dir/CHANGELOG.md" \
    "$project_dir/recomplauncher.json" "$res/"
mkdir -p "$res/original"
cp "$source_dir/original/README.txt" "$res/original/README.txt"

# icon: dogs-of-war.png (256 x 256) to .icns
iconset="$stage/dogs-of-war.iconset"
mkdir -p "$iconset"
for s in 16 32 128 256; do
    sips -z $s $s "$source_dir/appimage/dogs-of-war.png" --out "$iconset/icon_${s}x${s}.png" >/dev/null
    d=$((s * 2))
    if [[ $d -le 256 ]]; then
        sips -z $d $d "$source_dir/appimage/dogs-of-war.png" --out "$iconset/icon_${s}x${s}@2x.png" >/dev/null
    fi
done
iconutil -c icns "$iconset" -o "$res/dogs-of-war.icns"

short="${ver#v}"
short="${short:-0.0.0}"
cat > "$app/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleName</key><string>Dogs of War</string>
    <key>CFBundleDisplayName</key><string>Dogs of War</string>
    <key>CFBundleIdentifier</key><string>io.github.voodatari.dogs-of-war-atari-st-recomp</string>
    <key>CFBundleExecutable</key><string>dowport</string>
    <key>CFBundleIconFile</key><string>dogs-of-war</string>
    <key>CFBundlePackageType</key><string>APPL</string>
    <key>CFBundleShortVersionString</key><string>$short</string>
    <key>CFBundleVersion</key><string>$short</string>
    <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
    <key>LSMinimumSystemVersion</key><string>${MACOS_MIN:-11.0}</string>
    <key>LSApplicationCategoryType</key><string>public.app-category.action-games</string>
    <key>NSHighResolutionCapable</key><true/>
    <key>NSSupportsAutomaticGraphicsSwitching</key><true/>
</dict>
</plist>
EOF

# no game data in the package
if [[ -n "$(find "$top" \( -name 'DOW' -o -iname '*.st' -o -iname '*.adf' -o -iname '*.lha' -o -iname '*.dows' \
        -o -name 'options.json' -o -name 'error.log' -o -path '*/assets/*' \) -print)" ]]; then
    printf 'The package contains game data or files made by the game.\n' >&2
    exit 1
fi

codesign --force --deep --sign - "$app"
codesign --verify --deep --strict "$app"
cp "$source_dir/mac/README-macOS.txt" "$project_dir/recomplauncher.json" "$top/"
# no folder on top, like the Windows ZIP
rm -f "$out_dir/$name.zip"
ditto -c -k --sequesterRsrc "$top" "$out_dir/$name.zip"
printf 'Created %s\n' "$out_dir/$name.zip"
