# PKMigrate — Nintendo 3DS Homebrew (`.3dsx` & `.cia`)

**PKMigrate** is a native **Nintendo 3DS** homebrew application powered by `libctru` + `citro2d` + `RomFS` that migrates 6 Generation 3 GBA Pokémon directly into Generation 4 Pal Park Catching Show saves.

## Features
- **3DS Startup Title Screen:** Packs custom `gfx/` artwork via `tex3ds` into `romfs:/gfx/startup.t3x` with a quick dual-screen boot fade-in, Bank-style green checkered backdrop with floating Pokémon Bank pixel boxes and sliding `PKMigrate` logo, matching green checkered Bank-style bottom screen with a centered glossy shining `PRESS START` button (shrink-and-rebound click feedback + `ndsp` click SFX `romfs:/sfx/press_start.wav`), and a smooth fade-out into Prof. PJ's Library Lab intro (`romfs:/gfx/lab_intro.t3x` + looping `romfs:/bgm/lab_intro.wav`).
- **Official 3DS Shared System Font:** Renders all UI and dialogue text natively using the console's built-in system menu font (`C2D_FontLoadSystem` via `cfg:u`).
- **Full Gen 3 → Gen 4 Permanent Move Pipeline:** Scans strictly inside `sdmc:/roms` for `.sav` and `.srm` files (both GBA and NDS), converts 6 PK3s to encrypted 236-byte Party EK4s, rejects migration if 6 Pokémon are already waiting in Pal Park (Script 12B), permanently removes the 6 migrated Pokémon from the Gen 3 source save (no backup copy), and overwrites both detected saves in place with their exact original filenames and extensions.
- **Automated GitHub Actions CI:** Includes `.github/workflows/build-3ds.yml` to compile `PKMigrate.3dsx` and `PKMigrate.cia` automatically on every push or release tag.

## Bundled Art, Audio & CIA Asset Layout
- `gfx/` — 3DS runtime PNGs (including the HD 800×480 `lab_bg_hd_800x480.png` Laboratory backdrop, `bank_pixel_tile.png`, 212×212 Prof. PJ portraits, and the Pal Park Box Picker UI sprites) + `startup.t3s`, `lab_bg.t3s`, `lab_intro.t3s`, `lab_portraits.t3s`, `box_picker.t3s`, `pokemon_sprites.t3s`, and `boxart.t3s` compiled into `romfs/gfx/*.t3x`.
- `gfx/boxart/` — All 10 Gen 3 & Gen 4 game boxart covers (116×116 PNGs) packed via `gfx/boxart.t3s` into `romfs/gfx/boxart.t3x`.
- `gfx/pokemon/` — All **421** Gen 1–3 Pokémon mini-sprites (40×30 PNGs: National Dex `1.png`–`386.png` plus all Unown, Castform & Deoxys forms), packed via `gfx/pokemon_sprites.t3s` into `romfs/gfx/pokemon_sprites.t3x`.
- `romfs/sfx/` — `press_start.wav`, `dialogue_advance.wav`, `pc_on.wav`, and `pc_off.wav` (48 kHz 16-bit stereo PCM WAV) played via `ndsp`.
- `romfs/bgm/` — `lab_intro.wav` (22.05 kHz 16-bit stereo PCM WAV) looped on Prof. PJ's Laboratory Intro via `ndsp` channel 1.
- `icon.png` & `meta/` — 48×48 3DS HOME Menu / Homebrew Launcher icon (`icon.png`, `meta/icon.png`), 256×128 PKMigrate logo 3D HOME Menu banner (`meta/banner.png`), 3DS-compatible 22.05 kHz stereo PCM16 banner jingle (`meta/banner.wav`), and `PKMigrate.rsf` used by `smdhtool`, `bannertool`, and `makerom` when building `PKMigrate.3dsx` and `PKMigrate.cia`.
- `assets/boxart/` & `assets/masters/` — Full-resolution HD boxart covers, 1600×960 / 3200×960 Laboratory masters, 1024×512 PKMigrate banner master, and UI source artwork for GitHub and future edits.

## Configured 3DS SD Card Paths & Offsets
- **Theme Preset:** Pal Park Classic
- **SD Card ROMs scan root (`.sav` / `.srm` only):** `sdmc:/roms`
- **Gen 3 source behavior:** Always Move (permanent transfer · in-place overwrite · no backup copy)
- **DP Pal Park offset:** `0xBA28` · **Pt:** `0xC7F0` · **HGSS:** `0xB3C0`

## Building `.3dsx` & `.cia` Locally with devkitPro
```bash
sudo dkp-pacman -S 3ds-dev
make        # packs romfs/gfx/*.t3x & outputs PKMigrate.3dsx
make cia    # builds HOME Menu installable PKMigrate.cia (requires bannertool + makerom)
```

© 2026 | patplaysgames
