#!/usr/bin/env bash
# Build the DRIFT plugin formats and install them into the local plugin folders so
# you can load DRIFT in a DAW. The copy itself is done by JUCE's
# COPY_PLUGIN_AFTER_BUILD; this script just builds the plugin targets — which
# scripts/run.sh does NOT (it only builds the Standalone) — and reports where they
# landed.
#
# Installs to:
#   macOS:  ~/Library/Audio/Plug-Ins/VST3/DRIFT.vst3
#           ~/Library/Audio/Plug-Ins/Components/DRIFT.component   (AU)
#   Linux:  ~/.vst3/DRIFT.vst3
#
# Usage:
#   scripts/install.sh              # build + install VST3 (+ AU on macOS)
#   scripts/install.sh --clean      # wipe build/ first
#   scripts/install.sh --config Debug
#   scripts/install.sh --validate   # run auval on the AU afterwards (macOS)
set -euo pipefail

repo_root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$repo_root"

config="Release"
clean=0
validate=0
extra_cmake=()

while [[ $# -gt 0 ]]; do
    case "$1" in
        --clean)    clean=1; shift ;;
        --config)   config="$2"; shift 2 ;;
        --validate) validate=1; shift ;;
        -D*)        extra_cmake+=("$1"); shift ;;
        -h|--help)  sed -n '2,18p' "$0"; exit 0 ;;
        *)          echo "unknown arg: $1" >&2; exit 2 ;;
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

# Plugin formats to build/install. AU is macOS-only.
targets=(DRIFT_VST3)
if [[ "$(uname -s)" == "Darwin" ]]; then
    targets+=(DRIFT_AU)
fi

echo "==> configuring ($config)"
cmake -B "$build_dir" -S . "${generator[@]}" \
    -DCMAKE_BUILD_TYPE="$config" \
    ${extra_cmake[@]+"${extra_cmake[@]}"}

echo "==> building + installing: ${targets[*]}"
cmake --build "$build_dir" --config "$config" --target "${targets[@]}" -j

echo
echo "==> installed:"
for d in \
    "$HOME/Library/Audio/Plug-Ins/VST3/DRIFT.vst3" \
    "$HOME/Library/Audio/Plug-Ins/Components/DRIFT.component" \
    "$HOME/.vst3/DRIFT.vst3"; do
    [[ -e "$d" ]] && echo "    $d"
done

if (( validate )) && [[ "$(uname -s)" == "Darwin" ]]; then
    echo
    echo "==> auval"
    auval -v aufx Drft Crno
fi
