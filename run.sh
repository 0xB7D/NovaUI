#!/usr/bin/env sh
set -eu
cd "$(dirname "$0")"
if [ ! -x build/NovaShowcase ]; then
    sh ./build.sh
fi
exec ./build/NovaShowcase "$@"
