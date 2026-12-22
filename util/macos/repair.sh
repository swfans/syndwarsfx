#!/bin/bash
# Supplement a local game installation with the packages used by util/install.
set -euo pipefail
cd "${1:?Expected the game directory}"
cache=${2:?Expected a package cache directory}
mkdir -p "$cache"
stage=$(mktemp -d "$cache/repair.XXXXXXXX")
trap 'rm -rf "$stage"' EXIT

package() {
    local kind=$1 version=$2 digest=$3
    local name="syndwarsfx-$kind-${version//./_}.zip"
    local archive="$cache/$name"
    if ! [[ -f "$archive" ]] || [[ $(shasum -a 256 "$archive" | cut -d' ' -f1) != "$digest" ]]; then
        curl --fail --silent --show-error --location --retry 2 --max-time 240 \
            --proto '=https' --proto-redir '=https' \
            "https://github.com/swfans/syndwarsfx-$kind/releases/download/$version/$name" \
            -o "$stage/$name"
        [[ $(shasum -a 256 "$stage/$name" | cut -d' ' -f1) == "$digest" ]] || exit 2
        mv "$stage/$name" "$archive"
    fi
    /usr/bin/ditto -x -k "$archive" "$stage/$kind"
}

supplement() {
    local dest=$1 src
    shift
    mkdir -p "$dest"
    for src in "$@"; do
        [[ -f "$src" ]] || continue
        if [[ ! -e "$dest/${src##*/}" ]]; then
            cp -n "$src" "$dest/"
        fi
    done
}

if [[ ! -s data/pop2-3.dat || ! -s data/pop2-3.tab || ! -s data/fontc0-7.dat ||
      ! -s data/fontc0-7.tab || ! -s data/pointr0-3.dat || ! -s data/pointr0-3.tab ||
      ! -s language/eng/icons0-1.tab || ! -s language/eng/icons0-1.dat ]]; then
    package gfx 1.0.4.312 b46878016ff0c875fedf7741e0379544b59f9aec978ca34f761e349cfb8d5774
    for dir in data data/equip qdata qdata/equip language/eng; do
        supplement "$dir" "$stage/gfx/syndwarsfx/$dir/"*.*
    done
fi
[[ -s language/eng/icons0-1.tab && -s language/eng/icons0-1.dat ]]
if [[ ! -s sound/sound_eng.dat ]]; then
    package sfx 1.0.1.30 18315447088df307068a773e0bd0aa60415de2f4e52e6f3cfb95290acab62096
    supplement sound "$stage/sfx/syndwarsfx/sound/"{sound_eng,syncreds}.dat
fi
if [[ ! -s levels/c074l001.dat && ! -s levels/C074L001.DAT ]]; then
    package levels 1.0.1.38 1b40e28b7ba34ec92f0487153ac871ded9a5dab4b6b1fc5afa5b782911220020
    supplement levels "$stage/levels/syndwarsfx/LEVELS/"C*.*
    supplement maps "$stage/levels/syndwarsfx/MAPS/"MAP*.*
fi
