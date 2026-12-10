#!/usr/bin/env bash
# Builds the macOS version for Apple Silicon (arm64): window, sound and pads with SDL2, OpenGL core profile.
#   bash source/build-mac.sh
# Needs the Xcode command line tools (clang) and the official SDL2.framework (SDL2-2.32.x.dmg from libsdl.org) in the
# folder SDL2_FW (default: mac-deps next to this script's folder). The .app is made by package-mac.sh.
# The code shared with Windows and Linux is the same; what is only for the Mac is between #ifdef __APPLE__.
# Variables: OUT (output folder, default build-mac/), SDL2_FW, CC, JOBS, MACOS_MIN (oldest macOS, default 11.0).
set -euo pipefail

root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
project="$(cd -- "$root/.." && pwd)"
out="${OUT:-$project/build-mac}"
obj="$out/obj"
cc="${CC:-clang}"
jobs="${JOBS:-$(sysctl -n hw.ncpu 2>/dev/null || echo 4)}"
fw="${SDL2_FW:-$project/mac-deps}"
[[ -d "$fw/SDL2.framework" ]] || { printf 'SDL2.framework is required in %s (set SDL2_FW).\n' "$fw" >&2; exit 1; }

mkdir -p "$obj"
# the same flags as build-linux.sh; _DARWIN_C_SOURCE keeps the rest of the system functions visible with _XOPEN_SOURCE
# (ucontext, used by the emulation thread, is only declared with _XOPEN_SOURCE on macOS)
export CC_CMD="$cc -arch arm64 -mmacosx-version-min=${MACOS_MIN:-11.0} -O2 -w -DHOST_DIRECT -D_XOPEN_SOURCE=600 -D_DARWIN_C_SOURCE -DGL_SILENCE_DEPRECATION -pthread"
export INCS="-I$root/runtime -I$root/generated -I$root/host -I$root/port -I$root/thirdparty -I$fw/SDL2.framework/Headers -F$fw"
export root obj

compile_one() {
    local f="$1" rel o
    rel="${f#"$root"/}"
    o="$obj/${rel//\//_}.o"
    # shellcheck disable=SC2086
    $CC_CMD $INCS -c "$f" -o "$o" || { printf 'FAILED %s\n' "$f" >&2; return 255; }
}
export -f compile_one

sources=()
while IFS= read -r -d '' f; do sources+=("$f"); done < <(
    find "$root/generated" "$root/runtime" "$root/host" "$root/port" "$root/amiga" -type f -name '*.c' -print0
)
sources+=("$root/thirdparty/stb_vorbis.c")
printf 'compiling %d C files (%s jobs)\n' "${#sources[@]}" "$jobs"
printf '%s\0' "${sources[@]}" | xargs -0 -n 1 -P "$jobs" bash -c 'compile_one "$0"'

# SDL2.framework goes inside the .app (Contents/Frameworks)
# shellcheck disable=SC2086
$cc -arch arm64 -mmacosx-version-min=${MACOS_MIN:-11.0} -pthread -o "$out/dowport" "$obj"/*.o -F"$fw" -framework SDL2 \
    -framework OpenGL -Wl,-rpath,@executable_path/../Frameworks -lm
printf 'Built %s\n' "$out/dowport"
