![Omarchy · Spacedock 8bit · A pixel rocket lifts off under a crescent moon](preview.png)

**Spacedock 8bit** is an experimental dark theme for Omarchy. The gas giant
from [Horizon](https://github.com/priard/omarchy-spacedock-dark-theme)
hangs over the radio dishes from Liftoff. A signal leaves the big dish and
turns the sky from mint to apricot.

Open the [local gallery](docs/index.html) in a browser to choose from four
scenes and 20 display sizes. Press **1:1** and drag to inspect the pixels.
Escape fits the entire scene. Use the arrow keys to switch wallpapers and
**Save PNG** to keep the selected size. The gallery works offline and
includes [Drift](docs/drift.mp4) and [all four unlocks](docs/unlock.mp4).

[![A terminal and editor framing Relay on an ultrawide display](docs/desktop.webp)](docs/desktop.webp)

## Install

The finished files are included. From the project root, copy them into a
new directory. The command stops if the destination already exists.

```sh
scenes=backgrounds   # or editions/3440x1440, for example
dest="$HOME/.config/omarchy/themes/spacedock-8bit"
mkdir -p "$HOME/.config/omarchy/themes" &&
  mkdir "$dest" &&
  cp -R colors.toml shell.toml keyboard.rgb preview.png extras "$dest/" &&
  cp -R "$scenes" "$dest/backgrounds"
```

Choose **Spacedock 8bit** in the picker or run `omarchy theme set spacedock-8bit`.
Use `omarchy theme bg next` to cycle through the four stills and the Drift
loop in the default set. Dark, Light
and 8bit have separate theme directories. No plugin or custom font is required.

## Choose a display

Each folder contains the same four scenes rendered for the physical pixel
dimensions of the panel. For a 7680 × 2160 display at 150% scaling, use
7680 × 2160. Only the default set includes the intros and animated wallpaper.
The other folders have four stills each.

| Screen family | PNG sets |
| --- | --- |
| 32:9 | [7680 × 2160](backgrounds) · [5120 × 1440](editions/5120x1440) · [3840 × 1080](editions/3840x1080) |
| 21:9 class | [5120 × 2160](editions/5120x2160) · [3440 × 1440](editions/3440x1440) · [2560 × 1080](editions/2560x1080) |
| 16:9 | [7680 × 4320](editions/7680x4320) · [5120 × 2880](editions/5120x2880) · [3840 × 2160](editions/3840x2160) · [2560 × 1440](editions/2560x1440) · [1920 × 1080](editions/1920x1080) |
| 16:10 | [3840 × 2400](editions/3840x2400) · [2880 × 1800](editions/2880x1800) · [2560 × 1600](editions/2560x1600) · [1920 × 1200](editions/1920x1200) |
| 3:2 | [3000 × 2000](editions/3000x2000) |
| 4:3 | [2560 × 1920](editions/2560x1920) |
| 9:16 | [2160 × 3840](editions/2160x3840) · [1440 × 2560](editions/1440x2560) · [1080 × 1920](editions/1080x1920) |

To set one image directly from the checkout, keep the file in place and run

```sh
omarchy theme bg set "$PWD/editions/3440x1440/1-relay.png"
```

## Four transmissions

The renderer composes each frame before applying the palette. The panoramas
extend across the mesas. Narrow screens bring the subject closer to the
center. Separate vertical illustrations stack the planet and dish, or
stretch the rocket plume toward the launchpad.

[![Relay · A radio telescope under a ringed planet](docs/1-relay.png)](backgrounds/1-relay.png)

**01 · Relay.** A 24-color palette and a 4 × 4 Bayer matrix applied at
the output resolution. With background intros and Hyprland animations enabled, the dish
sends a [2.4-second pulse](backgrounds/intros/1-relay.mp4) across the sky.
The silent 7680 × 2160 HEVC clip ends on the still. The theme leaves the
global intro setting alone.

[![Liftoff · A rocket over the mesas](docs/2-liftoff.png)](backgrounds/2-liftoff.png)

**02 · Liftoff.** The same palette at sunset. A separate horizon painting
adds the distant tracking station on the left of the widest screens.

[![Horizon · A two-color gas giant and its moons](docs/3-horizon.png)](backgrounds/3-horizon.png)

**03 · Horizon.** Two inks, midnight and mint. The original 7680 × 2160
Spacedock Dark image supplies the fine orbital lines. The plane of the
rings rotates for vertical screens.

[![EVA · An astronaut reaching for a star](docs/4-eva.png)](backgrounds/4-eva.png)

**04 · EVA.** An [853 × 154 character grid](artwork/eva.txt) on the widest
panorama, with trailing whitespace trimmed. The renderer fits a 5 × 7 or
7 × 11 dot font to each screen in 11 colors. Run `cat extras/branding/eva.txt`
to see the 80-column version.

## Motion

The default set has four silent 2.4-second arrivals. Omarchy starts the
matching clip when you enter the desktop session with that still selected.
The final eight frames hold the wallpaper pose while playback ends. The
password prompt before the session starts keeps Omarchy's own behavior.

| Still | Login and unlock clip |
| --- | --- |
| Relay | [The dish sends a wave of color across the sky](backgrounds/intros/1-relay.mp4) |
| Liftoff | [The rocket lifts off between two signal towers](backgrounds/intros/2-liftoff.mp4) |
| Horizon | [Light crosses the rings and the planet turns mint](backgrounds/intros/3-horizon.mp4) |
| EVA | [A mint silhouette drifts into place as the visor lights up](backgrounds/intros/4-eva.mp4) |

With Spacedock 8bit active, choose the astronaut and enable background
intros if needed. The intro setting applies to every theme. Hyprland
animations also need to be on.

```sh
omarchy theme bg set ~/.local/state/omarchy/current/theme/backgrounds/4-eva.png
omarchy theme bg intro enable
```

For continuous movement, choose [Drift](backgrounds/5-drift.mp4). The
individual ASCII glyphs stay upright as the suit rolls. A wave travels
down the tether and two meteors cross the field during the 12-second loop.

```sh
omarchy theme bg set ~/.local/state/omarchy/current/theme/backgrounds/5-drift.mp4
```

All five runtime videos are silent 7680 × 2160 HEVC at 30 fps. For
systems with limited video decoding capacity, keep a PNG selected and
disable intros with `omarchy theme bg intro disable`.

### Lock Explorer

[![EVA waiting on the lock screen](docs/locked.webp)](docs/unlock.mp4)

The optional [Spacedock 8bit design](extras/lock/Spacedock-8bit.qml) uses
[Lock Explorer](https://github.com/SirJul1337/omarchy-lock-explorer)'s
built-in clip player and authentication UI. It needs the enabled plugin
and Qt Multimedia with its FFmpeg backend. Tested with Lock Explorer 2.1.0.
Use the complete default set. In a running session, add the design and
preview it without locking the computer.

```sh
cd ~/.config/omarchy/themes/spacedock-8bit/extras
./install unlock
./install preview unlock
```

To select it, choose **Spacedock 8bit** in Lock Explorer or run
`omarchy-shell lock setDesign my-spacedock-8bit`. For a per-theme choice,
enable **Design follows the theme** first and select the design while
Spacedock 8bit is active. The installer leaves your current choice alone.

The first frame holds while locked. After authentication the plugin plays
the clip for the wallpaper filename, independently of the login intro
toggle. Relay is the fallback. With Drift selected, EVA plays and the
desktop resumes the loop. Other crops or wallpapers can show a framing
change at handoff. Leave **Reduce motion** off for playback and **Unlock
video ends as your wallpaper** off to keep your selected background.

To uninstall, pick another design first and run `./install remove unlock`
from the extras directory. The installer checks for edits before replacing
or removing the QML file and the four copies in `~/.config/omarchy/lock-videos/`.

## Desktop colors

![Neovim in Foot using Spacedock 8bit on Liftoff](docs/editor.webp)

The desktop previews use a staged session running Neovim with Aether in
Foot and the optional [Spacedock dock](https://github.com/priard/spacedock).
The unlock preview pairs captures of the plugin's idle design with the
actual clips and final stills. No password is entered in the preview.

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
or `./install remove screensaver`. The unqualified remove command also
removes the optional lock design if installed.

## Rebuild and test

The [illustration notes](artwork/illustrations.md) describe the source art
and enlarged plates. [Framing](artwork/scenes.h), [color conversion](artwork/convert.cpp)
and [motion](artwork/motion.cpp)
run locally. Use a C++20 compiler with OpenMP, pkg-config, Qt 6 Gui with
WebP support and FFmpeg with libx265 for motion. Run from the repository root.

```sh
artwork/render.sh                 # runtime assets, or pass stills, intro, loop or editions
artwork/motion.sh check           # verify endpoint pixels and write sample frames
artwork/render.sh size 3200x1800  # one extra set in build/3200x1800/
artwork/check.sh
```

Custom sizes can be 4:3 through 32:9 in landscape or 9:16 in portrait,
with both dimensions from 720 through 8192. The [size list](artwork/sizes.txt)
controls the included sets.

The check uses Omarchy 4.6.3, Qt Multimedia, Python 3.11+, ImageMagick and FFmpeg. It
generates `build/desktop.png`, stages the theme in an isolated home, checks
all 80 PNG sizes and palettes, the gallery choices, contrast and picker
artwork, cycles five backgrounds, decodes the clips, compares each arrival
to its still and exercises installation and removal of the extras using
a simulated Lock Explorer command interface. To test switching between editions, set
`SPACEDOCK_DARK_DIR` and `SPACEDOCK_LIGHT_DIR` to trusted local checkouts
before running the check.
