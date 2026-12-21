**PKMigrate**: Generation 3 → Generation 4 Pokémon Migration for Nintendo 3DS

**PKMigrate** is a native Nintendo 3DS homebrew application that brings the original Pal Park migration experience to the 3DS. It migrates six Pokémon from Generation 3 Game Boy Advance saves directly into Generation 4 Nintendo DS saves, recreating the transition between generations through an interface inspired by the original Pokémon games. Rather than simply transferring Pokémon data, PKMigrate aims to preserve the experience of migration itself: from selecting your Pokémon to visiting Pal Park and catching them in their new generation.

**✨Features**

I. Custom Dual-Screen UI
- Top and bottom screen layouts with coordinated backgrounds, interface elements, colors, and visual styling
- Immersive Character Dialogue: Features Prof. PJ as the application's guide, introducing the migration process through character-driven dialogue rather than relying on conventional menus and technical instructions.
- Interactive Dialogue Progression: Dialogue advances through dedicated user input, accompanied by custom sound effects and carefully timed transitions.
- Smooth Screen Transitions: Coordinated fade-in and fade-out animations create continuity between the startup sequence, Laboratory introduction, and subsequent application screens.
- Native Nintendo 3DS Typography: Uses the console's built-in shared system menu font to render interface text and dialogue directly through the native 3DS graphics environment.

II. Complete Gen 3 → Gen 4 Migration Pipeline
- Scans exclusively within sdmc:/roms for compatible .sav and .srm files.
- Supports Generation 3 GBA and Generation 4 NDS save files.
- Converts six selected Generation 3 Pokémon (PK3) into encrypted, 236-byte Generation 4 Party Pokémon structures (EK4).
- Checks Pal Park capacity before allowing migration.
- Rejects migration when six Pokémon are already waiting in Pal Park.
- Permanently removes migrated Pokémon from the Generation 3 source save.
- Writes modified saves directly to their original locations.
- Preserves original save filenames and file extensions.
- Migration behavior: Always Move. Pokémon are permanently transferred rather than duplicated. No backup copies are created.

**🎨 Artwork & Asset Organization**
- PKMigrate uses custom artwork, sprites, textures, and audio designed specifically for the Nintendo 3DS.
- Some assets were straightly downloaded from the Pokémon's official existing artworks/designs/sfx. 

**⚠️ Important Migration Notice**

PKMigrate performs permanent save modifications.
When a migration is executed:
- The selected six Pokémon are converted from PK3 to EK4.
- The Generation 3 source save is modified to remove the migrated Pokémon.
- The Generation 4 destination save is modified to receive the migrated Pokémon.
- Both save files are overwritten in their original locations.
  
PKMigrate's configured behavior does not create backup copies. Always keep independent backups of your original save files before using the migration feature.

**🎯 Project Philosophy**

PKMigrate is a passion project dedicated to recreating and preserving a small part of the original Pokémon experience.
It is not intended to replace existing Pokémon save management utilities. Instead, it provides a dedicated migration experience inspired by the original Generation 3 to Generation 4 transition.
The goal is simple: make migrating Pokémon feel like an actual journey between generations again.

**Future Plans**
1. Include support for DS Physical Cartridges
2. Include save file detection for Virtual Console Injected GBA Games
3. Explore the Dongle-method for Pokemon D/P/Pt
4. Gen 4 --> 5 Transfer.

© 2026 | patplaysgames
