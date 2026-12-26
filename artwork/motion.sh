#!/usr/bin/env bash
# One unscaled render grid for every transition and the spacewalk loop.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build backgrounds/intros
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-12}
# shellcheck disable=SC2046
"${CXX:-g++}" -std=c++20 -O3 -Wall -Wextra -fopenmp -fPIC artwork/motion.cpp -o build/motion \
    $(pkg-config --cflags --libs Qt6Gui)

encode() {
  local scene=$1 dest=$2 crf=$3
  echo "Rendering $dest"
  build/motion "$scene" |
    ffmpeg -y -v error -f rawvideo -video_size 7680x2160 -framerate 30 -pixel_format bgra -i - \
      -vf 'scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int,setsar=1' \
      -an -colorspace bt709 -color_trc bt709 -color_primaries bt709 -color_range tv \
      -c:v libx265 -pix_fmt yuv420p -tag:v hvc1 -preset fast -crf "$crf" -g 90 \
      -x265-params 'pools=16:log-level=error' -movflags +faststart "build/$scene.mp4"
  mv "build/$scene.mp4" "$dest"
}
case ${1:-all} in
  intro|loop|all|check) ;;
  *) exit 2 ;;
esac
for name in 2-liftoff 3-horizon 4-eva 5-drift; do
  if [[ ${1:-all} == check ]]; then
    build/motion "$name" build/keys
  elif [[ $name == 5-drift ]]; then
    if [[ ${1:-all} != intro ]]; then encode "$name" "backgrounds/$name.mp4" 18; fi
  elif [[ ${1:-all} != loop ]]; then
    encode "$name" "backgrounds/intros/$name.mp4" 14
  fi
done
