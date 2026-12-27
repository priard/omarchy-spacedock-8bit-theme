#!/usr/bin/env bash
# Stage the actual Omarchy theme and exercise optional extras in a clean HOME.
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p build
work=$(mktemp -d "$PWD/build/check.XXXXXXXX")
trap 'rm -rf "$work"' EXIT
export HOME="$work/test home" XDG_RUNTIME_DIR="$work/run" XDG_CACHE_HOME="$work/cache"
export XDG_CONFIG_HOME="$HOME/.config" XDG_DATA_HOME="$HOME/.local/share" XDG_STATE_HOME="$HOME/.local/state"
export OMARCHY_PATH=/usr/share/omarchy OMARCHY_THEME_HEADLESS=1
unset SWAYSOCK DISPLAY WAYLAND_DISPLAY HYPRLAND_INSTANCE_SIGNATURE OMARCHY_THEME_SKIP_BACKGROUND
export DBUS_SESSION_BUS_ADDRESS="unix:path=$work/unused" DBUS_SYSTEM_BUS_ADDRESS="unix:path=$work/unused"
config=$XDG_CONFIG_HOME/omarchy
current=$XDG_STATE_HOME/omarchy/current
theme=$config/themes/spacedock-8bit
mkdir -p "$XDG_RUNTIME_DIR" "$theme/.git" "$current" "$config/branding"
cp -R colors.toml shell.toml keyboard.rgb preview.png backgrounds extras "$theme/"
omarchy theme set "Spacedock 8bit"
[[ $(omarchy theme current) == "Spacedock 8bit" ]]
for file in shell.toml keyboard.rgb colors.toml preview.png; do
  cmp "$file" "$current/theme/$file"
done
test ! -e "$config/hooks/theme-set.d"
test ! -e "$config/branding/screensaver.txt"
test ! -e "$config/branding/about.txt"
grep -Fxq 'regular6=65f5d4' "$current/theme/foot.ini"
grep -Fq 'rgba(65f5d4ff)' "$current/theme/hyprland.lua"
omarchy-theme-switcher --print-rows > "$work/rows"
cover="$XDG_CACHE_HOME/omarchy/theme-selector/previews/spacedock-8bit.png"
grep -Fq "$cover" "$work/rows"
[[ $cover -ef "$theme/preview.png" ]]
echo "Verified the picker, shell, Foot, Hyprland and inactive extras"

# The still-image inspector tries to open each top-level file in ImageMagick.
# Give it the four PNGs and decode the video separately with FFmpeg below.
mkdir -p "$work/stills/backgrounds"
cp colors.toml shell.toml "$work/stills/"
cp backgrounds/*.png "$work/stills/backgrounds/"
omarchy agent look theme "$work/stills" --out "$PWD/build/desktop.png"
python3 - <<'PY'
import pathlib, re, struct, subprocess, tomllib
def load(path):
    return tomllib.loads(pathlib.Path(path).read_text())
def light(hex_color):
    def channel(c):
        c /= 255
        return c / 12.92 if c <= .04045 else ((c + .055) / 1.055)**2.4
    r, g, b = map(channel, bytes.fromhex(hex_color[1:]))
    return .2126*r + .7152*g + .0722*b
def contrast(name, a, b, minimum=4.5):
    lo, hi = sorted((light(a), light(b)))
    ratio = (hi + .05)/(lo + .05)
    assert ratio >= minimum, (name, ratio)
    return ratio
colors = dict(line.split('\t',1) for line in subprocess.check_output(
    ['omarchy-theme-color','--file','colors.toml','--all'], text=True).splitlines())
assert load('colors.toml').items() <= colors.items()
text = contrast('text', colors['foreground'], colors['background'], 7)
selection = contrast('selection', colors['selection_foreground'], colors['selection_background'])
print(f'Text {text:.2f}:1, selection {selection:.2f}:1')
for key in 'muted accent red green yellow blue magenta cyan orange brown dark_foreground'.split():
    contrast(key, colors[key], colors['background'])
for name, section in load('shell.toml').items():
    if 'background' in section:
        contrast(name, section['text'], section['background'], 7)
    if 'selected-background' in section:
        contrast(name, section['selected-text'], section['selected-background'], 7)
        contrast(name, section["selected-text"], section["background"], 7)

manifest = pathlib.Path('artwork/sizes.txt').read_text().splitlines()
gallery = pathlib.Path('docs/index.html').read_text()
buttons = re.findall(r'<button data-sizes="([^"]+)"[^>]*>([\d:]+)</button>', gallery)
assert manifest == [ratio + ' ' + sizes for sizes, ratio in buttons]
names = ['1-relay.png','2-liftoff.png','3-horizon.png','4-eva.png']
assert re.findall(r'<button [^>]+><img src="([^"]+)"', gallery) == names
assert all((pathlib.Path('docs') / name).is_file() for name in names)
files = set()
for line in manifest:
    for size in line.split()[1:]:
        directory = pathlib.Path('backgrounds' if size == '7680x2160' else 'editions/' + size)
        width, height = map(int, size.split('x'))
        for name, count in zip(names, (24, 24, 2, 11)):
            path = directory / name
            assert path not in files, path
            files.add(path)
            # Check dimensions, bit depth, indexed color type and actual palette.
            with path.open('rb') as image:
                header = image.read(33)
                assert header[:8] == b'\x89PNG\r\n\x1a\n', path
                assert struct.unpack_from('>IIBB', header, 16) == (width, height, 8, 3), path
                while True:
                    length, chunk = struct.unpack('>I4s', image.read(8))
                    if chunk == b'PLTE':
                        assert length == 3 * count, path
                        break
                    assert chunk != b'IDAT', path
                    image.seek(length + 4, 1)
assert files == set(pathlib.Path('editions').glob('*/*.png')) | set(pathlib.Path('backgrounds').glob('*.png'))
print(f'Verified {len(files)} indexed PNGs, their palettes and the gallery size selector')
PY

# The red light sits on the normal through the center of the reflector.
# The two plates are framed independently. The first point also starts the intro.
check_beacon() {
  local x=$2 y=$3 half=$4
  local crop="$((2*half))x$((2*half))+$((x-half))+$((y-half))"
  [[ $(magick "$1" -crop "$crop" +repage -format '%[fx:mean.r-mean.g>0.2]' info:) == 1 ]] ||
    { echo "Relay beacon missing at ($x, $y) in $1" >&2; exit 1; }
}
check_beacon backgrounds/1-relay.png 4359 805 16
check_beacon editions/2160x3840/1-relay.png 986 1950 14
echo 'Verified Relay beacon alignment on the panorama and portrait'

[[ $(magick identify -ping -format %wx%h preview.png) == 1536x864 ]]
for file in backgrounds/*.png backgrounds/5-drift.mp4; do
  if [[ $file == *.png ]]; then
    [[ $(magick identify -ping -format %wx%h "$file") == 7680x2160 ]]
  fi
  [[ $(basename "$(readlink "$current/background")") == "${file##*/}" ]]
  cmp "$file" "$current/background"
  omarchy theme set spacedock-8bit
done
[[ $(readlink -f "$current/background") == "$current/theme/backgrounds/1-relay.png" ]]
echo 'Verified the rotation of the four stills and Drift'

intro=backgrounds/intros/1-relay.mp4
[[ $(omarchy-theme-bg-boot-intro --resolve-only) == "$current/theme/$intro" ]]
[[ -z $(omarchy-theme-bg-boot-intro --resolve-only backgrounds/5-drift.mp4) ]]
check_movie() {
  local video=$1 frames=$2 still=$3 index=$4
  echo "Decoding $video"
  [[ $(ffprobe -v error -show_entries stream=codec_type,width,height,r_frame_rate,nb_frames -of csv=p=0 "$video") == "video,7680,2160,30/1,$frames" ]]
  ffmpeg -y -v error -xerror -i "$video" -vf "select='eq(n,$index)'" -fps_mode passthrough "$work/frame.png"
  ffmpeg -v error -i "$work/frame.png" -i "$still" -lavfi \
    "[0:v]scale=1920:540:flags=area,format=yuv444p[a];[1:v]scale=1920:540:flags=area,format=yuv444p[b];[a][b]ssim=stats_file=-" \
    -f null - | awk '{print; split($5,v,":"); if (v[2]+0 < 0.99) exit 1} END {if(!NR) exit 1}'
}
for file in backgrounds/*.png; do
  stem=${file##*/}
  intro=backgrounds/intros/${stem%.png}.mp4
  [[ $(omarchy-theme-bg-boot-intro --resolve-only "$file") == "$PWD/$intro" ]]
  check_movie "$intro" 72 "$file" 71
done
check_movie backgrounds/5-drift.mp4 360 backgrounds/4-eva.png 0

# The jump from 359 to 0 should be about as large as one normal frame step.
ffmpeg -v error -xerror -i backgrounds/5-drift.mp4 -vf \
  "select='eq(n,0)+eq(n,1)+eq(n,358)+eq(n,359)',scale=1920:540:flags=area,format=gray" \
  -fps_mode passthrough -f rawvideo "$work/seam.gray"
python3 - "$work/seam.gray" <<'PY'
import pathlib, sys
data = pathlib.Path(sys.argv[1]).read_bytes()
size = 1920 * 540
assert len(data) == 4 * size
first, second, before, last = (data[i:i+size] for i in range(0, len(data), size))
def distance(a, b):
    return sum(abs(x-y) for x, y in zip(a, b)) / size
step = (distance(first, second) + distance(before, last)) / 2
seam = distance(last, first)
assert step > 0 and .75 * step < seam < 1.25 * step, (seam, step)
print(f'Drift mean luma change at wrap {seam:.3f}, adjacent steps {step:.3f}')
PY

# Route the preview command to the native renderer with no Wayland surface.
mkdir "$work/bin"
cat > "$work/bin/omarchy-launch-screensaver" <<'STUB'
#!/usr/bin/env bash
exec /usr/lib/omarchy-screensaver/omarchy-screensaver --headless --frames 200 --seed 19 "$@"
STUB
chmod +x "$work/bin/omarchy-launch-screensaver"
export PATH="$work/bin:$PATH"
run() { "$theme/extras/install" "$@"; }
reject() { if run "$@" >"$work/rejection" 2>&1; then echo "Unexpected success: $*" >&2; exit 1; fi; }
switch() { echo "$1" > "$current/theme.name"; omarchy-hook theme-set "$1"; }
cat > "$work/bin/omarchy-shell" <<'STUB'
#!/usr/bin/env bash
[[ $1 == lock ]] || exit 1
case "$2" in
  design) echo "${DESIGN:-classic}" ;;
  rescanDesigns|previewUnlock) echo ok ;;
  previewDesign) [[ $3 == my-spacedock-8bit ]] && echo ok ;;
  designs) echo '[{"id":"my-spacedock-8bit"}]' ;;
  *) exit 1 ;;
esac
STUB
chmod +x "$work/bin/omarchy-shell"
plugin=$config/plugins/io.github.sirjul1337.lock-explorer
design=$config/lock-designs/Spacedock-8bit.qml
clip=$config/lock-videos/spacedock-8bit-4-eva.mp4
reject unlock
mkdir -p "$plugin/designs" "$config/lock-designs"
touch "$plugin/designs/ClipDesign.qml"
echo custom > "$design"
reject unlock
[[ ! -e $clip && $(cat "$design") == custom ]]
rm "$design"
run unlock
run unlock
run preview unlock
cmp "$design" extras/lock/Spacedock-8bit.qml
for original in backgrounds/intros/*.mp4; do
  cmp "$original" "$config/lock-videos/spacedock-8bit-${original##*/}"
done
[[ ! -e $config/hooks/theme-set.d ]]
DESIGN=my-spacedock-8bit reject remove unlock
echo changed > "$clip"
reject remove unlock
reject unlock
cp backgrounds/intros/4-eva.mp4 "$clip"
run remove unlock
[[ ! -e $clip && ! -e $design ]]
echo 'Verified independent Lock Explorer install, preview and safe removal'
for name in eva orbit spacedock; do
  (( $(wc -L < "extras/branding/$name.txt") <= 80 && $(wc -l < "extras/branding/$name.txt") <= 24 ))
  run preview "$name" | grep 'frames=200'
done
(
  source omarchy-branding-about-animation
  sheen_build extras/branding/about.txt 3 3 "${ESC}[32m" 43
  (( SHEEN_ROWS <= 26 && ${#SHEEN_FRAMES[@]} > 1 ))
)
about=$config/branding/about.txt
saver=$config/branding/screensaver.txt
before=$config/hooks/theme-set.d/00-spacedock-8bit-branding
after=$config/hooks/theme-set.d/zz-spacedock-8bit-branding
reject screensaver bogus
reject remove typo
ln -s "$work/unrelated" "$saver"
reject all
[[ -L $saver && ! -e $work/unrelated ]]
rm "$saver"
echo original > "$about"
run all
run all
cmp "$about" extras/branding/about.txt
cmp "$saver" extras/branding/eva.txt
run screensaver orbit
cmp "$saver" extras/branding/orbit.txt
switch other
[[ $(cat "$about") == original && ! -e $saver ]]
echo outside > "$saver"
run screensaver spacedock
[[ $(cat "$saver") == outside ]]
switch spacedock-8bit
cmp "$saver" extras/branding/spacedock.txt
run remove about
[[ $(cat "$about") == original && -x $after ]]
echo edited > "$saver"
reject remove
[[ $(cat "$saver") == edited ]]
cp extras/branding/spacedock.txt "$saver"
run remove
[[ $(cat "$saver") == outside && ! -e $before && ! -e $after ]]
run remove
echo 'Verified previews, branding, rollback and edit protection'

# Optional interoperability check with trusted copies of both sibling themes.
if [[ -n ${SPACEDOCK_DARK_DIR:-} && -n ${SPACEDOCK_LIGHT_DIR:-} ]]; then
  for source in "$SPACEDOCK_DARK_DIR" "$SPACEDOCK_LIGHT_DIR"; do
    "$source/extras/install" about
    "$source/extras/install" screensaver orbital
  done
  run all
  for edition in dark 8bit light 8bit dark light 8bit; do
    switch "spacedock-$edition"
    case $edition in
      dark) source=$SPACEDOCK_DARK_DIR; art=orbital ;;
      light) source=$SPACEDOCK_LIGHT_DIR; art=orbital ;;
      8bit) source=$PWD; art=eva ;;
    esac
    cmp "$saver" "$source/extras/branding/$art.txt"
    cmp "$about" "$source/extras/branding/about.txt"
  done
  switch other
  [[ $(cat "$saver") == outside && $(cat "$about") == original ]]
  echo 'Verified switches between Dark, Light and 8bit'
fi
