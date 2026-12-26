#!/usr/bin/env bash
# Prepare the exact offline source archive used by makepkg, including from a ZIP checkout.
set -euo pipefail
cd "$(dirname "$0")/../.."
export LC_ALL=C
version=$(sed -n 's/^pkgver=//p' packaging/arch/PKGBUILD)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]
name=adw-gtk3-for-qt-$version
tar --format=gnu --sort=name --owner=0 --group=0 --numeric-owner --mtime=@0 \
    --mode=0644 --transform="s,^,$name/," -cf - \
    LICENSE adw-gtk3-for-qt.pro src/*.cpp src/*.h src/style.json tests/*.cpp tests/*.pro \
    | gzip -n >"packaging/arch/$name.tar.gz"
