#!/usr/bin/env bash
# Usage : ./linux/run.sh [EventBusEx] [release|debug]
# Compile avec MinGW puis lance l'exe sous Wine.
set -euo pipefail

APP=${1:-EventBusEx}
MODE=${2:-release}
ROOT=$(cd "$(dirname "$0")/.." && pwd)

case "$MODE" in
	release) BUILD=$ROOT/linux/build; TYPE=Release ;;
	debug)   BUILD=$ROOT/linux/build-debug; TYPE=Debug ;;
	*) echo "mode inconnu : $MODE (release|debug)"; exit 1 ;;
esac

cmake -S "$ROOT/linux" -B "$BUILD" -DCMAKE_BUILD_TYPE=$TYPE -DCMAKE_TOOLCHAIN_FILE="$ROOT/linux/mingw-toolchain.cmake" >/dev/null
cmake --build "$BUILD" --target "$APP" -j"$(nproc)"

export WINEPREFIX=${WINEPREFIX:-$HOME/.wine-cpu-engine}
export WINEDEBUG=${WINEDEBUG:--all}
cd "$BUILD"
exec wine "./$APP.exe"
