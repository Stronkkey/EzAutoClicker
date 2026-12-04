#!/usr/bin/env bash
set -euo pipefail

export ORIGINAL_PWD="$PWD"

[ -f "../meson.build" ] && cd ..

mkdir -p build-flatpak
flatpak-builder --force-clean --ccache --repo=repo build-flatpak io.github.Stronkkey.EzAutoClicker.yml
flatpak build-bundle repo io.github.Stronkkey.EzAutoClicker.flatpak io.github.Stronkkey.EzAutoClicker
cd "$ORIGINAL_PWD"
