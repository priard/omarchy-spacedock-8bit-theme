#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
target=${1:-all}
case "$target" in
  all|stills|intro|editions|size) ;;
  loop) exec artwork/motion.sh loop ;;
  *) echo "Usage: $0 [stills|intro|loop|editions|size WIDTHxHEIGHT|all]" >&2; exit 2 ;;
esac
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-12}
# shellcheck disable=SC2046
"${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra -fopenmp -fPIC artwork/convert.cpp -o build/convert \
    $(pkg-config --cflags --libs Qt6Gui)

if [[ $target == size ]]; then
  exec build/convert "${2:?Enter WIDTHxHEIGHT}" "build/$2"
fi
if [[ $target == all || $target == stills ]]; then
  mkdir -p docs extras/branding
  build/convert 7680x2160 backgrounds
fi
if [[ $target == all || $target == intro ]]; then
  mkdir -p backgrounds/intros
  build/convert intro |
    ffmpeg -y -v error -f rawvideo -video_size 7680x2160 -framerate 30 -pixel_format bgra -i - \
      -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,setsar=1' \
      -an -colorspace bt709 -color_trc bt709 -color_primaries bt709 -color_range tv \
      -c:v libx265 -pix_fmt yuv420p -tag:v hvc1 -preset fast -crf 13 -g 72 \
      -x265-params 'pools=12:log-level=error' -movflags +faststart build/relay.mp4
  mv build/relay.mp4 backgrounds/intros/1-relay.mp4
  artwork/motion.sh "$target"
fi
if [[ $target == all || $target == editions ]]; then
  while read -r ratio sizes; do
    echo "$ratio"
    for size in $sizes; do
      [[ $size == 7680x2160 ]] || build/convert "$size" "editions/$size"
    done
  done < artwork/sizes.txt
fi
