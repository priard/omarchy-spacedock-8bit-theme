[![Spacedock 8bit for Omarchy. A rocket rises through apricot clouds under a crescent moon.](docs/cover.png)](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/download/v0.3.1/spacedock-8bit-film.mp4)

**Spacedock 8bit** is an experimental dark Omarchy theme built around pixel art, ordered dithering and ASCII. A radio dish lights up the sky, a rocket leaves its launchpad and an astronaut reaches for a star. Each scene comes to rest on your wallpaper. For a desktop that keeps moving, choose **Drift**.

[Install](#install) · [Wallpapers](#wallpapers) · [20 screen sizes](#screen-sizes) · [Motion](#motion) · [Lock Explorer](#lock-explorer) · [Desktop](#desktop) · [Screensavers](#screensavers-and-about) · [Release](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/tag/v0.3.1)

[![Neovim and Foot framing the radio telescope on a 32:9 desktop](docs/desktop.webp)](docs/desktop.webp)

[Download the 30-second film with music](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/download/v0.3.1/spacedock-8bit-film.mp4) · [Cover PNG](docs/cover.png)

## Install

Tested on Omarchy 4.6.3. Run this in a terminal to install and apply the theme. Back up any changes in `~/.config/omarchy/themes/spacedock-8bit/` first. Omarchy replaces that directory on reinstall.

```sh
omarchy theme install https://github.com/priard/omarchy-spacedock-8bit-theme.git
```

Press **Ctrl + Shift + Super + Space** to find **Spacedock 8bit** in the theme picker. Run `omarchy theme bg next` to cycle through four stills and the animated wallpaper. [Spacedock Dark](https://github.com/priard/omarchy-spacedock-dark-theme), Light and 8bit have separate theme directories.

The full installation includes the desktop and terminal colors, shell styling, keyboard lighting, wallpapers and login clips. **Lock Explorer, the dock, screensavers and the About logo are optional** and installed separately below. No build tools or custom fonts are needed.

<details>
<summary>Install the smaller runtime archive without switching your desktop</summary>

Download the [theme archive](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/download/v0.3.1/spacedock-8bit-0.3.1.tar.gz) and [SHA-256 checksum](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/download/v0.3.1/spacedock-8bit-0.3.1.tar.gz.sha256). The archive includes the default panoramas, all five silent videos and optional extras. The full gallery, alternate sizes and illustration sources live in the Git repository.

From the download directory, run the following. It stops if the destination exists.

```sh
dest="$HOME/.config/omarchy/themes/spacedock-8bit"
sha256sum -c spacedock-8bit-0.3.1.tar.gz.sha256 &&
  mkdir -p "$HOME/.config/omarchy/themes" &&
  mkdir "$dest" &&
  tar -xzf spacedock-8bit-0.3.1.tar.gz --strip-components=1 -C "$dest"
```

When ready, select the theme in the picker or run `omarchy theme set spacedock-8bit`.

</details>

## Wallpapers

Click a panorama to open the full **7680 × 2160** PNG. Every version is rendered on its own pixel grid, with an indexed palette and a composition chosen for that screen.

### 01 · Relay

[![Radio dishes on a violet ridge facing a ringed planet](docs/1-relay.png)](backgrounds/1-relay.png)

A 24-color sky over the listening station. The 4 × 4 Bayer pattern runs at the display resolution, keeping thin metal struts and tiny red beacons visible. [Preview the unlock](docs/unlock-relay.webp) · [Full color pulse](backgrounds/intros/1-relay.mp4)

### 02 · Liftoff

[![A red rocket over a launchpad in a canyon at sunset](docs/2-liftoff.png)](backgrounds/2-liftoff.png)

Watch for a second tracking station on the far left of the widest version. The portrait edition puts a longer plume between the rocket and the launchpad. [Play the launch](backgrounds/intros/2-liftoff.mp4).

### 03 · Horizon

[![A mint gas giant with fine orbital rings against midnight blue](docs/3-horizon.png)](backgrounds/3-horizon.png)

Two inks, midnight and mint. A fine dither traces the orbital lines of the original Spacedock Dark planet. The orbital plane rotates for portrait displays. [Play the eclipse](backgrounds/intros/3-horizon.mp4).

### 04 · EVA

[![An astronaut made of ASCII characters reaching for a star](docs/4-eva.png)](backgrounds/4-eva.png)

The widest panorama fits [853 columns and 154 rows](artwork/eva.txt). Two hand-built bitmap alphabets keep the visor, gloves and tether legible at different sizes. [Play the arrival](backgrounds/intros/4-eva.mp4).

## Screen sizes

[**Download all 80 PNGs**](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/download/v0.3.1/spacedock-8bit-wallpapers-0.3.1.tar.gz) · [SHA-256](https://github.com/priard/omarchy-spacedock-8bit-theme/releases/download/v0.3.1/spacedock-8bit-wallpapers-0.3.1.tar.gz.sha256)

**Four scenes × 20 sizes.** Choose the panel's physical resolution. For a 7680 × 2160 display at 150% scaling, use the 7680 × 2160 files. The default 32:9 set includes the motion clips. The other sets contain stills composed for their own aspect ratios.

[![Relay, Liftoff, Horizon and EVA composed for portrait screens](docs/portrait.webp)](editions/2160x3840)

| Screen family | PNG sets |
| --- | --- |
| 32:9 | [7680 × 2160](backgrounds) · [5120 × 1440](editions/5120x1440) · [3840 × 1080](editions/3840x1080) |
| 21:9 class | [5120 × 2160](editions/5120x2160) · [3440 × 1440](editions/3440x1440) · [2560 × 1080](editions/2560x1080) |
| 16:9 | [7680 × 4320](editions/7680x4320) · [5120 × 2880](editions/5120x2880) · [3840 × 2160](editions/3840x2160) · [2560 × 1440](editions/2560x1440) · [1920 × 1080](editions/1920x1080) |
| 16:10 | [3840 × 2400](editions/3840x2400) · [2880 × 1800](editions/2880x1800) · [2560 × 1600](editions/2560x1600) · [1920 × 1200](editions/1920x1200) |
| 3:2 | [3000 × 2000](editions/3000x2000) |
| 4:3 | [2560 × 1920](editions/2560x1920) |
| 9:16 | [2160 × 3840](editions/2160x3840) · [1440 × 2560](editions/1440x2560) · [1080 × 1920](editions/1080x1920) |

After a Git install, open the [offline gallery](docs/index.html) in your browser. Select a size and use **1:1** to inspect details. Drag to pan, press **Escape** to fit the image or use **← / →** to switch scenes. **Save PNG** exports the selected size.

```sh
xdg-open "$HOME/.config/omarchy/themes/spacedock-8bit/docs/index.html"
```

To select one alternate still, keep the file in place and run a command like this one.

```sh
omarchy theme bg set "$HOME/.config/omarchy/themes/spacedock-8bit/editions/3440x1440/1-relay.png"
```

## Motion

### Login to a still

After sign-in, Omarchy plays the selected panorama’s **2.4-second intro** once as the desktop appears. The last eight frames hold the final pose. The pre-session login prompt follows Omarchy's own behavior.

With Spacedock 8bit active, select the EVA still. The second command enables intros for **all themes**. Hyprland animations also need to be on.

```sh
omarchy theme bg set ~/.local/state/omarchy/current/theme/backgrounds/4-eva.png
omarchy theme bg intro enable
```

To replay the arrival over EVA without changing that global setting, run

```sh
owe intro --start first-frame ~/.local/state/omarchy/current/theme/backgrounds/intros/4-eva.mp4
```

### 05 · Drift

[![An ASCII astronaut drifting through space as a wave travels down the tether](docs/spacewalk.webp)](docs/drift.mp4)

Drift loops for **12 seconds**. The glyphs stay upright as the suit rolls. A glint crosses the visor and two meteors pass behind the astronaut. Select it from the wallpaper rotation or run

```sh
omarchy theme bg set ~/.local/state/omarchy/current/theme/backgrounds/5-drift.mp4
```

[Drift preview](docs/drift.mp4) · [Full 7680 × 2160 loop](backgrounds/5-drift.mp4)

All five desktop clips are silent HEVC at 30 fps. For a lighter setup, choose a PNG and use `omarchy theme bg intro disable` to turn off intros globally.

## Lock Explorer

[![The clock and password field fade as the astronaut floats into the exact position of the EVA still](docs/unlock-eva.webp)](docs/unlock.mp4)

**[Watch all four transitions](docs/unlock.mp4)** · [Design source](extras/lock/Spacedock-8bit.qml)

One design follows the selected wallpaper. The [first frame](docs/locked.webp) holds while the screen is locked. After authentication, [Lock Explorer](https://github.com/SirJul1337/omarchy-lock-explorer) fades out its clock and password field, plays the matching clip and hands the screen back to the desktop. Authentication stays with the plugin. The login intro setting is independent.

<details>
<summary>First time using Lock Explorer?</summary>

Lock Explorer takes over screen locking from Omarchy. Review the plugin before enabling it. For a fresh install with its video backend, use

```sh
omarchy pkg add qt6-multimedia qt6-multimedia-ffmpeg
omarchy plugin add https://github.com/SirJul1337/omarchy-lock-explorer.git --enable
```

If already installed but disabled, run `omarchy plugin enable io.github.sirjul1337.lock-explorer`. If you added Qt Multimedia while the plugin was running, restart the shell once with `omarchy restart shell`. Tested with Lock Explorer 2.1.0.

</details>

**1. Install and preview.** With the plugin running, add the design. This leaves the current selection in place. The preview does not lock the session.

```sh
cd ~/.config/omarchy/themes/spacedock-8bit/extras
./install unlock
./install preview unlock
```

**2. Select the design.** Choose **Spacedock 8bit** in Lock Explorer or use the command below. For a per-theme choice, first enable **Design follows the theme** and switch to Spacedock 8bit.

```sh
omarchy-shell lock setDesign my-spacedock-8bit
```

**3. Match the final frame.** Select one of the four default PNGs. For normal playback, leave **Reduce motion** off and **Clip speed** at 1×. Keep **Unlock video ends as your wallpaper** off to preserve your selected PNG.

| Desktop background | After authentication |
| --- | --- |
| Relay | The radio pulse restores the sunset colors. |
| Liftoff | The rocket climbs into position beneath the crescent. |
| Horizon | The shadow moves away from the rings. |
| EVA | The astronaut floats into the still frame. |
| Drift | The EVA clip plays, then the desktop resumes the loop. |

The preview combines captures of the idle design, the four actual clips and the final stills. No password is entered in the preview.

The design matches filenames. Other wallpapers fall back to Relay. With alternate crops the framing may change at handoff. The installer copies the design and four clips into the user's `lock-designs` and `lock-videos` directories.

## Desktop

[![Neovim in Foot, with the rocket on the right and a dock across the bottom](docs/editor.webp)](docs/editor.webp)

Pale text on [ink blue](colors.toml) gives **15.38:1** contrast. The violet terminal selection gives **9.57:1**. The [shell](shell.toml) has a mint focus border and orange notifications. The [keyboard](keyboard.rgb) follows the rocket flame on supported hardware.

The screenshots use a staged session with Neovim, Aether, Foot and the optional [Spacedock dock](https://github.com/priard/spacedock). To add the dock separately, run

```sh
omarchy plugin add https://github.com/priard/spacedock.git --enable
```

## Screensavers and About

![The EVA astronaut, Orbit planet and Spacedock lettering rendered by Omarchy's screensaver](docs/screensavers.png)

Run a preview before installing. Press **Escape** to close it. The previews pair each drawing with one effect. Omarchy chooses the effect at idle time.

```sh
cd ~/.config/omarchy/themes/spacedock-8bit/extras
./install preview eva
```

| Component | Command from the extras folder |
| --- | --- |
| [EVA](extras/branding/eva.txt) · astronaut | `./install screensaver eva` |
| [Orbit](extras/branding/orbit.txt) · ringed planet | `./install screensaver orbit` |
| [Spacedock](extras/branding/spacedock.txt) · wordmark | `./install screensaver spacedock` |
| [About](extras/branding/about.txt) · ASCII rocket | `./install about` |
| EVA screensaver and About together | `./install all` |
| Check installed components | `./install status` |

Open About with `omarchy launch about`. The screensaver and About logo follow the active theme. The [hooks](extras/branding-hook) save and restore previous files when switching themes, including Spacedock Dark and Light. State lives under `~/.local/state/omarchy/spacedock-8bit/`. The installer preserves hand edits and reports conflicts. The lock design has its own install command.

## Update or remove

With the Git-installed theme active, update it while keeping your current wallpaper.

```sh
git -C ~/.config/omarchy/themes/spacedock-8bit pull --ff-only &&
  omarchy theme refresh
```

Repeat the install command for each optional component you use to refresh its files outside the theme directory.

To remove one component, run `./install remove unlock`, `./install remove about` or `./install remove screensaver` in the extras directory. Select a different lock design **before** removing the Spacedock 8bit lock screen.

To remove the theme and all its extras, switch to another theme, then run

```sh
~/.config/omarchy/themes/spacedock-8bit/extras/install remove &&
  omarchy theme remove spacedock-8bit
```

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
