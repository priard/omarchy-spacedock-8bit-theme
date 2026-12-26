#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build backgrounds/intros docs extras/branding
target=${1:-all}
case "$target" in
  all|stills|intro) ;;
  *) echo "Usage: $0 [stills|intro|all]" >&2; exit 2 ;;
esac
# shellcheck disable=SC2046
"${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra -fPIC artwork/convert.cpp -o build/convert \
    $(pkg-config --cflags --libs Qt6Gui)
if [[ $target != intro ]]; then
  build/convert
fi
if [[ $target != stills ]]; then
  build/convert intro |
    ffmpeg -y -v error -f rawvideo -video_size 1280x360 -framerate 30 -pixel_format bgra -i - \
      -vf 'scale=5120:1440:flags=neighbor:out_color_matrix=bt709:out_range=tv,setsar=1' \
      -an -colorspace bt709 -color_trc bt709 -color_primaries bt709 -color_range tv \
      -c:v libx265 -pix_fmt yuv420p -tag:v hvc1 -preset fast -crf 13 -g 72 \
      -x265-params 'pools=12:log-level=error' -movflags +faststart build/relay.mp4
  mv build/relay.mp4 backgrounds/intros/1-relay.mp4
fi
