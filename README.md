![Omarchy · Spacedock 8bit · A pixel rocket lifts off under a crescent moon](preview.png)

**Spacedock 8bit** is an experimental dark theme for Omarchy. The gas giant
from [Horizon](https://github.com/priard/omarchy-spacedock-dark-theme)
hangs over the radio dishes from Liftoff. A signal leaves the big dish and
turns the sky from mint to apricot.

[Open the local gallery](docs/index.html) to try four screen ratios and a
sample terminal. Use the arrow keys to change scenes.

## Install

The finished files are included. From the project root, copy them into a
new directory. The command stops if the destination already exists.

```sh
dest="$HOME/.config/omarchy/themes/spacedock-8bit"
mkdir -p "$HOME/.config/omarchy/themes" &&
  mkdir "$dest" &&
  cp -R colors.toml shell.toml keyboard.rgb preview.png backgrounds extras "$dest/"
```

Choose **Spacedock 8bit** in the picker or run `omarchy theme set spacedock-8bit`.
Use `omarchy theme bg next` to cycle through the four scenes. Dark, Light
and 8bit have separate theme directories. No plugin or custom font is required.

## Four transmissions

Each 7680 × 2160 panorama is an indexed PNG. The middle of the frame holds
the main subject for 21:9, 16:9 and 16:10 center crops.

[![Relay · A radio telescope under a ringed planet](docs/1-relay.png)](backgrounds/1-relay.png)

**01 · Relay.** A 1280 × 360 grid, a 24-color palette and a 4 × 4 Bayer
matrix. With background intros and Hyprland animations enabled, the dish
sends a [2.4-second pulse](backgrounds/intros/1-relay.mp4) across the sky.
The silent 5120 × 1440 HEVC clip ends on the still. The theme leaves the
global intro setting alone.

[![Liftoff · A rocket over the mesas](docs/2-liftoff.png)](backgrounds/2-liftoff.png)

**02 · Liftoff.** The same palette at sunset. Each logical pixel fills a
6 × 6 square on the full panorama.

[![Horizon · A two-color gas giant and its moons](docs/3-horizon.png)](backgrounds/3-horizon.png)

**03 · Horizon.** Two inks, midnight and mint. The dither mixes them at
1920 × 540 to keep the fine orbital lines.

[![EVA · An astronaut reaching for a star](docs/4-eva.png)](backgrounds/4-eva.png)

**04 · EVA.** A [426 × 72 character grid](artwork/eva.txt) rendered with a
5 × 7 dot font and 11 palette entries. Run `cat extras/branding/eva.txt`
to see the 80-column version.

## Desktop colors

[Ink blue](colors.toml) behind pale text gives **15.38:1** contrast.
The terminal selection uses violet with warm white text at **9.57:1**.
The [shell](shell.toml) uses a solid mint frame for focus and a heavier
orange edge on notifications. The [keyboard](keyboard.rgb) follows the
rocket flame on supported hardware. Omarchy builds the application colors.

## Optional ASCII extras

Try a screensaver before installing it. Escape closes the preview.

```sh
cd ~/.config/omarchy/themes/spacedock-8bit/extras
./install preview eva
```

Choose [eva](extras/branding/eva.txt), [orbit](extras/branding/orbit.txt)
or [spacedock](extras/branding/spacedock.txt). The preview pairs each with
one effect. During idle time Omarchy chooses the effect.

```sh
./install screensaver orbit
./install about
./install status
```

The [About rocket](extras/branding/about.txt) and screensaver follow the
active theme. Two [theme-set hooks](extras/branding-hook) save and restore
your files, including on switches to Spacedock Dark and Light. Copies live
under `~/.local/state/omarchy/spacedock-8bit/`. The installer preserves
hand edits and reports a conflict if an active file changed.

Before removing the theme, run `./install remove` from that extras
directory. To remove just one component, use `./install remove about`
or `./install remove screensaver`.

## Rebuild and test

The [illustration notes](artwork/illustrations.md) describe the four local
masters. [The converter](artwork/convert.cpp) handles framing, dithering,
lettering, the ASCII grid and the color reveal. Build with a C++20 compiler,
pkg-config, Qt 6 Gui and FFmpeg with libx265. Run from the repository root.

```sh
artwork/render.sh           # or pass stills or intro
artwork/check.sh
```

The check uses Omarchy 4.6.3, Python 3.11+, ImageMagick and FFmpeg. It
generates `build/desktop.png`, stages the theme in an isolated home, checks
contrast and picker artwork, cycles all four stills, decodes the intro,
compares the last frame to Relay and exercises installation and removal
of the extras. To test switching between editions, set
`SPACEDOCK_DARK_DIR` and `SPACEDOCK_LIGHT_DIR` to trusted local checkouts
before running the check.
