#!/bin/sh
# Build in a separate directory for each Qt major version. Installation is opt-in.
set -eu
cd "$(dirname "$0")"
source_dir=$PWD
case "${1:-6}" in
    6) major=6; qmake_bin=${QMAKE:-qmake6} ;;
    5) major=5; qmake_bin=${QMAKE:-qmake-qt5} ;;
    *) echo 'Usage: ./build.sh [5|6]' >&2; exit 2 ;;
esac
version=$("$qmake_bin" -query QT_VERSION)
if [ "${version%%.*}" != "$major" ]; then
    echo "Expected Qt $major, found Qt $version" >&2
    exit 1
fi
build=${BUILD_DIR:-"$source_dir/build-$major"}
root=${PLUGIN_ROOT:-$("$qmake_bin" -query QT_INSTALL_PLUGINS)}
mkdir -p "$build/tests"
cd "$build"
build=$PWD
"$qmake_bin" "$source_dir/adw-gtk3-for-qt.pro" "PLUGIN_ROOT=$root"
make -j"${JOBS:-1}"
cd tests
"$qmake_bin" "$source_dir/tests/smoke.pro"
make -j"${JOBS:-1}"
QT_QPA_PLATFORM=offscreen QT_PLUGIN_PATH="$build/plugins" QT_FORCE_STDERR_LOGGING=1 ./adw-smoke
printf '\nQt %s passed. Install destination is %s/styles\n' "$version" "$root"
printf 'Stage with\nmake -C "%s" INSTALL_ROOT="$PWD/stage" install\n' "$build"
