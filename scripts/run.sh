#!/usr/bin/env bash
# Build (if needed) and launch the DRIFT standalone plugin on macOS.
#
# Usage:
#   scripts/run.sh                # incremental build + launch
#   scripts/run.sh --clean        # wipe build/ first
#   scripts/run.sh --config Debug # build Debug instead of Release
#   scripts/run.sh --no-run       # only build, don't launch
set -euo pipefail

repo_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$repo_root"

config="Release"
clean=0
run=1
extra_cmake=()

while [[ $# -gt 0 ]]; do
    case "$1" in
        --clean)            clean=1; shift ;;
        --config)           config="$2"; shift 2 ;;
        --no-run)           run=0; shift ;;
        -D*)                extra_cmake+=("$1"); shift ;;
        -h|--help)
            sed -n '2,9p' "$0"; exit 0 ;;
        *)
            echo "unknown arg: $1" >&2; exit 2 ;;
    esac
done

# On macOS, pin the toolchain SDK to the active Xcode so JUCE's juceaide compiles
# (a newer Command Line Tools SDK can mismatch an older Xcode clang). Respects any
# DEVELOPER_DIR / SDKROOT you've already exported.
if [[ "$(uname -s)" == "Darwin" ]]; then
    : "${DEVELOPER_DIR:=$(xcode-select -p 2>/dev/null || true)}"
    : "${SDKROOT:=$(xcrun --sdk macosx --show-sdk-path 2>/dev/null || true)}"
    export DEVELOPER_DIR SDKROOT
fi

build_dir="build"

if (( clean )) && [[ -d "$build_dir" ]]; then
    echo "==> cleaning $build_dir"
    rm -rf "$build_dir"
fi

generator=()
if command -v ninja >/dev/null 2>&1; then
    generator=(-G Ninja)
fi

echo "==> configuring ($config)"
cmake -B "$build_dir" -S . "${generator[@]}" \
    -DCMAKE_BUILD_TYPE="$config" \
    ${extra_cmake[@]+"${extra_cmake[@]}"}

echo "==> building DRIFT Standalone ($config)"
cmake --build "$build_dir" --config "$config" --target DRIFT_Standalone -j

app_bundle="$build_dir/DRIFT_artefacts/Standalone/DRIFT.app"
if [[ ! -d "$app_bundle" ]]; then
    # Multi-config generators (Xcode, MSVC) nest the bundle under the config name.
    app_bundle="$build_dir/DRIFT_artefacts/$config/Standalone/DRIFT.app"
fi

if [[ ! -d "$app_bundle" ]]; then
    echo "could not find DRIFT.app under $build_dir/DRIFT_artefacts" >&2
    exit 1
fi

echo "==> built: $app_bundle"

if (( run )); then
    echo "==> launching"
    open "$app_bundle"
fi
