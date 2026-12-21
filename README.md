**PKMigrate**

Generation 3 → Generation 4 Pokémon Migration for Nintendo 3DS

**PKMigrate** is a native Nintendo 3DS homebrew application that brings the original Pal Park migration experience to the 3DS.

It migrates six Pokémon from Generation 3 Game Boy Advance saves directly into Generation 4 Nintendo DS saves, recreating the transition between generations through an interface inspired by the original Pokémon games.

Rather than simply transferring Pokémon data, PKMigrate aims to preserve the experience of migration itself: from selecting your Pokémon to visiting Pal Park and catching them in their new generation.

**Features**

1. Custom Dual-Screen Startup Experience
2. Custom Nintendo 3DS startup title screen with a Bank-inspired green checkered background.
3. Floating Pokémon Bank-style pixel boxes and an animated PKMigrate logo.

Matching bottom-screen design featuring a centered, glossy PRESS START button.

Interactive button animation with shrink-and-rebound feedback.

Dedicated button sound effect played through ndsp.

Smooth dual-screen fade transitions into Prof. PJ's Laboratory.

Custom Laboratory introduction with looping background music.

🔤 Native Nintendo 3DS System Font

Uses the console's built-in shared system menu font.

Loads the official system font through C2D_FontLoadSystem and cfg:u.

Renders application UI and dialogue natively without requiring a bundled font file.

🔄 Complete Gen 3 → Gen 4 Migration Pipeline

Scans exclusively within sdmc:/roms for compatible .sav and .srm files.

Supports Generation 3 GBA and Generation 4 NDS save files.

Converts six selected Generation 3 Pokémon (PK3) into encrypted, 236-byte Generation 4 Party Pokémon structures (EK4).

Checks Pal Park capacity before allowing migration.

Rejects migration when six Pokémon are already waiting in Pal Park (Script 12B).

Permanently removes migrated Pokémon from the Generation 3 source save.

Writes modified saves directly to their original locations.

Preserves original save filenames and file extensions.

Migration behavior: Always Move. Pokémon are permanently transferred rather than duplicated. No backup copies are created.

🛠️ Automated Build System

GitHub Actions workflow located at .github/workflows/build-3ds.yml.

Automatically compiles both PKMigrate.3dsx and PKMigrate.cia.

Supports automated builds on pushes, pull requests, and release tags.

🎨 Artwork & Asset Organization

PKMigrate uses custom artwork, sprites, textures, and audio designed specifically for the Nintendo 3DS.
