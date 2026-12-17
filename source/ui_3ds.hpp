#pragma once
#include <3ds.h>
#include <citro2d.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// PKMigrate — Native Nintendo 3DS Dual-Screen citro2d UI (3-Stage Flow)
//   STAGE 1 (StartupTitle): RomFS startup.t3x artwork with quick boot fade-in, slide-from-right logo & bopping/shining PRESS START
//   STAGE 2 (LabIntro):     RomFS lab_bg.t3x + lab_intro.t3x + lab_portraits.t3x Library Lab + Prof. PJ portrait + Green Scanlines bottom screen
//   STAGE 3 (BoxPicker):    400x240 Prof. PJ Lab Top + 320x240 Official Pal Park 6x5 Touch Box Picker (RomFS box_picker.t3x)
// Palette preset: Pal Park Classic

constexpr float TOP_W = 400.0f;
constexpr float TOP_H = 240.0f;
constexpr float BOT_W = 320.0f;
constexpr float BOT_H = 240.0f;

// Explicit 0-based sprite indices matching the exact line order of each gfx/*.t3s manifest
// (avoids depending on tex3ds -H generated macro naming across devkitPro versions)
constexpr size_t IDX_STARTUP_TOP_BG      = 0;
constexpr size_t IDX_STARTUP_BOT_BG      = 1;
constexpr size_t IDX_STARTUP_LOGO        = 2;
constexpr size_t IDX_STARTUP_COPYRIGHT   = 3;
constexpr size_t IDX_STARTUP_PRESS_START = 4;
constexpr size_t IDX_STARTUP_BANK_TILE   = 5;
constexpr size_t COUNT_STARTUP_SHEET     = 6;

constexpr size_t IDX_LAB_BG_HD           = 0;

constexpr size_t IDX_LAB_BOT_SCANLINES   = 0;
constexpr size_t IDX_LAB_DIALOGUE_BOX    = 1;
constexpr size_t IDX_LAB_NAME_TAG        = 2;
constexpr size_t IDX_LAB_ADVANCE_ARROWS  = 3;
constexpr size_t IDX_LAB_CHOICE_FRAME    = 4;
constexpr size_t COUNT_LAB_INTRO_SHEET   = 5;

constexpr size_t COUNT_LAB_PORTRAITS     = 12;

constexpr size_t IDX_BOX_BTN_PREV        = 0;
constexpr size_t IDX_BOX_BTN_NEXT        = 1;
constexpr size_t IDX_BOX_SLOT_44         = 2;
constexpr size_t IDX_BOX_SIGNAL_RING     = 3;
constexpr size_t IDX_BOX_CURSOR          = 4;
constexpr size_t IDX_BOX_BTN_MIGRATE     = 5;
constexpr size_t IDX_BOX_BTN_CLEAR       = 6;
constexpr size_t COUNT_BOX_PICKER_SHEET  = 7;

static const u32 CLR_TOP_BG    = C2D_Color32(21, 34, 51, 255);
static const u32 CLR_FRAME     = C2D_Color32(225, 29, 116, 255);
static const u32 CLR_TRAY      = C2D_Color32(246, 220, 140, 255);
static const u32 CLR_INFOBAR   = C2D_Color32(90, 102, 125, 255);
static const u32 CLR_RING_PINK = C2D_Color32(244, 143, 177, 235);
static const u32 CLR_RING_RED  = C2D_Color32(220, 38, 38, 255);
static const u32 CLR_WHITE     = C2D_Color32(255, 255, 255, 255);
static const u32 CLR_SLATE     = C2D_Color32(30, 41, 59, 255);
static const u32 CLR_TEAL      = C2D_Color32(45, 212, 191, 255);
static const u32 CLR_EMERALD   = C2D_Color32(16, 185, 129, 255);

enum class AppStage { StartupTitle, LabIntro, BoxPicker };

struct BoxCellPreview {
    bool occupied = false;
    bool ringed   = false;
    bool blocked  = false;
    bool isShiny  = false;
    bool hasItem  = false;
    uint16_t species = 0;
    uint8_t  level   = 0;
    char nick[12] = "";
};

struct PalParkUI3DS {
    C3D_RenderTarget* topTarget = nullptr;
    C3D_RenderTarget* botTarget = nullptr;
    C2D_SpriteSheet   startupSheet = nullptr;
    C2D_SpriteSheet   labBgSheet = nullptr;
    C2D_SpriteSheet   labSheet = nullptr;
    C2D_SpriteSheet   labPortraitsSheet = nullptr;
    C2D_SpriteSheet   boxPickerSheet = nullptr;
    C2D_SpriteSheet   pokemonSheet = nullptr;
    C2D_SpriteSheet   boxartSheet = nullptr;
    C2D_TextBuf       dialogueBuf = nullptr; // Cleared once per frame in beginFrameText() before C3D_FrameBegin
    C2D_TextBuf       measureBuf = nullptr;  // Dedicated scratch buffer for text width measuring (never drawn)
    C2D_Font          uiFont = nullptr;

    C2D_Sprite sprTopBg{};
    C2D_Sprite sprBotBg{};
    C2D_Sprite sprLogo{};
    C2D_Sprite sprCopyright{};
    C2D_Sprite sprPressStart{};
    C2D_Sprite sprBankTile{};

    // Library Lab Intro sprites (romfs:/gfx/lab_bg.t3x, lab_intro.t3x & lab_portraits.t3x)
    C2D_Sprite sprLabBg{};
    C2D_Sprite sprBotScanlines{};
    C2D_Sprite sprDialogueBox{};
    C2D_Sprite sprNameTag{};
    C2D_Sprite sprChoiceFrame{};
    C2D_Sprite sprProfPoses[12]{}; // All 12 static Prof. PJ expressions (romfs:/gfx/lab_portraits.t3x)

    // Official Pal Park Box Picker UI sprites (romfs:/gfx/box_picker.t3x)
    C2D_Sprite sprBoxPrev{};
    C2D_Sprite sprBoxNext{};
    C2D_Sprite sprBoxSlot{};
    C2D_Sprite sprBoxSignalRing{};
    C2D_Sprite sprBoxCursor{};
    C2D_Sprite sprBoxMigrate{};
    C2D_Sprite sprBoxClear{};

    // Game Picker, Route Confirm, Scanner Loader & Migration Transfer sprites (romfs:/gfx/boxart.t3x)
    C2D_Sprite sprRouteRedArrow{};
    C2D_Sprite sprLoadingPokeball{};
    C2D_Sprite sprPickerArrowLeft{};
    C2D_Sprite sprPickerArrowRight{};
    C2D_Sprite sprPickerBadgeA{};
    C2D_Sprite sprPokeballMedallion{};
    C2D_Sprite sprTransferSuccessBadge{};
    C2D_Sprite sprTransferVanishRing{};

    // Six staged Pokémon shown on Script 13 confirmation & in-place vanish animation (using uploaded pokemon_sprites.t3x)
    u16 stagedPreviewDex[6] = { 384, 282, 330, 376, 350, 373 };
    char stagedPreviewNames[6][16] = { "RAYQUAZA", "GARDEVOIR", "FLYGON", "METAGROSS", "MILOTIC", "SALAMENCE" };

    void setStagedPreview(const u16 dex[6], const char names[6][16]) {
        for (int i = 0; i < 6; ++i) {
            stagedPreviewDex[i] = dex[i];
            std::strncpy(stagedPreviewNames[i], names[i], sizeof(stagedPreviewNames[i]) - 1);
            stagedPreviewNames[i][sizeof(stagedPreviewNames[i]) - 1] = '\0';
        }
    }

    struct WavSfx {
        u8* pcm = nullptr;
        u32 sampleCount = 0;
        u32 sampleRate = 48000;
        u16 channels = 2;
        ndspWaveBuf waveBuf{};

        void load(const char* path) {
            FILE* f = std::fopen(path, "rb");
            if (!f) return;
            u8 hdr[12];
            if (std::fread(hdr, 1, 12, f) != 12) { std::fclose(f); return; }
            u32 dataSize = 0;
            while (true) {
                u8 ch[8];
                if (std::fread(ch, 1, 8, f) != 8) break;
                u32 chunkSize = static_cast<u32>(ch[4]) | (static_cast<u32>(ch[5]) << 8) |
                                (static_cast<u32>(ch[6]) << 16) | (static_cast<u32>(ch[7]) << 24);
                if (ch[0] == 'f' && ch[1] == 'm' && ch[2] == 't' && ch[3] == ' ' && chunkSize >= 16) {
                    u8 fmt[16];
                    if (std::fread(fmt, 1, 16, f) == 16) {
                        channels = static_cast<u16>(fmt[2] | (fmt[3] << 8));
                        sampleRate = static_cast<u32>(fmt[4]) | (static_cast<u32>(fmt[5]) << 8) |
                                     (static_cast<u32>(fmt[6]) << 16) | (static_cast<u32>(fmt[7]) << 24);
                    }
                    if (chunkSize > 16) std::fseek(f, static_cast<long>((chunkSize - 16) + (chunkSize & 1)), SEEK_CUR);
                } else if (ch[0] == 'd' && ch[1] == 'a' && ch[2] == 't' && ch[3] == 'a') {
                    dataSize = chunkSize;
                    break;
                } else {
                    std::fseek(f, static_cast<long>(chunkSize + (chunkSize & 1)), SEEK_CUR);
                }
            }
            if (dataSize > 0 && channels >= 1 && channels <= 2) {
                pcm = static_cast<u8*>(linearAlloc(dataSize));
                if (pcm) {
                    size_t got = std::fread(pcm, 1, dataSize, f);
                    sampleCount = static_cast<u32>(got / (channels * 2));
                    DSP_FlushDataCache(pcm, got);
                }
            }
            std::fclose(f);
        }

        void play(int chn, float gain, bool looping = false) {
            if (!pcm || sampleCount == 0) return;
            ndspChnWaveBufClear(chn);
            ndspChnReset(chn);
            ndspChnSetInterp(chn, NDSP_INTERP_LINEAR);
            ndspChnSetRate(chn, static_cast<float>(sampleRate));
            ndspChnSetFormat(chn, channels == 2 ? NDSP_FORMAT_STEREO_PCM16 : NDSP_FORMAT_MONO_PCM16);
            float mix[12] = { gain, gain };
            ndspChnSetMix(chn, mix);
            std::memset(&waveBuf, 0, sizeof(waveBuf));
            waveBuf.data_vaddr = pcm;
            waveBuf.nsamples = sampleCount;
            waveBuf.looping = looping;
            ndspChnWaveBufAdd(chn, &waveBuf);
        }

        void freeBuf() {
            if (pcm) {
                linearFree(pcm);
                pcm = nullptr;
            }
            sampleCount = 0;
        }
    };

    // NDSP audio buffers: ch 0 = PRESS START / dialogue advance / PC power-on & logout SFX, ch 1 = looping Prof. Pj Lab Intro BGM
    bool ndspReady = false;
    WavSfx sfxPressStart{};
    WavSfx sfxDialogueAdvance{};
    WavSfx sfxPcOn{};
    WavSfx sfxPcOff{};
    WavSfx bgmLabIntro{};

    float titleFrame = 0.0f;
    bool  titleExiting = false;
    float titleExitFrame = 0.0f;
    float labFrame = 0.0f;
    bool  labExiting = false;
    float labExitFrame = 0.0f;

    // Complete 14-Script Prof. PJ Laboratory State Machine (incl. Script 12B Pal Park Full rejection)
    enum class LabScript {
        Script1Greeting, Script2Intro, Script3WhatIs, Script4Invention,
        Script5Begin, Script5LetsGo, Script5ExplainAgain,
        Script6Scanning, Script7ScanResults,
        Script8SelectGba, Script9SelectNds,
        Script10ConfirmGames, Script10ConfirmYes, Script10ConfirmNo,
        Script11PokemonSelection, Script12Denied, Script12PalParkOccupied,
        Script13ConfirmPokemon, Script13Launch, Script13Animating, Script13Complete,
        Script14Returning, Script14Yes, Script14ScanDone, Script14Later
    };

    LabScript labScript = LabScript::Script1Greeting;
    int    labLineIdx = 0;
    int    labChoiceCursor = 0;
    float  labTypeTicks = 0.0f;
    size_t labVisibleChars = 0;
    size_t labTotalChars = 0;
    bool   labTextDone = false;
    float  labScanTicks = 0.0f;
    float  labScanDoneHold = 0.0f;
    float  labTransferTicks = 0.0f;
    float  labPickerTicks = 0.0f;
    float  labRouteTicks = 0.0f;
    float  labBoxSlideTicks = 14.0f;
    int    labBoxSlideDir = 0;
    float  labLeftArrowPressTicks = 0.0f;
    float  labRightArrowPressTicks = 0.0f;
    bool   hasVisitedLab = false;
    int    selectedGbaIdx = 0;
    int    selectedNdsIdx = 0;
    int    gbaCount = 5;
    int    ndsCount = 5;
    int    gbaBoxartIdx[5] = { 0, 1, 2, 3, 4 };
    int    ndsBoxartIdx[5] = { 5, 6, 7, 8, 9 };
    char   gbaOtId[5][40] = {
        "BRENDAN | ID No. 04821",
        "BRENDAN | ID No. 19304",
        "MAY | ID No. 31072",
        "RED | ID No. 00151",
        "LEAF | ID No. 24508"
    };
    char   ndsOtId[5][40] = {
        "LUCAS | ID No. 41209",
        "ETHAN | ID No. 52814",
        "DAWN | ID No. 18462",
        "BARRY | ID No. 60319",
        "LYRA | ID No. 07425"
    };
    char   ndsGameTitle[5][28] = {
        "Pokemon Platinum",
        "Pokemon HeartGold",
        "Pokemon Diamond",
        "Pokemon Pearl",
        "Pokemon SoulSilver"
    };
    char   ndsDestArea[5][24] = {
        "Route 221",
        "Fuchsia City",
        "Route 221",
        "Route 221",
        "Fuchsia City"
    };
    bool   ndsRequirementsMet[5] = { true, true, true, true, false };
    bool   ndsPalParkOccupied[5] = { false, false, false, false, false };
    bool   labNeedsWriteSave = false;
    bool   labWantsPicker = false;
    bool   labWantsTitle = false;
    float  pickerFrame = 0.0f;
    float  pcBootTicks = 44.0f;
    bool   pcClosing = false;
    float  pcCloseTicks = 0.0f;

    void playClickSfx() {
        if (ndspReady) sfxPressStart.play(0, 0.90f, false);
    }

    void playDialogueSfx() {
        if (ndspReady) sfxDialogueAdvance.play(0, 0.90f, false);
    }

    void playPcOnSfx() {
        if (ndspReady) sfxPcOn.play(0, 0.92f, false);
    }

    void playPcOffSfx() {
        if (ndspReady) sfxPcOff.play(0, 0.92f, false);
    }

    void beginPickerPcBoot() {
        pcClosing = false;
        pcCloseTicks = 0.0f;
        pcBootTicks = 0.0f;
        playPcOnSfx();
    }

    void beginPickerPcClose() {
        if (pcClosing) return;
        pcBootTicks = 44.0f;
        pcClosing = true;
        pcCloseTicks = 0.0f;
        playPcOffSfx();
    }

    bool isPickerPcCloseComplete() const {
        return pcClosing && pcCloseTicks >= 44.0f;
    }

    void startLabBgm() {
        if (ndspReady) bgmLabIntro.play(1, 0.92f, true);
    }

    void stopLabBgm() {
        if (ndspReady) ndspChnWaveBufClear(1);
    }

    void beginTitleExit() {
        if (titleExiting) return;
        titleExiting = true;
        titleExitFrame = 0.0f;
        playClickSfx();
    }

    bool isTitleExitComplete() const {
        return titleExiting && titleExitFrame >= 40.0f;
    }

    void enterLabScript(LabScript s, int startLine = 0) {
        labScript = s;
        labLineIdx = startLine;
        labChoiceCursor = 0;
        labTypeTicks = 0.0f;
        labVisibleChars = 0;
        labTotalChars = 0;
        labTextDone = false;
        labScanTicks = 0.0f;
        labScanDoneHold = 0.0f;
        labTransferTicks = 0.0f;
        labPickerTicks = 0.0f;
        labRouteTicks = 0.0f;
        labBoxSlideTicks = 14.0f;
        labBoxSlideDir = 0;
        labLeftArrowPressTicks = 0.0f;
        labRightArrowPressTicks = 0.0f;
    }

    void finishTitleExit() {
        titleExiting = false;
        titleExitFrame = 0.0f;
        labFrame = 0.0f;
        labExiting = false;
        labExitFrame = 0.0f;
        labWantsPicker = false;
        labWantsTitle = false;
        enterLabScript(hasVisitedLab ? LabScript::Script14Returning : LabScript::Script1Greeting);
        startLabBgm();
    }

    void openLabFinalConfirm() {
        labFrame = 0.0f;
        labExiting = false;
        labExitFrame = 0.0f;
        labWantsPicker = false;
        labWantsTitle = false;
        enterLabScript(LabScript::Script13ConfirmPokemon);
        startLabBgm();
    }

    bool labHasChoiceMenu() const {
        return labTextDone && (
            (labScript == LabScript::Script5Begin && labLineIdx == 1) ||
            (labScript == LabScript::Script10ConfirmGames && labLineIdx == 1) ||
            (labScript == LabScript::Script13ConfirmPokemon && labLineIdx == 0) ||
            (labScript == LabScript::Script14Returning && labLineIdx == 1)
        );
    }

    bool labLineHasChoices() const {
        return (labScript == LabScript::Script5Begin && labLineIdx == 1) ||
               (labScript == LabScript::Script10ConfirmGames && labLineIdx == 1) ||
               (labScript == LabScript::Script13ConfirmPokemon && labLineIdx == 0) ||
               (labScript == LabScript::Script14Returning && labLineIdx == 1) ||
               (labScript == LabScript::Script8SelectGba && labLineIdx == 0) ||
               (labScript == LabScript::Script9SelectNds && labLineIdx == 1);
    }

    bool labHasGamePicker() const {
        return labTextDone && (
            (labScript == LabScript::Script8SelectGba && labLineIdx == 0) ||
            (labScript == LabScript::Script9SelectNds && labLineIdx == 1)
        );
    }

    int labChoiceCount() const {
        if (labScript == LabScript::Script8SelectGba && labLineIdx == 0) return (gbaCount > 0 ? gbaCount : 1);
        if (labScript == LabScript::Script9SelectNds && labLineIdx == 1) return (ndsCount > 0 ? ndsCount : 1);
        if (labLineHasChoices()) return 2;
        return 0;
    }

    // B button is disabled during Lab dialogue except when an options/choice window is active
    void handleLabCancelB() {
        if (labExiting || !labHasChoiceMenu()) return;
        labChoiceCursor = 1; // Select the cancel / second option ("No" / "Explain again" / "Maybe later")
        advanceLabDialogue();
    }

    int labGameWindowStart(int total) const {
        if (total <= 3) return 0;
        int start = labChoiceCursor - 1;
        if (start < 0) start = 0;
        if (start > total - 3) start = total - 3;
        return start;
    }

    bool labIsScanning() const {
        return (labScript == LabScript::Script6Scanning && labLineIdx == 1) ||
               (labScript == LabScript::Script14Yes && labLineIdx == 1);
    }

    void moveLabCursor(int delta) {
        int n = labChoiceCount();
        if (n <= 0) return;
        labChoiceCursor = (labChoiceCursor + delta + n) % n;
        if (labHasGamePicker()) {
            labBoxSlideDir = (delta < 0) ? -1 : 1;
            labBoxSlideTicks = 0.0f;
            if (delta < 0) labLeftArrowPressTicks = 10.0f;
            else if (delta > 0) labRightArrowPressTicks = 10.0f;
            playClickSfx();
        }
    }

    void handleLabBottomTouch(u16 px, u16 py) {
        if (labExiting || labIsScanning() || labScript == LabScript::Script13Animating) return;
        if (labHasGamePicker()) {
            // Edge-anchored Left arrow button (x: 2..38, y: 78..146)
            if (px >= 2 && px <= 38 && py >= 78 && py <= 146) {
                moveLabCursor(-1);
                return;
            }
            // Edge-anchored Right arrow button (x: 282..318, y: 78..146)
            if (px >= 282 && px <= 318 && py >= 78 && py <= 146) {
                moveLabCursor(1);
                return;
            }
            // Enlarged centered boxart card (x: 105..215, y: 58..168)
            if (px >= 105 && px <= 215 && py >= 58 && py <= 168) {
                advanceLabDialogue();
                return;
            }
            return;
        }
        advanceLabDialogue();
    }

    void advanceLabDialogue() {
        if (labExiting || labIsScanning() || labScript == LabScript::Script13Animating) return;
        // If text is still typing out on 3DS, complete the current line immediately first
        if (!labTextDone && labTotalChars > 0) {
            labVisibleChars = labTotalChars;
            labTextDone = true;
            return;
        }
        // Use the PRESS START click SFX when confirming a GBA/NDS game save; use dialogue ding otherwise
        if (labHasGamePicker()) {
            playClickSfx();
        } else {
            playDialogueSfx();
        }

        // Handle interactive choice & game selector screens
        if (labScript == LabScript::Script5Begin && labLineIdx == 1) {
            enterLabScript(labChoiceCursor == 0 ? LabScript::Script5LetsGo : LabScript::Script5ExplainAgain);
            return;
        }
        if (labScript == LabScript::Script8SelectGba && labLineIdx == 0) {
            selectedGbaIdx = labChoiceCursor;
            enterLabScript(LabScript::Script9SelectNds);
            return;
        }
        if (labScript == LabScript::Script9SelectNds && labLineIdx == 1) {
            selectedNdsIdx = labChoiceCursor;
            enterLabScript(LabScript::Script10ConfirmGames);
            return;
        }
        if (labScript == LabScript::Script10ConfirmGames && labLineIdx == 1) {
            if (labChoiceCursor == 0) {
                if (selectedNdsIdx >= 0 && selectedNdsIdx < 5 && !ndsRequirementsMet[selectedNdsIdx]) {
                    enterLabScript(LabScript::Script12Denied);
                } else if (selectedNdsIdx >= 0 && selectedNdsIdx < 5 && ndsPalParkOccupied[selectedNdsIdx]) {
                    enterLabScript(LabScript::Script12PalParkOccupied);
                } else {
                    enterLabScript(LabScript::Script10ConfirmYes);
                }
            } else {
                enterLabScript(LabScript::Script10ConfirmNo);
            }
            return;
        }
        if (labScript == LabScript::Script13ConfirmPokemon && labLineIdx == 0) {
            if (labChoiceCursor == 0) {
                enterLabScript(LabScript::Script13Launch);
            } else {
                labExiting = true;
                labExitFrame = 0.0f;
                labWantsPicker = true;
            }
            return;
        }
        if (labScript == LabScript::Script14Returning && labLineIdx == 1) {
            enterLabScript(labChoiceCursor == 0 ? LabScript::Script14Yes : LabScript::Script14Later);
            return;
        }

        // Line counts per script node
        int lineCount = 1;
        switch (labScript) {
            case LabScript::Script3WhatIs: case LabScript::Script7ScanResults:
            case LabScript::Script12Denied: case LabScript::Script12PalParkOccupied:
            case LabScript::Script14ScanDone: lineCount = 3; break;
            case LabScript::Script4Invention: case LabScript::Script5Begin:
            case LabScript::Script6Scanning:
            case LabScript::Script9SelectNds: case LabScript::Script10ConfirmGames:
            case LabScript::Script10ConfirmYes: case LabScript::Script10ConfirmNo:
            case LabScript::Script11PokemonSelection: case LabScript::Script14Returning:
            case LabScript::Script14Yes: lineCount = 2; break;
            case LabScript::Script13Complete: lineCount = 6; break;
            default: lineCount = 1; break;
        }

        if (labLineIdx + 1 < lineCount) {
            labLineIdx++;
            labChoiceCursor = 0;
            labTypeTicks = 0.0f;
            labVisibleChars = 0;
            labTotalChars = 0;
            labTextDone = false;
            return;
        }

        // Transition between scripts
        switch (labScript) {
            case LabScript::Script1Greeting:    enterLabScript(LabScript::Script2Intro); break;
            case LabScript::Script2Intro:       enterLabScript(LabScript::Script3WhatIs); break;
            case LabScript::Script3WhatIs:      enterLabScript(LabScript::Script4Invention); break;
            case LabScript::Script4Invention:   enterLabScript(LabScript::Script5Begin); break;
            case LabScript::Script5LetsGo:      enterLabScript(LabScript::Script6Scanning); break;
            case LabScript::Script5ExplainAgain:enterLabScript(LabScript::Script3WhatIs); break;
            case LabScript::Script7ScanResults: enterLabScript(LabScript::Script8SelectGba); break;
            case LabScript::Script10ConfirmYes: enterLabScript(LabScript::Script11PokemonSelection, 1); break;
            case LabScript::Script10ConfirmNo:  enterLabScript(LabScript::Script8SelectGba); break;
            case LabScript::Script11PokemonSelection:
                hasVisitedLab = true;
                labExiting = true;
                labExitFrame = 0.0f;
                labWantsPicker = true;
                break;
            case LabScript::Script12Denied:
            case LabScript::Script12PalParkOccupied:
                enterLabScript(LabScript::Script9SelectNds);
                break;
            case LabScript::Script13Launch:
                labNeedsWriteSave = true;
                enterLabScript(LabScript::Script13Animating);
                break;
            case LabScript::Script13Complete:
            case LabScript::Script14Later:
                labExiting = true;
                labExitFrame = 0.0f;
                labWantsTitle = true;
                break;
            case LabScript::Script14ScanDone:   enterLabScript(LabScript::Script8SelectGba); break;
            default: break;
        }
    }

    bool isLabExitComplete() const {
        return labExiting && labExitFrame >= 24.0f;
    }

    void beginFrameText() {
        if (dialogueBuf) {
            C2D_TextBufClear(dialogueBuf);
        }
    }

    void init() {
        romfsInit();
        gfxInitDefault();
        C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
        C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
        C2D_Prepare();
        topTarget = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
        botTarget = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
        dialogueBuf = C2D_TextBufNew(4096);
        measureBuf  = C2D_TextBufNew(512);
        // Official Nintendo 3DS Console System Menu Shared Font (Fontworks FOT-Rodin / Rodin NTLG — nintendo_NTLG)
        u8 sysRegion = CFG_REGION_USA;
        if (R_SUCCEEDED(cfguInit())) {
            CFGU_SecureInfoGetRegion(&sysRegion);
            cfguExit();
        }
        uiFont = C2D_FontLoadSystem(static_cast<CFG_Region>(sysRegion));

        // Load all citro2d sprite sheets BEFORE audio buffers so GPU textures always get linear RAM priority
        startupSheet = C2D_SpriteSheetLoad("romfs:/gfx/startup.t3x");
        if (startupSheet && C2D_SpriteSheetCount(startupSheet) >= COUNT_STARTUP_SHEET) {
            C2D_SpriteFromSheet(&sprTopBg, startupSheet, IDX_STARTUP_TOP_BG);
            C2D_SpriteSetPos(&sprTopBg, 0.0f, 0.0f);

            C2D_SpriteFromSheet(&sprBotBg, startupSheet, IDX_STARTUP_BOT_BG);
            C2D_SpriteSetPos(&sprBotBg, 0.0f, 0.0f);

            // PKMigrate logo native 535x178 -> scaled to 336x112 centered on the Bank-style green top screen
            C2D_SpriteFromSheet(&sprLogo, startupSheet, IDX_STARTUP_LOGO);
            C2D_SpriteSetCenter(&sprLogo, 0.5f, 0.0f);
            C2D_SpriteSetScale(&sprLogo, 0.628f, 0.628f);

            // Copyright native 600x180 -> scaled to 176x53 centered along bottom
            C2D_SpriteFromSheet(&sprCopyright, startupSheet, IDX_STARTUP_COPYRIGHT);
            C2D_SpriteSetCenter(&sprCopyright, 0.5f, 1.0f);
            C2D_SpriteSetScale(&sprCopyright, 0.293f, 0.293f);
            C2D_SpriteSetPos(&sprCopyright, TOP_W * 0.5f, TOP_H + 6.0f);

            // PRESS START resized to 211x48 (scale 0.754) resting static below the Poké Ball at x=54..266, y=169..217
            C2D_SpriteFromSheet(&sprPressStart, startupSheet, IDX_STARTUP_PRESS_START);
            C2D_SpriteSetCenter(&sprPressStart, 0.5f, 0.5f);
            C2D_SpriteSetScale(&sprPressStart, 0.754f, 0.754f);
            C2D_SpriteSetPos(&sprPressStart, BOT_W * 0.5f, 193.0f);

            // Pokémon Bank–style drifting square pixel tile (32x32)
            C2D_SpriteFromSheet(&sprBankTile, startupSheet, IDX_STARTUP_BANK_TILE);
            C2D_SpriteSetCenter(&sprBankTile, 0.5f, 0.5f);
        }

        labBgSheet = C2D_SpriteSheetLoad("romfs:/gfx/lab_bg.t3x");
        if (labBgSheet && C2D_SpriteSheetCount(labBgSheet) > IDX_LAB_BG_HD) {
            // HD 2x supersampled (800x480) Laboratory backdrop scaled crisply to 400x240 with GPU linear filtering
            C2D_SpriteFromSheet(&sprLabBg, labBgSheet, IDX_LAB_BG_HD);
            C2D_SpriteSetPos(&sprLabBg, 0.0f, 0.0f);
            C2D_SpriteSetScale(
                &sprLabBg,
                TOP_W / static_cast<float>(sprLabBg.image.subtex->width),
                TOP_H / static_cast<float>(sprLabBg.image.subtex->height)
            );
            if (sprLabBg.image.tex) {
                C3D_TexSetFilter(sprLabBg.image.tex, GPU_LINEAR, GPU_LINEAR);
            }
        }

        labSheet = C2D_SpriteSheetLoad("romfs:/gfx/lab_intro.t3x");
        if (labSheet && C2D_SpriteSheetCount(labSheet) >= COUNT_LAB_INTRO_SHEET) {
            C2D_SpriteFromSheet(&sprBotScanlines, labSheet, IDX_LAB_BOT_SCANLINES);
            C2D_SpriteSetPos(&sprBotScanlines, 0.0f, 0.0f);

            C2D_SpriteFromSheet(&sprDialogueBox, labSheet, IDX_LAB_DIALOGUE_BOX);
            C2D_SpriteSetPos(&sprDialogueBox, 0.0f, 174.0f);
            C2D_SpriteSetScale(&sprDialogueBox, 1.0f, 1.0f);

            C2D_SpriteFromSheet(&sprNameTag, labSheet, IDX_LAB_NAME_TAG);
            C2D_SpriteSetPos(&sprNameTag, 12.0f, 156.0f);
            C2D_SpriteSetScale(&sprNameTag, 0.45f, 0.56f);

            // Square green chamfered choice menu frame is 9-sliced dynamically in drawLabIntro()
            C2D_SpriteFromSheet(&sprChoiceFrame, labSheet, IDX_LAB_CHOICE_FRAME);
        }

        labPortraitsSheet = C2D_SpriteSheetLoad("romfs:/gfx/lab_portraits.t3x");
        if (labPortraitsSheet && C2D_SpriteSheetCount(labPortraitsSheet) >= COUNT_LAB_PORTRAITS) {
            for (size_t i = 0; i < COUNT_LAB_PORTRAITS; ++i) {
                C2D_SpriteFromSheet(&sprProfPoses[i], labPortraitsSheet, i);
                C2D_SpriteSetCenter(&sprProfPoses[i], 0.5f, 1.0f);
                C2D_SpriteSetPos(&sprProfPoses[i], 316.0f, 223.0f);
                C2D_SpriteSetScale(&sprProfPoses[i], 1.0f, 1.0f);
            }
        }

        boxPickerSheet = C2D_SpriteSheetLoad("romfs:/gfx/box_picker.t3x");
        if (boxPickerSheet && C2D_SpriteSheetCount(boxPickerSheet) >= COUNT_BOX_PICKER_SHEET) {
            C2D_SpriteFromSheet(&sprBoxPrev, boxPickerSheet, IDX_BOX_BTN_PREV);
            C2D_SpriteSetPos(&sprBoxPrev, 8.0f, 6.0f);

            C2D_SpriteFromSheet(&sprBoxNext, boxPickerSheet, IDX_BOX_BTN_NEXT);
            C2D_SpriteSetPos(&sprBoxNext, 184.0f, 6.0f);

            C2D_SpriteFromSheet(&sprBoxSlot, boxPickerSheet, IDX_BOX_SLOT_44);

            C2D_SpriteFromSheet(&sprBoxSignalRing, boxPickerSheet, IDX_BOX_SIGNAL_RING);
            C2D_SpriteSetCenter(&sprBoxSignalRing, 0.5f, 0.5f);

            C2D_SpriteFromSheet(&sprBoxCursor, boxPickerSheet, IDX_BOX_CURSOR);

            C2D_SpriteFromSheet(&sprBoxMigrate, boxPickerSheet, IDX_BOX_BTN_MIGRATE);
            C2D_SpriteSetPos(&sprBoxMigrate, 214.0f, 212.0f);

            C2D_SpriteFromSheet(&sprBoxClear, boxPickerSheet, IDX_BOX_BTN_CLEAR);
            C2D_SpriteSetPos(&sprBoxClear, 214.0f, 212.0f);
        }

        pokemonSheet = C2D_SpriteSheetLoad("romfs:/gfx/pokemon_sprites.t3x");
        boxartSheet  = C2D_SpriteSheetLoad("romfs:/gfx/boxart.t3x");
        if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 17) {
            C2D_SpriteFromSheet(&sprRouteRedArrow, boxartSheet, 10);
            C2D_SpriteSetCenter(&sprRouteRedArrow, 0.5f, 0.5f);

            C2D_SpriteFromSheet(&sprLoadingPokeball, boxartSheet, 13);
            C2D_SpriteSetCenter(&sprLoadingPokeball, 0.5f, 0.5f);

            C2D_SpriteFromSheet(&sprPickerArrowLeft, boxartSheet, 14);
            C2D_SpriteSetCenter(&sprPickerArrowLeft, 0.5f, 0.5f);

            C2D_SpriteFromSheet(&sprPickerArrowRight, boxartSheet, 15);
            C2D_SpriteSetCenter(&sprPickerArrowRight, 0.5f, 0.5f);

            C2D_SpriteFromSheet(&sprPickerBadgeA, boxartSheet, 16);
            C2D_SpriteSetCenter(&sprPickerBadgeA, 0.5f, 0.5f);

            if (C2D_SpriteSheetCount(boxartSheet) >= 21) {
                C2D_SpriteFromSheet(&sprPokeballMedallion, boxartSheet, 18);
                C2D_SpriteSetCenter(&sprPokeballMedallion, 0.5f, 0.5f);

                C2D_SpriteFromSheet(&sprTransferSuccessBadge, boxartSheet, 19);
                C2D_SpriteSetCenter(&sprTransferSuccessBadge, 0.5f, 0.5f);

                C2D_SpriteFromSheet(&sprTransferVanishRing, boxartSheet, 20);
                C2D_SpriteSetCenter(&sprTransferVanishRing, 0.5f, 0.5f);
            }
        }

        // Initialize NDSP audio after sprite sheets (requires IORegisterMapping 1ff50000-1ff57fff / 1ff70000-1ff77fff in .cia RSF)
        if (R_SUCCEEDED(ndspInit())) {
            ndspSetOutputMode(NDSP_OUTPUT_STEREO);
            ndspReady = true;
            sfxPressStart.load("romfs:/sfx/press_start.wav");
            sfxDialogueAdvance.load("romfs:/sfx/dialogue_advance.wav");
            sfxPcOn.load("romfs:/sfx/pc_on.wav");
            sfxPcOff.load("romfs:/sfx/pc_off.wav");
            bgmLabIntro.load("romfs:/bgm/lab_intro.wav");
        }
    }

    void resetTitleAnimation() {
        stopLabBgm();
        titleFrame = 0.0f;
        titleExiting = false;
        titleExitFrame = 0.0f;
    }

    void exit() {
        stopLabBgm();
        sfxPressStart.freeBuf();
        sfxDialogueAdvance.freeBuf();
        sfxPcOn.freeBuf();
        sfxPcOff.freeBuf();
        bgmLabIntro.freeBuf();
        if (ndspReady) {
            ndspExit();
            ndspReady = false;
        }
        if (uiFont) {
            C2D_FontFree(uiFont);
            uiFont = nullptr;
        }
        if (measureBuf) {
            C2D_TextBufDelete(measureBuf);
            measureBuf = nullptr;
        }
        if (dialogueBuf) {
            C2D_TextBufDelete(dialogueBuf);
            dialogueBuf = nullptr;
        }
        if (boxartSheet) {
            C2D_SpriteSheetFree(boxartSheet);
            boxartSheet = nullptr;
        }
        if (pokemonSheet) {
            C2D_SpriteSheetFree(pokemonSheet);
            pokemonSheet = nullptr;
        }
        if (boxPickerSheet) {
            C2D_SpriteSheetFree(boxPickerSheet);
            boxPickerSheet = nullptr;
        }
        if (labPortraitsSheet) {
            C2D_SpriteSheetFree(labPortraitsSheet);
            labPortraitsSheet = nullptr;
        }
        if (labSheet) {
            C2D_SpriteSheetFree(labSheet);
            labSheet = nullptr;
        }
        if (labBgSheet) {
            C2D_SpriteSheetFree(labBgSheet);
            labBgSheet = nullptr;
        }
        if (startupSheet) {
            C2D_SpriteSheetFree(startupSheet);
            startupSheet = nullptr;
        }
        C2D_Fini();
        C3D_Fini();
        gfxExit();
        romfsExit();
    }

    // Exact 320x240 Bottom Touchscreen hitboxes for Startup & Official Pal Park Box Picker
    enum class TouchHit { None, PressStart, GridSlot, PartySlot, PrevBox, NextBox, ActionBtn };
    struct HitResult { TouchHit type; int index; };

    static HitResult hitTestStartupBottom(u16 px, u16 py) {
        // Resized PRESS START button (211x48 centered cleanly below the Poké Ball at x=54..266, y=169..217)
        if (px >= 54 && px <= 266 && py >= 169 && py <= 217) {
            return { TouchHit::PressStart, 0 };
        }
        return { TouchHit::None, -1 };
    }

    static HitResult hitTestPicker(u16 px, u16 py) {
        // Left box header yellow arrows (y: 6..28)
        if (py >= 6 && py <= 28) {
            if (px >= 8 && px < 32) return { TouchHit::PrevBox, -1 };
            if (px >= 184 && px <= 208) return { TouchHit::NextBox, -1 };
        }
        // Left 6x5 PC Box grid (x: 10..202, y: 34..204 -> 32x34 px per slot)
        if (py >= 34 && py < 204 && px >= 10 && px < 202) {
            int col = (px - 10) / 32;
            int row = (py - 34) / 34;
            if (col >= 0 && col < 6 && row >= 0 && row < 5) {
                return { TouchHit::GridSlot, row * 6 + col };
            }
        }
        // Right 6 staggered white/lime-green selection boxes (2 staggered cols x 3 rows)
        for (int i = 0; i < 6; ++i) {
            int col = i % 2;
            int row = i / 2;
            float bx = (col == 0) ? 216.0f : 266.0f;
            float by = (col == 0 ? 26.0f : 42.0f) + row * 52.0f;
            if (px >= bx && px <= bx + 44.0f && py >= by && py <= by + 44.0f) {
                return { TouchHit::PartySlot, i };
            }
        }
        // Bottom-right MIGRATE / CLEAR button (x: 214..312, y: 212..234)
        if (px >= 214 && px <= 312 && py >= 212 && py <= 234) {
            return { TouchHit::ActionBtn, -1 };
        }
        return { TouchHit::None, -1 };
    }

    // Measure rendered pixel width of a string using dedicated scratch measureBuf (never touches drawn dialogueBuf)
    float measureTextWidth(const char* text, float scale) {
        if (!measureBuf || !text || !text[0]) return 0.0f;
        C2D_TextBufClear(measureBuf);
        C2D_Text tmpTxt;
        if (uiFont) {
            C2D_TextFontParse(&tmpTxt, uiFont, measureBuf, text);
        } else {
            C2D_TextParse(&tmpTxt, measureBuf, text);
        }
        float outW = 0.0f, outH = 0.0f;
        C2D_TextGetDimensions(&tmpTxt, scale, scale, &outW, &outH);
        return outW;
    }

    // Word-boundary wrapper: if the last word on a line does not fit within maxWidthPx,
    // inserts '\n' before that word so it starts cleanly on the next line from character 1.
    void wrapDialogueToWidth(const char* src, char* dst, size_t dstSize, float maxWidthPx, float scale) {
        if (!dst || dstSize == 0) return;
        dst[0] = '\0';
        if (!src) return;

        size_t outPos = 0;
        char curLine[256];
        size_t curLineLen = 0;
        curLine[0] = '\0';

        const char* p = src;
        while (*p && outPos + 1 < dstSize) {
            while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
                ++p;
            }
            if (!*p) break;

            char word[96];
            size_t wordLen = 0;
            while (*p && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
                if (wordLen + 1 < sizeof(word)) {
                    word[wordLen++] = *p;
                }
                ++p;
            }
            word[wordLen] = '\0';

            if (curLineLen == 0) {
                size_t toCopy = (wordLen < sizeof(curLine) - 1) ? wordLen : (sizeof(curLine) - 1);
                std::memcpy(curLine, word, toCopy);
                curLineLen = toCopy;
                curLine[curLineLen] = '\0';
            } else {
                char candidate[256];
                size_t candLen = 0;
                if (curLineLen + 1 + wordLen < sizeof(candidate)) {
                    std::memcpy(candidate, curLine, curLineLen);
                    candidate[curLineLen] = ' ';
                    std::memcpy(candidate + curLineLen + 1, word, wordLen);
                    candLen = curLineLen + 1 + wordLen;
                    candidate[candLen] = '\0';
                } else {
                    candidate[0] = '\0';
                }

                float w = (candLen > 0) ? measureTextWidth(candidate, scale) : (maxWidthPx + 1.0f);
                if (w <= maxWidthPx) {
                    std::memcpy(curLine, candidate, candLen + 1);
                    curLineLen = candLen;
                } else {
                    for (size_t i = 0; i < curLineLen && outPos + 1 < dstSize; ++i) {
                        dst[outPos++] = curLine[i];
                    }
                    if (outPos + 1 < dstSize) {
                        dst[outPos++] = '\n';
                    }
                    size_t toCopy = (wordLen < sizeof(curLine) - 1) ? wordLen : (sizeof(curLine) - 1);
                    std::memcpy(curLine, word, toCopy);
                    curLineLen = toCopy;
                    curLine[curLineLen] = '\0';
                }
            }
        }

        for (size_t i = 0; i < curLineLen && outPos + 1 < dstSize; ++i) {
            dst[outPos++] = curLine[i];
        }
        dst[outPos] = '\0';
    }

    // --- STAGE 1: ANIMATED STARTUP TITLE SCREEN (RomFS startup.t3x) ---
    void drawStartupTitle() {
        titleFrame += 1.0f;

        // Quick boot fade-in overlay alpha (24 frames) & post-PRESS-START shrink/return (15 frames) -> fade-out (25 frames)
        float fadeT = titleFrame / 24.0f;
        if (fadeT > 1.0f) fadeT = 1.0f;
        u8 screenFadeAlpha = static_cast<u8>((1.0f - fadeT) * 255.0f);
        float pressScaleMult = 1.0f;
        if (titleExiting) {
            titleExitFrame += 1.0f;
            if (titleExitFrame <= 15.0f) {
                float p = titleExitFrame / 15.0f;
                pressScaleMult = 1.0f - 0.10f * std::sin(p * 3.14159f);
            }
            float exitFade = (titleExitFrame - 15.0f) / 25.0f;
            if (exitFade < 0.0f) exitFade = 0.0f;
            if (exitFade > 1.0f) exitFade = 1.0f;
            u8 outAlpha = static_cast<u8>(exitFade * 255.0f);
            if (outAlpha > screenFadeAlpha) screenFadeAlpha = outAlpha;
        }

        // 1. Slide-in from right (50 frames @ 60fps, cubic ease-out) + gentle idle float
        float slideT = (titleFrame - 8.0f) / 50.0f;
        if (slideT < 0.0f) slideT = 0.0f;
        if (slideT > 1.0f) slideT = 1.0f;
        float eased = 1.0f - std::pow(1.0f - slideT, 3.0f);
        float logoStartX = TOP_W + 150.0f;
        float logoTargetX = TOP_W * 0.5f;
        float logoX = logoStartX + (logoTargetX - logoStartX) * eased;
        float logoFloatY = (slideT >= 1.0f) ? ((std::sin((titleFrame - 58.0f) * 0.055f) - 1.0f) * 1.1f) : 0.0f;

        // TOP SCREEN (400x240)
        C2D_TargetClear(topTarget, C2D_Color32(9, 13, 22, 255));
        C2D_SceneBegin(topTarget);
        if (startupSheet) {
            C2D_DrawSprite(&sprTopBg);

            // Pokémon Bank–style rising & drifting square pixel tiles behind the PKMigrate logo
            for (int i = 0; i < 16; ++i) {
                float speed = 0.42f + static_cast<float>(i % 4) * 0.14f;
                float cycle = std::fmod(titleFrame * speed + static_cast<float>(i * 39), 280.0f);
                float progress = cycle / 280.0f;
                float px = 14.0f + static_cast<float>(i) * 24.5f + progress * 12.0f;
                float py = 258.0f - cycle;
                float sc = 0.30f + static_cast<float>(i % 4) * 0.14f;
                float alpha = (progress < 0.15f) ? (progress / 0.15f)
                            : (progress > 0.82f) ? ((1.0f - progress) / 0.18f)
                            : 1.0f;
                C2D_SpriteSetPos(&sprBankTile, px, py);
                C2D_SpriteSetScale(&sprBankTile, sc, sc);
                C2D_ImageTint tileTint;
                C2D_AlphaImageTint(&tileTint, alpha * 0.72f);
                C2D_DrawSpriteTinted(&sprBankTile, &tileTint);
            }

            C2D_SpriteSetPos(&sprLogo, logoX, 51.0f + logoFloatY);
            C2D_DrawSprite(&sprLogo);

            // Fade-in copyright bar after logo starts landing
            float copyAlpha = (titleFrame - 30.0f) / 26.0f;
            if (copyAlpha < 0.0f) copyAlpha = 0.0f;
            if (copyAlpha > 1.0f) copyAlpha = 1.0f;
            C2D_ImageTint copyTint;
            C2D_AlphaImageTint(&copyTint, copyAlpha);
            C2D_DrawSpriteTinted(&sprCopyright, &copyTint);
        }
        if (screenFadeAlpha > 0) {
            C2D_DrawRectSolid(0.0f, 0.0f, 0.9f, TOP_W, TOP_H, C2D_Color32(9, 13, 22, screenFadeAlpha));
        }

        // BOTTOM SCREEN (320x240)
        C2D_TargetClear(botTarget, C2D_Color32(9, 13, 22, 255));
        C2D_SceneBegin(botTarget);
        if (startupSheet) {
            C2D_DrawSprite(&sprBotBg);

            // Slide PRESS START upward from off-screen bottom until resting cleanly below the Poké Ball (y=193)
            float btnT = (titleFrame - 16.0f) / 44.0f;
            if (btnT < 0.0f) btnT = 0.0f;
            if (btnT > 1.0f) btnT = 1.0f;
            float btnEase = 1.0f - std::pow(1.0f - btnT, 3.0f);
            float btnY = 272.0f + (193.0f - 272.0f) * btnEase;
            float btnScale = 0.754f * pressScaleMult;

            C2D_SpriteSetPos(&sprPressStart, BOT_W * 0.5f, btnY);
            C2D_SpriteSetScale(&sprPressStart, btnScale, btnScale);
            C2D_ImageTint btnTint;
            C2D_AlphaImageTint(&btnTint, btnEase);
            C2D_DrawSpriteTinted(&sprPressStart, &btnTint);

            // Glossy glass bevel + periodic slanted specular sheen clipped strictly inside the PRESS START pill
            if (btnEase >= 0.95f && !titleExiting) {
                float bw = 280.0f * btnScale;
                float bh = 64.0f * btnScale;
                float innerX = BOT_W * 0.5f - bw * 0.43f;
                float innerW = bw * 0.86f;
                float innerY = btnY - bh * 0.35f;
                float innerH = bh * 0.70f;
                float clipL = innerX;
                float clipR = innerX + innerW;

                // Subtle top glass rim highlight inside the button pill
                C2D_DrawRectSolid(innerX + 6.0f, innerY, 0.55f, innerW - 12.0f, innerH * 0.34f, C2D_Color32(255, 255, 255, 34));

                // Periodic diagonal glossy sweep (168-frame / 2.8s cycle; sweeps across 46 frames, rests 122 frames)
                float shineCycle = std::fmod(titleFrame + 50.0f, 168.0f);
                if (shineCycle < 46.0f) {
                    float st = shineCycle / 46.0f;
                    float shineW = innerW * 0.24f;
                    float skew = 14.0f;
                    float cx = (clipL - shineW) + st * (innerW + shineW * 2.0f);
                    float xTopL = std::max(clipL, std::min(clipR, cx + skew));
                    float xTopR = std::max(clipL, std::min(clipR, cx + shineW + skew));
                    float xBotL = std::max(clipL, std::min(clipR, cx));
                    float xBotR = std::max(clipL, std::min(clipR, cx + shineW));
                    if (xTopR > xTopL || xBotR > xBotL) {
                        u8 sa = static_cast<u8>(std::sin(st * 3.14159f) * 118.0f);
                        u32 sCol = C2D_Color32(255, 255, 255, sa);
                        C2D_DrawTriangle(xTopL, innerY, sCol, xTopR, innerY, sCol, xBotR, innerY + innerH, sCol, 0.56f);
                        C2D_DrawTriangle(xTopL, innerY, sCol, xBotR, innerY + innerH, sCol, xBotL, innerY + innerH, sCol, 0.56f);
                    }
                }
            }
        }
        if (screenFadeAlpha > 0) {
            C2D_DrawRectSolid(0.0f, 0.0f, 0.9f, BOT_W, BOT_H, C2D_Color32(9, 13, 22, screenFadeAlpha));
        }
    }

    // --- STAGE 2: PROF. PJ LIBRARY LAB (SCRIPTS 1–14 · RomFS lab_intro.t3x) ---
    void drawLabIntro() {
        char dynamicLineBuf[224];
        const char* lineText = "Hello there, Trainer! Welcome to my laboratory!";
        int poseIdx = 1; // 0:neutral 1:happy 2:talkA 3:talkB 4:surprised 5:thinking 6:excited 7:confident 8:calm 9:concerned 10:serious 11:apologetic

        switch (labScript) {
            case LabScript::Script1Greeting:
                lineText = "Hello there, Trainer! Welcome to my laboratory!"; poseIdx = 0; break;
            case LabScript::Script2Intro:
                lineText = "The name's Professor PJ! I'm an aspiring Pokemon researcher, and the inventor of... PKMigrate!"; poseIdx = 2; break;
            case LabScript::Script3WhatIs:
                if (labLineIdx == 0) { lineText = "I'm sure you already have an idea of what PKMigrate does! Allow me to give you the short version."; poseIdx = 2; }
                else if (labLineIdx == 1) { lineText = "PKMigrate is a Pal Park simulation for the 3DS, developed right here in my very own laboratory!"; poseIdx = 3; }
                else { lineText = "It recreates the Pokemon migration experience from your GBA games to compatible DS titles!"; poseIdx = 3; }
                break;
            case LabScript::Script4Invention:
                if (labLineIdx == 0) { lineText = "The idea was simple! The Nintendo 3DS doesn't have a Slot-2 port for playing GBA titles."; poseIdx = 5; }
                else { lineText = "So I came up with a way to give your Pokemon a chance to travel straight into Pal Park!"; poseIdx = 1; }
                break;
            case LabScript::Script5Begin:
                if (labLineIdx == 0) { lineText = "Well then! Enough about my invention. How about we put it to good use?"; poseIdx = 7; }
                else { lineText = "Ready to begin your migration adventure, or would you like me to explain it one more time?"; poseIdx = 2; }
                break;
            case LabScript::Script5LetsGo:
                lineText = "Wonderful! That's the spirit, Trainer! Let's get started!"; poseIdx = 1; break;
            case LabScript::Script5ExplainAgain:
                lineText = "Of course! There's no need to rush. Allow me to walk you through how PKMigrate works!"; poseIdx = 8; break;
            case LabScript::Script6Scanning:
                if (labLineIdx == 0) { lineText = "First things first! I'll use my trusty 3DS scanner to look for your available save files."; poseIdx = 4; }
                else { lineText = "Let's see what we've got..."; poseIdx = 5; }
                break;
            case LabScript::Script7ScanResults:
                if (labLineIdx == 0) { lineText = "Aha! There we are!"; poseIdx = 4; }
                else if (labLineIdx == 1) {
                    std::snprintf(
                        dynamicLineBuf,
                        sizeof(dynamicLineBuf),
                        "I've detected %d Game Boy Advance save file%s and %d Nintendo DS save file%s on your system!",
                        gbaCount, (gbaCount == 1 ? "" : "s"),
                        ndsCount, (ndsCount == 1 ? "" : "s")
                    );
                    lineText = dynamicLineBuf;
                    poseIdx = 1;
                }
                else { lineText = "Looks like we've got everything we need!"; poseIdx = 7; }
                break;
            case LabScript::Script8SelectGba:
                lineText = "First, choose the Game Boy Advance game you'd like to migrate your Pokemon from!"; poseIdx = 5;
                break;
            case LabScript::Script9SelectNds:
                if (labLineIdx == 0) { lineText = "Excellent choice!"; poseIdx = 2; }
                else { lineText = "Now, select the Nintendo DS game you'd like to transfer your Pokemon to!"; poseIdx = 5; }
                break;
            case LabScript::Script10ConfirmGames:
                if (labLineIdx == 0) { lineText = "Alright, Trainer! Before we proceed, let's make sure everything is in order."; poseIdx = 0; }
                else { lineText = "Are these the games you've chosen for your Pokemon migration?"; poseIdx = 2; }
                break;
            case LabScript::Script10ConfirmYes:
                if (labLineIdx == 0) { lineText = "Splendid! Everything seems to be in order!"; poseIdx = 1; }
                else { lineText = "Now, let's move on to the next step!"; poseIdx = 7; }
                break;
            case LabScript::Script10ConfirmNo:
                if (labLineIdx == 0) { lineText = "Not quite what you had in mind? No problem, Trainer!"; poseIdx = 8; }
                else { lineText = "Let's go back and make the necessary changes so your Pokemon end up in the right place!"; poseIdx = 0; }
                break;
            case LabScript::Script11PokemonSelection:
                if (labLineIdx == 0) { lineText = "Splendid! Everything seems to be in order!"; poseIdx = 1; }
                else { lineText = "Next, I'll guide you to the PC Storage System to choose SIX Pokemon for Pal Park!"; poseIdx = 1; }
                break;
            case LabScript::Script12Denied:
                if (labLineIdx == 0) { lineText = "Oh no! I'm sorry, Trainer, you're not quite ready to migrate into this game just yet!"; poseIdx = 9; }
                else if (labLineIdx == 1) { lineText = "Remember, before you can transfer Pokemon, you must become the Pokemon League Champion and have visited Pal Park at least once!"; poseIdx = 3; }
                else { lineText = "Once you've met both requirements, come back and we'll transfer them right away!"; poseIdx = 7; }
                break;
            case LabScript::Script12PalParkOccupied:
                if (labLineIdx == 0) { lineText = "Hold on a moment, Trainer! There are already SIX Pokemon waiting inside Pal Park in this game!"; poseIdx = 9; }
                else if (labLineIdx == 1) { lineText = "Before migrating a new group, you must visit Pal Park and catch all six Pokemon there first!"; poseIdx = 3; }
                else { lineText = "Once you've caught them and saved your game, drop back by my lab and we'll transfer your next batch!"; poseIdx = 7; }
                break;
            case LabScript::Script13ConfirmPokemon:
                lineText = "Alright, Trainer! Are these the SIX Pokemon you've chosen for Pal Park transfer?"; poseIdx = 2; break;
            case LabScript::Script13Launch:
                lineText = "Wonderful! Time to send your Pokemon straight to Pal Park!"; poseIdx = 6; break;
            case LabScript::Script13Animating:
                lineText = "Transferring your six Pokemon to Pal Park..."; poseIdx = 5; break;
            case LabScript::Script13Complete: {
                int ndsIdx = (selectedNdsIdx >= 0 && selectedNdsIdx < ndsCount && selectedNdsIdx < 5) ? selectedNdsIdx : 0;
                if (labLineIdx == 0) { lineText = "Excellent! The migration was a success! All six Pokemon have been safely transferred!"; poseIdx = 6; }
                else if (labLineIdx == 1) {
                    std::snprintf(dynamicLineBuf, sizeof(dynamicLineBuf), "You may now exit and continue your journey to Pal Park in your %s!", ndsGameTitle[ndsIdx]);
                    lineText = dynamicLineBuf;
                    poseIdx = 1;
                }
                else if (labLineIdx == 2) {
                    std::snprintf(dynamicLineBuf, sizeof(dynamicLineBuf), "Remember. Your destination will be %s in %s.", ndsDestArea[ndsIdx], ndsGameTitle[ndsIdx]);
                    lineText = dynamicLineBuf;
                    poseIdx = 3;
                }
                else if (labLineIdx == 3) { lineText = "Your Pokemon are waiting for you, Trainer! Have a wonderful time at Pal Park!"; poseIdx = 8; }
                else if (labLineIdx == 4) { lineText = "Feel free to drop by my laboratory anytime if you've got more Pokemon to migrate!"; poseIdx = 1; }
                else { lineText = "Until next time, and happy gaming!"; poseIdx = 7; }
                break;
            }
            case LabScript::Script14Returning:
                if (labLineIdx == 0) { lineText = "Well, well! If it isn't my favorite Trainer! Welcome back to the laboratory!"; poseIdx = 1; }
                else { lineText = "Ready to send some more Pokemon on a journey through PKMigrate?"; poseIdx = 7; }
                break;
            case LabScript::Script14Yes:
                if (labLineIdx == 0) { lineText = "Excellent! I knew that this app would come in handy for a Trainer like you! haha!"; poseIdx = 6; }
                else { lineText = "Let me fire up my 3DS scanner and check your 3DS for available save files again..."; poseIdx = 5; }
                break;
            case LabScript::Script14ScanDone:
                if (labLineIdx == 0) { lineText = "Aha! There we are! I've found your save files!"; poseIdx = 4; }
                else if (labLineIdx == 1) { lineText = "Alright, Trainer! We've done this before, so let's not keep those Pokemon waiting!"; poseIdx = 7; }
                else { lineText = "Tell me, which games are we working with this time?"; poseIdx = 2; }
                break;
            case LabScript::Script14Later:
                lineText = "Not a problem, Trainer! My laboratory isn't going anywhere. Drop by whenever you're ready!"; poseIdx = 8; break;
        }

        // Pre-wrap dialogue across the full usable inner width (374px inside the 400px dialogue box)
        // so words fill up to the right edge while any overflowing whole word starts cleanly on the next line
        char wrappedBuf[256];
        wrapDialogueToWidth(lineText, wrappedBuf, sizeof(wrappedBuf), 374.0f, 0.54f);

        labFrame += 1.0f;
        // Fast typewriter reveal on 3DS (~135 chars/sec @ 60fps, authentic Pokemon Fast text speed)
        labTotalChars = std::strlen(wrappedBuf);
        if (labFrame >= 16.0f && !labTextDone) {
            labTypeTicks += 1.0f;
            size_t reveal = static_cast<size_t>(labTypeTicks * 2.25f);
            if (reveal > labTotalChars) reveal = labTotalChars;
            if (reveal > labVisibleChars) labVisibleChars = reveal;
            labTextDone = (labVisibleChars >= labTotalChars);
        }
        char shownBuf[256];
        size_t copyLen = labVisibleChars < (sizeof(shownBuf) - 1) ? labVisibleChars : (sizeof(shownBuf) - 1);
        std::memcpy(shownBuf, wrappedBuf, copyLen);
        shownBuf[copyLen] = '\0';

        if (labIsScanning()) {
            labScanTicks += 1.0f;
            // Wait until BOTH scanning completes AND Prof. PJ finishes speaking so dialogue is never cut off
            if (labScanTicks >= 95.0f && labTextDone) {
                labScanDoneHold += 1.0f;
                if (labScanDoneHold >= 34.0f) {
                    playDialogueSfx();
                    enterLabScript(labScript == LabScript::Script14Yes ? LabScript::Script14ScanDone : LabScript::Script7ScanResults);
                }
            }
        }
        if (labScript == LabScript::Script13Animating) {
            labTransferTicks += 1.0f;
            if (labTransferTicks >= 105.0f && labTextDone) {
                hasVisitedLab = true;
                playDialogueSfx();
                enterLabScript(LabScript::Script13Complete);
            }
        }

        float fadeIn = labFrame / 20.0f;
        if (fadeIn > 1.0f) fadeIn = 1.0f;
        u8 fadeAlpha = static_cast<u8>((1.0f - fadeIn) * 255.0f);
        if (labExiting) {
            labExitFrame += 1.0f;
            float fo = labExitFrame / 24.0f;
            if (fo > 1.0f) fo = 1.0f;
            u8 outA = static_cast<u8>(fo * 255.0f);
            if (outA > fadeAlpha) fadeAlpha = outA;
        }

        // Entrance animations: Prof. PJ slides smoothly from the right (then stays static),
        // and the glossy dialogue box + name tag + corner frames slide smoothly up from the bottom
        float profT = (labFrame - 4.0f) / 30.0f;
        if (profT < 0.0f) profT = 0.0f;
        if (profT > 1.0f) profT = 1.0f;
        float profEase = 1.0f - std::pow(1.0f - profT, 3.0f);
        float profX = 480.0f + (316.0f - 480.0f) * profEase;

        float dlgT = (labFrame - 8.0f) / 28.0f;
        if (dlgT < 0.0f) dlgT = 0.0f;
        if (dlgT > 1.0f) dlgT = 1.0f;
        float dlgEase = 1.0f - std::pow(1.0f - dlgT, 3.0f);
        float dlgOffsetY = 92.0f * (1.0f - dlgEase);

        float arrowBob = std::sin(labFrame * 0.12f) * 1.5f;

        bool hasTopChoiceWindow = labTextDone && (
            (labScript == LabScript::Script5Begin && labLineIdx == 1) ||
            (labScript == LabScript::Script10ConfirmGames && labLineIdx == 1) ||
            (labScript == LabScript::Script13ConfirmPokemon && labLineIdx == 0) ||
            (labScript == LabScript::Script14Returning && labLineIdx == 1)
        );
        bool hasBottomGamePicker = labTextDone && (
            (labScript == LabScript::Script8SelectGba && labLineIdx == 0) ||
            (labScript == LabScript::Script9SelectNds && labLineIdx == 1)
        );

        // TOP SCREEN: Always Prof. PJ's Library Lab UI (including during Script 13 migration transfer)
        C2D_TargetClear(topTarget, C2D_Color32(9, 13, 22, 255));
        C2D_SceneBegin(topTarget);
        {
            if (labBgSheet && C2D_SpriteSheetCount(labBgSheet) > IDX_LAB_BG_HD) {
                C2D_DrawSprite(&sprLabBg);
            }
            if (labPortraitsSheet && C2D_SpriteSheetCount(labPortraitsSheet) >= COUNT_LAB_PORTRAITS) {
                C2D_SpriteSetPos(&sprProfPoses[poseIdx % 12], profX, 223.0f);
                C2D_DrawSprite(&sprProfPoses[poseIdx % 12]);
            }
            if (labSheet && C2D_SpriteSheetCount(labSheet) >= COUNT_LAB_INTRO_SHEET) {
                C2D_SpriteSetPos(&sprDialogueBox, 0.0f, 174.0f + dlgOffsetY);
                C2D_DrawSprite(&sprDialogueBox);
                C2D_SpriteSetPos(&sprNameTag, 12.0f, 156.0f + dlgOffsetY);
                C2D_DrawSprite(&sprNameTag);
            }

            // Tight-Fit 9-Sliced Square Green Top-Screen Choice Window — red left arrow only, no highlight, no divider
            if (hasTopChoiceWindow && dialogueBuf && measureBuf) {
                const char* cLabels[2] = { "", "" };
                if (labScript == LabScript::Script5Begin) { cLabels[0] = "Let's go!"; cLabels[1] = "Care to explain it again?"; }
                else if (labScript == LabScript::Script10ConfirmGames) { cLabels[0] = "Yes! That's right!"; cLabels[1] = "No, let me change them."; }
                else if (labScript == LabScript::Script13ConfirmPokemon) { cLabels[0] = "Yes! Let's migrate!"; cLabels[1] = "No, let me pick again."; }
                else if (labScript == LabScript::Script14Returning) { cLabels[0] = "Yes! Let's do it!"; cLabels[1] = "Maybe later."; }

                constexpr float choiceScale = 0.41f;
                float maxTextW = 0.0f;
                float rowH = 14.0f;
                for (int i = 0; i < 2; ++i) {
                    C2D_TextBufClear(measureBuf);
                    C2D_Text measureTxt;
                    if (uiFont) C2D_TextFontParse(&measureTxt, uiFont, measureBuf, cLabels[i]);
                    else C2D_TextParse(&measureTxt, measureBuf, cLabels[i]);
                    float tw = 0.0f, th = 0.0f;
                    C2D_TextGetDimensions(&measureTxt, choiceScale, choiceScale, &tw, &th);
                    if (tw > maxTextW) maxTextW = tw;
                    if (th + 3.0f > rowH) rowH = th + 3.0f;
                }

                float boxW = maxTextW + 30.0f; // 10px left border + 10px arrow/gap + 10px right border
                if (boxW < 92.0f) boxW = 92.0f;
                if (boxW > 200.0f) boxW = 200.0f;
                float boxH = rowH * 2.0f + 16.0f; // tight 8px top + 8px bottom around both rows
                float boxX = 12.0f;
                float boxY = 138.0f - boxH;

                if (labSheet && C2D_SpriteSheetCount(labSheet) > IDX_LAB_CHOICE_FRAME) {
                    C2D_Image img = C2D_SpriteSheetGetImage(labSheet, IDX_LAB_CHOICE_FRAME);
                    float c = 11.0f;
                    if (c > boxW * 0.45f) c = boxW * 0.45f;
                    if (c > boxH * 0.45f) c = boxH * 0.45f;
                    constexpr float f = 48.0f / 256.0f;
                    float l = img.subtex->left, r = img.subtex->right;
                    float t = img.subtex->top,  b = img.subtex->bottom;
                    float us[4] = { l, l + (r - l) * f, l + (r - l) * (1.0f - f), r };
                    float vs[4] = { t, t + (b - t) * f, t + (b - t) * (1.0f - f), b };
                    float xs[4] = { boxX, boxX + c, boxX + boxW - c, boxX + boxW };
                    float ys[4] = { boxY, boxY + c, boxY + boxH - c, boxY + boxH };
                    for (int row = 0; row < 3; ++row) {
                        for (int col = 0; col < 3; ++col) {
                            float pw = xs[col + 1] - xs[col];
                            float ph = ys[row + 1] - ys[row];
                            if (pw <= 0.1f || ph <= 0.1f) continue;
                            Tex3DS_SubTexture sub{};
                            sub.width  = static_cast<u16>(pw > 1.0f ? pw : 1.0f);
                            sub.height = static_cast<u16>(ph > 1.0f ? ph : 1.0f);
                            sub.left   = us[col];
                            sub.right  = us[col + 1];
                            sub.top    = vs[row];
                            sub.bottom = vs[row + 1];
                            C2D_Image tile{ img.tex, &sub };
                            C2D_DrawImageAt(tile, xs[col], ys[row], 0.40f, nullptr,
                                pw / static_cast<float>(sub.width),
                                ph / static_cast<float>(sub.height));
                        }
                    }
                } else {
                    C2D_DrawRectSolid(boxX, boxY, 0.40f, boxW, boxH, C2D_Color32(216, 249, 214, 248));
                }

                for (int i = 0; i < 2; ++i) {
                    float ry = boxY + 8.5f + i * rowH;
                    bool active = (i == labChoiceCursor);
                    if (active) {
                        C2D_DrawTriangle(
                            boxX + 10.5f, ry + 2.5f, C2D_Color32(220, 38, 38, 255),
                            boxX + 10.5f, ry + 9.5f, C2D_Color32(220, 38, 38, 255),
                            boxX + 16.5f, ry + 6.0f, C2D_Color32(220, 38, 38, 255),
                            0.48f
                        );
                    }
                    C2D_Text optTxt;
                    if (uiFont) C2D_TextFontParse(&optTxt, uiFont, dialogueBuf, cLabels[i]);
                    else C2D_TextParse(&optTxt, dialogueBuf, cLabels[i]);
                    C2D_TextOptimize(&optTxt);
                    C2D_DrawText(&optTxt, C2D_WithColor, boxX + 20.0f, ry, 0.50f, choiceScale, choiceScale, C2D_Color32(5, 46, 22, 255));
                }
            }

            if (labTextDone && !labLineHasChoices() && !labIsScanning()) {
                C2D_DrawTriangle(
                    375.0f, 218.0f + dlgOffsetY + arrowBob, C2D_Color32(20, 83, 45, 255),
                    387.0f, 218.0f + dlgOffsetY + arrowBob, C2D_Color32(20, 83, 45, 255),
                    381.0f, 227.0f + dlgOffsetY + arrowBob, C2D_Color32(20, 83, 45, 255),
                    0.55f
                );
                C2D_DrawTriangle(
                    376.5f, 219.0f + dlgOffsetY + arrowBob, C2D_Color32(250, 204, 21, 255),
                    385.5f, 219.0f + dlgOffsetY + arrowBob, C2D_Color32(250, 204, 21, 255),
                    381.0f, 225.5f + dlgOffsetY + arrowBob, C2D_Color32(250, 204, 21, 255),
                    0.56f
                );
            }
            if (dialogueBuf) {
                C2D_Text nameTxt, bodyTxt;
                constexpr float bodyScale = 0.54f;
                float bodyY = 182.0f + dlgOffsetY;
                if (uiFont) {
                    C2D_TextFontParse(&nameTxt, uiFont, dialogueBuf, "Prof. PJ");
                    C2D_TextFontParse(&bodyTxt, uiFont, dialogueBuf, shownBuf);
                } else {
                    C2D_TextParse(&nameTxt, dialogueBuf, "Prof. PJ");
                    C2D_TextParse(&bodyTxt, dialogueBuf, shownBuf);
                }
                C2D_TextOptimize(&nameTxt);
                C2D_DrawText(&nameTxt, C2D_WithColor, 26.0f, 157.0f + dlgOffsetY, 0.5f, 0.54f, 0.54f, CLR_WHITE);

                if (copyLen > 0) {
                    C2D_TextOptimize(&bodyTxt);
                    C2D_DrawText(&bodyTxt, C2D_WithColor, 13.0f, bodyY, 0.5f, bodyScale, bodyScale, C2D_Color32(15, 23, 42, 255));
                }
            }
        }
        if (fadeAlpha > 0) {
            C2D_DrawRectSolid(0.0f, 0.0f, 0.9f, TOP_W, TOP_H, C2D_Color32(9, 13, 22, fadeAlpha));
        }

        // BOTTOM SCREEN: Plain Green Scanline Poké Ball Graphic + Scanner / Touch Game Pickers
        C2D_TargetClear(botTarget, C2D_Color32(9, 13, 22, 255));
        C2D_SceneBegin(botTarget);
        if (labSheet) {
            C2D_DrawSprite(&sprBotScanlines);
        }
        if (labIsScanning()) {
            // Rotating Poké Ball centered directly over the backdrop green Poké Ball design (160, 120)
            if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) > 13) {
                C2D_SpriteSetPos(&sprLoadingPokeball, BOT_W * 0.5f, BOT_H * 0.5f);
                C2D_SpriteSetScale(&sprLoadingPokeball, 1.0f, 1.0f);
                C2D_SpriteSetRotation(&sprLoadingPokeball, labScanTicks * 0.11f);
                C2D_DrawSprite(&sprLoadingPokeball);
            } else {
                C2D_DrawCircleSolid(BOT_W * 0.5f, BOT_H * 0.5f, 0.35f, 24.0f, C2D_Color32(220, 38, 38, 255));
                C2D_DrawCircleSolid(BOT_W * 0.5f, BOT_H * 0.5f, 0.38f, 8.0f, CLR_WHITE);
            }
            if (dialogueBuf) {
                const char* scanCaption = "scanning game save files...";
                constexpr float capScale = 0.52f;
                float capW = measureTextWidth(scanCaption, capScale);
                float capX = (BOT_W - capW) * 0.5f;
                float capY = 166.0f;
                u8 pulseAlpha = static_cast<u8>(220.0f + 35.0f * std::sin(labScanTicks * 0.10f));
                C2D_Text capTxt;
                if (uiFont) C2D_TextFontParse(&capTxt, uiFont, dialogueBuf, scanCaption);
                else C2D_TextParse(&capTxt, dialogueBuf, scanCaption);
                C2D_TextOptimize(&capTxt);
                u32 outlineClr = C2D_Color32(5, 46, 22, 235);
                C2D_DrawText(&capTxt, C2D_WithColor, capX - 1.0f, capY,        0.38f, capScale, capScale, outlineClr);
                C2D_DrawText(&capTxt, C2D_WithColor, capX + 1.0f, capY,        0.38f, capScale, capScale, outlineClr);
                C2D_DrawText(&capTxt, C2D_WithColor, capX,        capY - 1.0f, 0.38f, capScale, capScale, outlineClr);
                C2D_DrawText(&capTxt, C2D_WithColor, capX,        capY + 1.0f, 0.38f, capScale, capScale, outlineClr);
                C2D_DrawText(&capTxt, C2D_WithColor, capX,        capY,        0.40f, capScale, capScale, C2D_Color32(255, 255, 255, pulseAlpha));
            }
        } else if (labScript == LabScript::Script13ConfirmPokemon || labScript == LabScript::Script13Launch) {
            // Borderless 3x2 Uploaded Poké Ball Background + Uploaded Pokémon Sprites (pokemon_sprites.t3x) + Names Underneath
            for (int i = 0; i < 6; ++i) {
                int col = i % 3;
                int row = i / 3;
                float cx = 64.0f + static_cast<float>(col) * 96.0f;
                float cy = 68.0f + static_cast<float>(row) * 90.0f;
                if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 21) {
                    C2D_SpriteSetPos(&sprPokeballMedallion, cx, cy);
                    C2D_SpriteSetScale(&sprPokeballMedallion, 1.0f, 1.0f);
                    C2D_DrawSprite(&sprPokeballMedallion);
                }
                u16 dex = stagedPreviewDex[i];
                if (pokemonSheet && dex >= 1 && static_cast<size_t>(dex - 1) < C2D_SpriteSheetCount(pokemonSheet)) {
                    C2D_Sprite monSpr;
                    C2D_SpriteFromSheet(&monSpr, pokemonSheet, static_cast<size_t>(dex - 1));
                    C2D_SpriteSetCenter(&monSpr, 0.5f, 0.5f);
                    C2D_SpriteSetPos(&monSpr, cx, cy);
                    C2D_SpriteSetScale(&monSpr, 1.45f, 1.45f);
                    C2D_DrawSprite(&monSpr);
                }
                if (dialogueBuf) {
                    constexpr float nameScale = 0.42f;
                    float nw = measureTextWidth(stagedPreviewNames[i], nameScale);
                    float nx = cx - nw * 0.5f;
                    float ny = cy + 30.0f;
                    C2D_Text nameTxt;
                    if (uiFont) C2D_TextFontParse(&nameTxt, uiFont, dialogueBuf, stagedPreviewNames[i]);
                    else C2D_TextParse(&nameTxt, dialogueBuf, stagedPreviewNames[i]);
                    C2D_TextOptimize(&nameTxt);
                    u32 outClr = C2D_Color32(5, 46, 22, 235);
                    C2D_DrawText(&nameTxt, C2D_WithColor, nx - 1.0f, ny,        0.38f, nameScale, nameScale, outClr);
                    C2D_DrawText(&nameTxt, C2D_WithColor, nx + 1.0f, ny,        0.38f, nameScale, nameScale, outClr);
                    C2D_DrawText(&nameTxt, C2D_WithColor, nx,        ny - 1.0f, 0.38f, nameScale, nameScale, outClr);
                    C2D_DrawText(&nameTxt, C2D_WithColor, nx,        ny + 1.0f, 0.38f, nameScale, nameScale, outClr);
                    C2D_DrawText(&nameTxt, C2D_WithColor, nx,        ny,        0.40f, nameScale, nameScale, CLR_WHITE);
                }
            }
        } else if (labScript == LabScript::Script13Animating) {
            // 6 Poké Balls + Uploaded Pokémon Sprites + Names Disappear / Fade Out In Place with Hardware Flash Ring
            for (int i = 0; i < 6; ++i) {
                int col = i % 3;
                int row = i / 3;
                float cx = 64.0f + static_cast<float>(col) * 96.0f;
                float cy = 68.0f + static_cast<float>(row) * 90.0f;
                float startTick = static_cast<float>(i) * 6.0f;
                float t = (labTransferTicks - startTick) / 48.0f;
                if (t < 0.0f) t = 0.0f;
                if (t < 1.0f) {
                    float shrinkScale = (t < 0.25f) ? (1.0f + 0.12f * (t / 0.25f)) : (1.12f * (1.0f - (t - 0.25f) / 0.75f));
                    if (shrinkScale < 0.05f) shrinkScale = 0.05f;
                    float alpha = 1.0f - t;
                    u8 aByte = static_cast<u8>(alpha * 255.0f);
                    C2D_ImageTint vTint;
                    C2D_AlphaImageTint(&vTint, alpha);

                    if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 21) {
                        float ringScale = 0.45f + t * 0.95f;
                        C2D_ImageTint rTint;
                        C2D_AlphaImageTint(&rTint, std::sin(t * 3.14159f) * 0.92f);
                        C2D_SpriteSetPos(&sprTransferVanishRing, cx, cy);
                        C2D_SpriteSetScale(&sprTransferVanishRing, ringScale, ringScale);
                        C2D_SpriteSetRotation(&sprTransferVanishRing, t * 1.1f);
                        C2D_DrawSpriteTinted(&sprTransferVanishRing, &rTint);

                        C2D_SpriteSetPos(&sprPokeballMedallion, cx, cy);
                        C2D_SpriteSetScale(&sprPokeballMedallion, shrinkScale, shrinkScale);
                        C2D_DrawSpriteTinted(&sprPokeballMedallion, &vTint);
                    }
                    u16 dex = stagedPreviewDex[i];
                    if (pokemonSheet && dex >= 1 && static_cast<size_t>(dex - 1) < C2D_SpriteSheetCount(pokemonSheet)) {
                        C2D_Sprite monSpr;
                        C2D_SpriteFromSheet(&monSpr, pokemonSheet, static_cast<size_t>(dex - 1));
                        C2D_SpriteSetCenter(&monSpr, 0.5f, 0.5f);
                        C2D_SpriteSetPos(&monSpr, cx, cy);
                        C2D_SpriteSetScale(&monSpr, shrinkScale * 1.45f, shrinkScale * 1.45f);
                        C2D_DrawSpriteTinted(&monSpr, &vTint);
                    }
                    if (dialogueBuf && aByte > 4) {
                        constexpr float nameScale = 0.42f;
                        float nw = measureTextWidth(stagedPreviewNames[i], nameScale);
                        float nx = cx - nw * 0.5f;
                        float ny = cy + 30.0f;
                        C2D_Text nameTxt;
                        if (uiFont) C2D_TextFontParse(&nameTxt, uiFont, dialogueBuf, stagedPreviewNames[i]);
                        else C2D_TextParse(&nameTxt, dialogueBuf, stagedPreviewNames[i]);
                        C2D_TextOptimize(&nameTxt);
                        u32 outClr = C2D_Color32(5, 46, 22, static_cast<u8>((aByte * 235) / 255));
                        u32 txtClr = C2D_Color32(255, 255, 255, aByte);
                        C2D_DrawText(&nameTxt, C2D_WithColor, nx - 1.0f, ny,        0.38f, nameScale, nameScale, outClr);
                        C2D_DrawText(&nameTxt, C2D_WithColor, nx + 1.0f, ny,        0.38f, nameScale, nameScale, outClr);
                        C2D_DrawText(&nameTxt, C2D_WithColor, nx,        ny - 1.0f, 0.38f, nameScale, nameScale, outClr);
                        C2D_DrawText(&nameTxt, C2D_WithColor, nx,        ny + 1.0f, 0.38f, nameScale, nameScale, outClr);
                        C2D_DrawText(&nameTxt, C2D_WithColor, nx,        ny,        0.40f, nameScale, nameScale, txtClr);
                    }
                }
            }
        } else if (hasBottomGamePicker && dialogueBuf) {
            bool isNds = (labScript == LabScript::Script9SelectNds);
            int total = isNds ? (ndsCount > 0 ? ndsCount : 1) : (gbaCount > 0 ? gbaCount : 1);
            int safeCur = (labChoiceCursor >= 0 && labChoiceCursor < total) ? labChoiceCursor : 0;

            labPickerTicks += 1.0f;
            if (labBoxSlideTicks < 14.0f) labBoxSlideTicks += 1.0f;
            if (labLeftArrowPressTicks > 0.0f) labLeftArrowPressTicks -= 1.0f;
            if (labRightArrowPressTicks > 0.0f) labRightArrowPressTicks -= 1.0f;

            // 1. Select GBA / NDS Banner: Slide Down from Top (32 frames) -> Gentle Up/Down Float
            float bannerT = labPickerTicks / 32.0f;
            if (bannerT > 1.0f) bannerT = 1.0f;
            float bannerEase = 1.0f - std::pow(1.0f - bannerT, 3.0f);
            float bannerY = -52.0f + (8.0f - (-52.0f)) * bannerEase;
            if (bannerT >= 1.0f) {
                bannerY += std::sin((labPickerTicks - 32.0f) * 0.06f) * 2.5f;
            }
            size_t bannerIdx = isNds ? 12 : 11;
            if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) > bannerIdx) {
                C2D_Image bannerImg = C2D_SpriteSheetGetImage(boxartSheet, bannerIdx);
                float bw = 292.0f;
                float scale = bw / static_cast<float>(bannerImg.subtex->width);
                float bxBanner = (BOT_W - bw) * 0.5f;
                C2D_ImageTint bannerTint;
                C2D_AlphaImageTint(&bannerTint, bannerEase);
                C2D_DrawImageAt(bannerImg, bxBanner, bannerY, 0.35f, &bannerTint, scale, scale);
            }

            // 2. Edge-Anchored Left & Right Arrow PNG Assets: Slide-In + Idle Nudge + Press Pop
            float arrowT = (labPickerTicks - 4.0f) / 22.0f;
            if (arrowT < 0.0f) arrowT = 0.0f;
            if (arrowT > 1.0f) arrowT = 1.0f;
            float arrowEase = 1.0f - std::pow(1.0f - arrowT, 3.0f);
            float arrowNudge = (arrowT >= 1.0f) ? (std::sin((labPickerTicks - 26.0f) * 0.085f) * 1.5f) : 0.0f;
            float leftScale = 1.0f - 0.13f * std::sin((labLeftArrowPressTicks / 10.0f) * 3.14159f);
            float rightScale = 1.0f - 0.13f * std::sin((labRightArrowPressTicks / 10.0f) * 3.14159f);
            float leftCx = -20.0f + (20.0f - (-20.0f)) * arrowEase - arrowNudge;
            float rightCx = (BOT_W + 20.0f) + ((BOT_W - 20.0f) - (BOT_W + 20.0f)) * arrowEase + arrowNudge;

            if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 16) {
                C2D_ImageTint arrowTint;
                C2D_AlphaImageTint(&arrowTint, arrowEase);
                C2D_SpriteSetPos(&sprPickerArrowLeft, leftCx, 112.0f);
                C2D_SpriteSetScale(&sprPickerArrowLeft, leftScale, leftScale);
                C2D_DrawSpriteTinted(&sprPickerArrowLeft, &arrowTint);

                C2D_SpriteSetPos(&sprPickerArrowRight, rightCx, 112.0f);
                C2D_SpriteSetScale(&sprPickerArrowRight, rightScale, rightScale);
                C2D_DrawSpriteTinted(&sprPickerArrowRight, &arrowTint);
            } else {
                C2D_DrawRectSolid(leftCx - 14.0f, 84.0f, 0.32f, 28.0f, 56.0f, C2D_Color32(6, 78, 59, 232));
                C2D_DrawRectSolid(rightCx - 14.0f, 84.0f, 0.32f, 28.0f, 56.0f, C2D_Color32(6, 78, 59, 232));
            }

            // 3. Enlarged Centered Square Boxart Card: Entrance Pop + Directional Switch Slide + Pulsing Lime Ring
            float popT = (labPickerTicks - 6.0f) / 22.0f;
            if (popT < 0.0f) popT = 0.0f;
            if (popT > 1.0f) popT = 1.0f;
            float popEase = 1.0f - std::pow(1.0f - popT, 3.0f);

            float slideT = labBoxSlideTicks / 14.0f;
            if (slideT > 1.0f) slideT = 1.0f;
            float slideEase = 1.0f - std::pow(1.0f - slideT, 3.0f);

            float cardScale = (labBoxSlideDir == 0) ? (0.82f + 0.18f * popEase) : (0.90f + 0.10f * slideEase);
            float cardOffsetX = (labBoxSlideDir != 0) ? (static_cast<float>(labBoxSlideDir) * 26.0f * (1.0f - slideEase)) : 0.0f;
            float bSize = 110.0f * cardScale;
            float bx = (BOT_W - bSize) * 0.5f + cardOffsetX;
            float by = 113.0f - bSize * 0.5f;
            size_t sheetIdx = static_cast<size_t>(isNds ? ndsBoxartIdx[safeCur] : gbaBoxartIdx[safeCur]);

            // Pulsing active lime + crisp white frame
            float ringPulse = 3.5f + 1.5f * (0.5f + 0.5f * std::sin(labPickerTicks * 0.09f));
            C2D_DrawRectSolid(bx - ringPulse, by - ringPulse, 0.31f, bSize + ringPulse * 2.0f, bSize + ringPulse * 2.0f, C2D_Color32(190, 242, 100, 248));
            C2D_DrawRectSolid(bx - 2.0f, by - 2.0f, 0.32f, bSize + 4.0f, bSize + 4.0f, CLR_WHITE);

            if (boxartSheet && sheetIdx < C2D_SpriteSheetCount(boxartSheet)) {
                C2D_Image coverImg = C2D_SpriteSheetGetImage(boxartSheet, sheetIdx);
                float sx = bSize / static_cast<float>(coverImg.subtex->width);
                float sy = bSize / static_cast<float>(coverImg.subtex->height);
                C2D_DrawImageAt(coverImg, bx, by, 0.36f, nullptr, sx, sy);
            } else {
                C2D_DrawRectSolid(bx, by, 0.36f, bSize, bSize, C2D_Color32(22, 101, 52, 255));
            }

            // Locked / Pal Park Full ribbon on NDS save cards
            if (isNds && safeCur >= 0 && safeCur < 5 && !ndsRequirementsMet[safeCur]) {
                C2D_DrawRectSolid(bx, by + bSize - 18.0f, 0.42f, bSize, 18.0f, C2D_Color32(217, 119, 6, 238));
                C2D_Text lockTxt;
                if (uiFont) C2D_TextFontParse(&lockTxt, uiFont, dialogueBuf, "LOCKED");
                else C2D_TextParse(&lockTxt, dialogueBuf, "LOCKED");
                C2D_TextOptimize(&lockTxt);
                C2D_DrawText(&lockTxt, C2D_WithColor, bx + bSize * 0.28f, by + bSize - 15.0f, 0.45f, 0.38f, 0.38f, CLR_WHITE);
            } else if (isNds && safeCur >= 0 && safeCur < 5 && ndsPalParkOccupied[safeCur]) {
                C2D_DrawRectSolid(bx, by + bSize - 18.0f, 0.42f, bSize, 18.0f, C2D_Color32(225, 29, 72, 238));
                C2D_Text fullTxt;
                if (uiFont) C2D_TextFontParse(&fullTxt, uiFont, dialogueBuf, "PAL PARK FULL");
                else C2D_TextParse(&fullTxt, dialogueBuf, "PAL PARK FULL");
                C2D_TextOptimize(&fullTxt);
                C2D_DrawText(&fullTxt, C2D_WithColor, bx + 11.0f, by + bSize - 15.0f, 0.45f, 0.36f, 0.36f, CLR_WHITE);
            }

            // Red "A" badge PNG asset in top-right corner of the boxart card
            if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 17) {
                C2D_SpriteSetPos(&sprPickerBadgeA, bx + bSize - 13.0f, by + 12.0f);
                C2D_SpriteSetScale(&sprPickerBadgeA, cardScale, cardScale);
                C2D_DrawSprite(&sprPickerBadgeA);
            }

            // 4. Compact Fit White Pill sized tightly around enlarged OT | ID No. text (rises in gently)
            float pillRiseY = 14.0f * (1.0f - popEase);
            const char* curOtId = isNds ? ndsOtId[safeCur] : gbaOtId[safeCur];
            constexpr float otScale = 0.58f;
            float otW = measureTextWidth(curOtId, otScale);
            float pillW = otW + 22.0f;
            if (pillW > 292.0f) pillW = 292.0f;
            float pillX = (BOT_W - pillW) * 0.5f;
            float otX = (BOT_W - otW) * 0.5f;
            C2D_DrawRectSolid(pillX, 176.0f + pillRiseY, 0.30f, pillW, 26.0f, C2D_Color32(255, 255, 255, 240));
            C2D_Text otTxt;
            if (uiFont) C2D_TextFontParse(&otTxt, uiFont, dialogueBuf, curOtId);
            else C2D_TextParse(&otTxt, dialogueBuf, curOtId);
            C2D_TextOptimize(&otTxt);
            C2D_DrawText(&otTxt, C2D_WithColor, otX, 180.0f + pillRiseY, 0.36f, otScale, otScale, C2D_Color32(15, 23, 42, 255));

            // Dynamic Centered Pagination Indicator Dots
            float dotsStartX = BOT_W * 0.5f - static_cast<float>(total - 1) * 6.0f;
            for (int d = 0; d < total; ++d) {
                float dx = dotsStartX + static_cast<float>(d) * 12.0f;
                bool isSel = (d == safeCur);
                C2D_DrawCircleSolid(dx, 212.0f, 0.35f, isSel ? 3.5f : 2.2f,
                    isSel ? C2D_Color32(190, 242, 100, 255) : C2D_Color32(255, 255, 255, 110));
            }
        } else if (labScript == LabScript::Script10ConfirmGames && labLineIdx == 1 && labTextDone) {
            // Selected Migration Route — Slide-Down/Floating Banner + Enlarged Centered Boxarts (No White Card) + Bopping Red Arrow
            labRouteTicks += 1.0f;
            int gbaIdx = (selectedGbaIdx >= 0 && selectedGbaIdx < gbaCount && selectedGbaIdx < 5) ? selectedGbaIdx : 0;
            int ndsIdx = (selectedNdsIdx >= 0 && selectedNdsIdx < ndsCount && selectedNdsIdx < 5) ? selectedNdsIdx : 0;

            // 1. Selected Migration Route Banner (sheet index 17): Slide Down from Top (32 frames) -> Gentle Float
            float bannerT = labRouteTicks / 32.0f;
            if (bannerT > 1.0f) bannerT = 1.0f;
            float bannerEase = 1.0f - std::pow(1.0f - bannerT, 3.0f);
            float bannerY = -52.0f + (14.0f - (-52.0f)) * bannerEase;
            if (bannerT >= 1.0f) {
                bannerY += std::sin((labRouteTicks - 32.0f) * 0.06f) * 2.5f;
            }
            if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) > 17) {
                C2D_Image routeBanner = C2D_SpriteSheetGetImage(boxartSheet, 17);
                float bw = 292.0f;
                float scale = bw / static_cast<float>(routeBanner.subtex->width);
                float bxBanner = (BOT_W - bw) * 0.5f;
                C2D_ImageTint bannerTint;
                C2D_AlphaImageTint(&bannerTint, bannerEase);
                C2D_DrawImageAt(routeBanner, bxBanner, bannerY, 0.35f, &bannerTint, scale, scale);
            }

            // 2. Enlarged Centered GBA & NDS Box Arts (104x104, centered around y = 142) with staggered spring pop-out
            auto springPopScale = [](float ticks, float delayFrames) -> float {
                float t = (ticks - delayFrames) / 26.0f;
                if (t <= 0.0f) return 0.0f;
                if (t >= 1.0f) return 1.0f;
                // Overshoot bounce: 0.25 -> 1.12 -> 0.97 -> 1.0
                if (t < 0.58f) {
                    float u = t / 0.58f;
                    float e = 1.0f - std::pow(1.0f - u, 3.0f);
                    return 0.25f + (1.12f - 0.25f) * e;
                } else if (t < 0.80f) {
                    float u = (t - 0.58f) / 0.22f;
                    return 1.12f - 0.15f * u;
                } else {
                    float u = (t - 0.80f) / 0.20f;
                    return 0.97f + 0.03f * u;
                }
            };
            float leftPop  = springPopScale(labRouteTicks, 5.0f);
            float arrowPop = springPopScale(labRouteTicks, 11.0f);
            float rightPop = springPopScale(labRouteTicks, 14.0f);

            float ringPulse = 3.2f + 1.3f * (0.5f + 0.5f * std::sin(labRouteTicks * 0.09f));
            float leftCx = 72.0f;
            float rightCx = 248.0f;
            float boxCy = 142.0f;

            if (leftPop > 0.01f) {
                float leftSize = 104.0f * leftPop;
                float leftX = leftCx - leftSize * 0.5f;
                float leftY = boxCy - leftSize * 0.5f;
                C2D_DrawRectSolid(leftX - ringPulse, leftY - ringPulse, 0.31f, leftSize + ringPulse * 2.0f, leftSize + ringPulse * 2.0f, C2D_Color32(190, 242, 100, 248));
                C2D_DrawRectSolid(leftX - 2.0f, leftY - 2.0f, 0.32f, leftSize + 4.0f, leftSize + 4.0f, CLR_WHITE);
                if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 10) {
                    C2D_Image gbaImg = C2D_SpriteSheetGetImage(boxartSheet, static_cast<size_t>(gbaBoxartIdx[gbaIdx]));
                    C2D_DrawImageAt(gbaImg, leftX, leftY, 0.36f, nullptr, leftSize / static_cast<float>(gbaImg.subtex->width), leftSize / static_cast<float>(gbaImg.subtex->height));
                }
            }

            if (rightPop > 0.01f) {
                float rightSize = 104.0f * rightPop;
                float rightX = rightCx - rightSize * 0.5f;
                float rightY = boxCy - rightSize * 0.5f;
                C2D_DrawRectSolid(rightX - ringPulse, rightY - ringPulse, 0.31f, rightSize + ringPulse * 2.0f, rightSize + ringPulse * 2.0f, C2D_Color32(190, 242, 100, 248));
                C2D_DrawRectSolid(rightX - 2.0f, rightY - 2.0f, 0.32f, rightSize + 4.0f, rightSize + 4.0f, CLR_WHITE);
                if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 10) {
                    C2D_Image ndsImg = C2D_SpriteSheetGetImage(boxartSheet, static_cast<size_t>(ndsBoxartIdx[ndsIdx]));
                    C2D_DrawImageAt(ndsImg, rightX, rightY, 0.36f, nullptr, rightSize / static_cast<float>(ndsImg.subtex->width), rightSize / static_cast<float>(ndsImg.subtex->height));
                }
            }

            // 3. Pop-In + Bopping Pixel-Art Red Arrow centered between GBA & NDS boxes (sheet index 10)
            if (arrowPop > 0.01f) {
                float bopWave = 0.5f + 0.5f * std::sin(labRouteTicks * 0.14f);
                float bop = bopWave * bopWave;
                float arrowX = BOT_W * 0.5f - 1.0f + ((labRouteTicks > 36.0f) ? (bop * 5.0f) : 0.0f);
                float arrowScale = arrowPop * (1.0f + ((labRouteTicks > 36.0f) ? (bop * 0.10f) : 0.0f));
                if (boxartSheet && C2D_SpriteSheetCount(boxartSheet) >= 17) {
                    C2D_SpriteSetPos(&sprRouteRedArrow, arrowX, boxCy);
                    C2D_SpriteSetScale(&sprRouteRedArrow, arrowScale, arrowScale);
                    C2D_DrawSprite(&sprRouteRedArrow);
                } else {
                    C2D_DrawRectSolid(arrowX - 18.0f * arrowPop, boxCy - 4.0f * arrowPop, 0.38f, 22.0f * arrowPop, 8.0f * arrowPop, C2D_Color32(227, 25, 25, 255));
                }
            }
        }
        if (fadeAlpha > 0) {
            C2D_DrawRectSolid(0.0f, 0.0f, 0.9f, BOT_W, BOT_H, C2D_Color32(9, 13, 22, fadeAlpha));
        }
    }

    // --- STAGE 3: OFFICIAL PAL PARK 6x5 PC BOX PICKER (LEFT) + 6 STAGGERED SELECTION BOXES (RIGHT) ---
    // Top Screen keeps Prof. PJ's Library Lab UI live with contextual commentary!
    void drawBottomBoxPicker(const BoxCellPreview grid[30], int focusedSlot, int stagedCount, const u16 stagedDexList[6], int activeBox) {
        pickerFrame += 1.0f;
        float wave1T = std::fmod(pickerFrame, 60.0f) / 60.0f;
        float wave2T = std::fmod(pickerFrame + 30.0f, 60.0f) / 60.0f;
        float cursorBob = std::sin(pickerFrame * 0.14f) * 2.0f;

        // Official Gen 4 Pal Park migration frame backdrop (magenta-pink by default)
        C2D_TargetClear(botTarget, CLR_FRAME);
        C2D_SceneBegin(botTarget);
        for (int ty = 0; ty < BOT_H; ty += 16) {
            for (int tx = 0; tx < BOT_W; tx += 16) {
                if (((tx / 16) + (ty / 16)) % 2 == 0) {
                    C2D_DrawRectSolid(static_cast<float>(tx), static_cast<float>(ty), 0.04f, 16.0f, 16.0f, C2D_Color32(255, 255, 255, 16));
                }
            }
        }

        // Left: Official Pal Park turquoise-teal arrows + warm golden-cream Box Name Header (x: 8..208, y: 6..28)
        if (boxPickerSheet) {
            C2D_DrawSprite(&sprBoxPrev);
            C2D_DrawSprite(&sprBoxNext);
        } else {
            C2D_DrawRectSolid(8.0f, 6.0f, 0.1f, 24.0f, 22.0f, CLR_TEAL);
            C2D_DrawRectSolid(184.0f, 6.0f, 0.1f, 24.0f, 22.0f, CLR_TEAL);
        }
        C2D_DrawRectSolid(34.0f, 6.0f, 0.10f, 148.0f, 22.0f, C2D_Color32(15, 23, 42, 160));
        C2D_DrawRectSolid(35.0f, 7.0f, 0.11f, 146.0f, 20.0f, C2D_Color32(255, 247, 219, 255));
        C2D_DrawRectSolid(36.0f, 8.0f, 0.12f, 144.0f, 18.0f, C2D_Color32(245, 223, 166, 255));
        if (dialogueBuf) {
            char boxTitle[24];
            std::snprintf(boxTitle, sizeof(boxTitle), "BOX %d", activeBox + 1);
            constexpr float boxScale = 0.46f;
            float bw = measureTextWidth(boxTitle, boxScale);
            float bx = 36.0f + (144.0f - bw) * 0.5f;
            C2D_Text boxTxt;
            if (uiFont) C2D_TextFontParse(&boxTxt, uiFont, dialogueBuf, boxTitle);
            else C2D_TextParse(&boxTxt, dialogueBuf, boxTitle);
            C2D_TextOptimize(&boxTxt);
            C2D_DrawText(&boxTxt, C2D_WithColor, bx, 10.0f, 0.25f, boxScale, boxScale, C2D_Color32(51, 35, 16, 255));
        }

        // Left: Official Pal Park golden-cream 6x5 PC Box Tray framed by crisp white 2px border
        C2D_DrawRectSolid(7.0f, 31.0f, 0.08f, 198.0f, 176.0f, C2D_Color32(15, 23, 42, 150));
        C2D_DrawRectSolid(8.0f, 32.0f, 0.09f, 196.0f, 174.0f, CLR_WHITE);
        C2D_DrawRectSolid(10.0f, 34.0f, 0.10f, 192.0f, 170.0f, CLR_TRAY);

        // 6x5 PC Box Grid (32x34 px per slot)
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 6; ++c) {
                int idx = r * 6 + c;
                float cx = 10.0f + c * 32.0f;
                float cy = 34.0f + r * 34.0f;
                if (idx == focusedSlot) {
                    C2D_DrawRectSolid(cx + 1.0f, cy + 1.0f, 0.12f, 30.0f, 32.0f, C2D_Color32(255, 255, 255, 105));
                }
                if (grid[idx].occupied) {
                    if (grid[idx].ringed) {
                        // Official Pal Park pulsing concentric crimson signal rings (hardware sprite @ 60fps)
                        if (boxPickerSheet) {
                            C2D_ImageTint t1, t2;
                            C2D_AlphaImageTint(&t1, (1.0f - wave1T) * 0.92f);
                            C2D_SpriteSetPos(&sprBoxSignalRing, cx + 16.0f, cy + 17.0f);
                            C2D_SpriteSetScale(&sprBoxSignalRing, 0.55f + wave1T * 0.65f, 0.55f + wave1T * 0.65f);
                            C2D_DrawSpriteTinted(&sprBoxSignalRing, &t1);

                            C2D_AlphaImageTint(&t2, (1.0f - wave2T) * 0.80f);
                            C2D_SpriteSetScale(&sprBoxSignalRing, 0.55f + wave2T * 0.65f, 0.55f + wave2T * 0.65f);
                            C2D_DrawSpriteTinted(&sprBoxSignalRing, &t2);
                        } else {
                            u8 pulseAlpha = static_cast<u8>((1.0f - wave1T) * 220.0f);
                            C2D_DrawCircleSolid(cx + 16.0f, cy + 17.0f, 0.18f, 7.0f + wave1T * 10.0f, C2D_Color32(239, 68, 68, pulseAlpha));
                            C2D_DrawCircleSolid(cx + 16.0f, cy + 17.0f, 0.20f, 12.5f, C2D_Color32(220, 38, 38, 195));
                            C2D_DrawCircleSolid(cx + 16.0f, cy + 17.0f, 0.21f, 9.5f, CLR_TRAY);
                        }
                    }
                    if (pokemonSheet) {
                        size_t sprCount = C2D_SpriteSheetCount(pokemonSheet);
                        size_t sprIdx = (grid[idx].species >= 1 && static_cast<size_t>(grid[idx].species - 1) < sprCount)
                            ? static_cast<size_t>(grid[idx].species - 1)
                            : (sprCount > 404 ? 404 : 0);
                        C2D_Sprite monSpr;
                        C2D_SpriteFromSheet(&monSpr, pokemonSheet, sprIdx);
                        C2D_SpriteSetCenter(&monSpr, 0.5f, 0.5f);
                        C2D_SpriteSetPos(&monSpr, cx + 16.0f, cy + 16.0f);
                        C2D_SpriteSetScale(&monSpr, 0.80f, 0.80f);
                        C2D_DrawSprite(&monSpr);
                    }
                }
                if (idx == focusedSlot) {
                    // Bobbing red pointer cursor asset (top-left tip pointing into the focused slot)
                    if (boxPickerSheet) {
                        C2D_SpriteSetPos(&sprBoxCursor, cx + 18.0f, cy + 14.0f + cursorBob);
                        C2D_DrawSprite(&sprBoxCursor);
                    } else {
                        C2D_DrawTriangle(
                            cx + 28.0f, cy + 2.0f + cursorBob, C2D_Color32(220, 38, 38, 255),
                            cx + 19.0f, cy + 11.0f + cursorBob, C2D_Color32(220, 38, 38, 255),
                            cx + 26.0f, cy + 9.0f + cursorBob, C2D_Color32(248, 113, 113, 255),
                            0.35f
                        );
                    }
                }
            }
        }

        // Bottom-left official Pal Park steel-slate focused Pokémon readout strip with turquoise accent
        C2D_DrawRectSolid(8.0f, 212.0f, 0.14f, 198.0f, 22.0f, CLR_INFOBAR);
        C2D_DrawRectSolid(8.0f, 212.0f, 0.16f, 4.0f, 22.0f, CLR_TEAL);
        if (dialogueBuf && focusedSlot >= 0 && focusedSlot < 30) {
            char infoLine[48];
            u32 infoClr = CLR_WHITE;
            const BoxCellPreview& curCell = grid[focusedSlot];
            if (curCell.occupied) {
                if (curCell.blocked) {
                    std::snprintf(infoLine, sizeof(infoLine), "%s [BLOCKED]", curCell.nick[0] ? curCell.nick : "POKEMON");
                    infoClr = C2D_Color32(253, 224, 71, 255);
                } else {
                    std::snprintf(infoLine, sizeof(infoLine), "#%03u %s Lv.%u", static_cast<unsigned>(curCell.species), curCell.nick[0] ? curCell.nick : "POKEMON", static_cast<unsigned>(curCell.level));
                }
            } else {
                std::snprintf(infoLine, sizeof(infoLine), "BOX %d  SLOT %d (EMPTY)", activeBox + 1, focusedSlot + 1);
                infoClr = C2D_Color32(203, 213, 225, 235);
            }
            C2D_Text infoTxt;
            if (uiFont) C2D_TextFontParse(&infoTxt, uiFont, dialogueBuf, infoLine);
            else C2D_TextParse(&infoTxt, dialogueBuf, infoLine);
            C2D_TextOptimize(&infoTxt);
            C2D_DrawText(&infoTxt, C2D_WithColor, 16.0f, 216.0f, 0.30f, 0.42f, 0.42f, infoClr);
        }

        // Right: 6 Staggered Official Pal Park Ivory / Turquoise-Teal-Bordered Selection Boxes (persists across all 14 boxes)
        for (int i = 0; i < 6; ++i) {
            int col = i % 2;
            int row = i / 2;
            float bx = (col == 0) ? 216.0f : 266.0f;
            float by = (col == 0 ? 26.0f : 42.0f) + row * 52.0f;
            if (boxPickerSheet) {
                C2D_SpriteSetPos(&sprBoxSlot, bx, by);
                C2D_DrawSprite(&sprBoxSlot);
            } else {
                C2D_DrawRectSolid(bx - 1.0f, by - 1.0f, 0.14f, 46.0f, 46.0f, C2D_Color32(255, 255, 255, 225));
                C2D_DrawRectSolid(bx, by, 0.16f, 44.0f, 44.0f, CLR_TEAL);
                C2D_DrawRectSolid(bx + 3.0f, by + 3.0f, 0.18f, 38.0f, 38.0f, CLR_WHITE);
            }
            if (i < stagedCount && stagedDexList && pokemonSheet) {
                uint16_t stagedDex = stagedDexList[i];
                size_t sprCount = C2D_SpriteSheetCount(pokemonSheet);
                size_t sprIdx = (stagedDex >= 1 && static_cast<size_t>(stagedDex - 1) < sprCount)
                    ? static_cast<size_t>(stagedDex - 1)
                    : (sprCount > 404 ? 404 : 0);
                C2D_Sprite monSpr;
                C2D_SpriteFromSheet(&monSpr, pokemonSheet, sprIdx);
                C2D_SpriteSetCenter(&monSpr, 0.5f, 0.5f);
                C2D_SpriteSetPos(&monSpr, bx + 22.0f, by + 22.0f);
                C2D_SpriteSetScale(&monSpr, 0.95f, 0.95f);
                C2D_DrawSprite(&monSpr);
            }
        }

        // Bottom-right MIGRATE / CLEAR button sprite + crisp label
        if (boxPickerSheet) {
            C2D_DrawSprite(stagedCount == 6 ? &sprBoxMigrate : &sprBoxClear);
        } else {
            C2D_DrawRectSolid(214.0f, 212.0f, 0.18f, 98.0f, 22.0f, stagedCount == 6 ? CLR_EMERALD : CLR_INFOBAR);
        }
        if (dialogueBuf) {
            C2D_Text btnTxt;
            const char* btnLabel = (stagedCount == 6) ? "MIGRATE" : "CLEAR";
            if (uiFont) C2D_TextFontParse(&btnTxt, uiFont, dialogueBuf, btnLabel);
            else C2D_TextParse(&btnTxt, dialogueBuf, btnLabel);
            C2D_TextOptimize(&btnTxt);
            C2D_DrawText(&btnTxt, C2D_WithColor, stagedCount == 6 ? 236.0f : 244.0f, 216.0f, 0.35f, 0.44f, 0.44f, CLR_WHITE);
        }

        // Native 3DS PC Monitor Power-On CRT Beam + Zoom-In Transition (44 frames @ 60fps)
        if (pcBootTicks < 44.0f) {
            pcBootTicks += 1.0f;
            if (pcBootTicks < 18.0f) {
                // Phase 1: Dark CRT monitor backdrop + horizontal scanline beam snapping wide then opening vertically
                C2D_DrawRectSolid(0.0f, 0.0f, 0.85f, BOT_W, BOT_H, C2D_Color32(5, 13, 12, 255));
                if (pcBootTicks < 10.0f) {
                    float t = pcBootTicks / 10.0f;
                    float ease = 1.0f - std::pow(1.0f - t, 3.0f);
                    float bw = 18.0f + (BOT_W - 18.0f) * ease;
                    float bh = 4.0f + 4.0f * ease;
                    float bx = (BOT_W - bw) * 0.5f;
                    float by = (BOT_H - bh) * 0.5f;
                    C2D_DrawRectSolid(bx, by - 4.0f, 0.88f, bw, bh + 8.0f, C2D_Color32(45, 212, 191, 120));
                    C2D_DrawRectSolid(bx, by,        0.90f, bw, bh,        C2D_Color32(240, 253, 250, 255));
                } else {
                    float t = (pcBootTicks - 10.0f) / 8.0f;
                    float ease = 1.0f - std::pow(1.0f - t, 3.0f);
                    float bh = 8.0f + (BOT_H - 8.0f) * ease;
                    float by = (BOT_H - bh) * 0.5f;
                    C2D_DrawRectSolid(0.0f, by, 0.90f, BOT_W, bh, C2D_Color32(204, 251, 241, 248));
                }
            } else {
                // Phase 2: Shrinking dark CRT bezel curtains (zoom-in reveal 76% -> 100%) + fading phosphor flash
                float t = (pcBootTicks - 18.0f) / 26.0f;
                if (t > 1.0f) t = 1.0f;
                float ease = 1.0f - std::pow(1.0f - t, 3.0f);
                float padX = 38.0f * (1.0f - ease);
                float padY = 28.0f * (1.0f - ease);
                u32 bezelClr = C2D_Color32(5, 13, 12, static_cast<u8>((1.0f - ease) * 245.0f));
                if (padY > 0.5f) {
                    C2D_DrawRectSolid(0.0f, 0.0f,        0.88f, BOT_W, padY, bezelClr);
                    C2D_DrawRectSolid(0.0f, BOT_H - padY, 0.88f, BOT_W, padY, bezelClr);
                }
                if (padX > 0.5f) {
                    C2D_DrawRectSolid(0.0f,        padY, 0.88f, padX, BOT_H - padY * 2.0f, bezelClr);
                    C2D_DrawRectSolid(BOT_W - padX, padY, 0.88f, padX, BOT_H - padY * 2.0f, bezelClr);
                }
                u8 flashAlpha = static_cast<u8>((1.0f - ease) * 215.0f);
                if (flashAlpha > 2) {
                    C2D_DrawRectSolid(padX, padY, 0.90f, BOT_W - padX * 2.0f, BOT_H - padY * 2.0f, C2D_Color32(204, 251, 241, flashAlpha));
                }
            }
        }

        // Native 3DS PC Monitor Power-Off CRT Collapse Transition after clicking MIGRATE (44 frames @ 60fps)
        if (pcClosing) {
            pcCloseTicks += 1.0f;
            if (pcCloseTicks < 22.0f) {
                float t = pcCloseTicks / 22.0f;
                float ease = t * t;
                float padX = 38.0f * ease;
                float padY = 28.0f * ease;
                u32 bezelClr = C2D_Color32(5, 13, 12, static_cast<u8>(ease * 245.0f));
                if (padY > 0.5f) {
                    C2D_DrawRectSolid(0.0f, 0.0f,        0.88f, BOT_W, padY, bezelClr);
                    C2D_DrawRectSolid(0.0f, BOT_H - padY, 0.88f, BOT_W, padY, bezelClr);
                }
                if (padX > 0.5f) {
                    C2D_DrawRectSolid(0.0f,        padY, 0.88f, padX, BOT_H - padY * 2.0f, bezelClr);
                    C2D_DrawRectSolid(BOT_W - padX, padY, 0.88f, padX, BOT_H - padY * 2.0f, bezelClr);
                }
                u8 flashAlpha = static_cast<u8>(ease * 225.0f);
                if (flashAlpha > 2) {
                    C2D_DrawRectSolid(padX, padY, 0.90f, BOT_W - padX * 2.0f, BOT_H - padY * 2.0f, C2D_Color32(204, 251, 241, flashAlpha));
                }
            } else {
                C2D_DrawRectSolid(0.0f, 0.0f, 0.85f, BOT_W, BOT_H, C2D_Color32(5, 13, 12, 255));
                if (pcCloseTicks < 32.0f) {
                    float t = (pcCloseTicks - 22.0f) / 10.0f;
                    float ease = 1.0f - std::pow(1.0f - t, 3.0f);
                    float bh = BOT_H - (BOT_H - 6.0f) * ease;
                    float by = (BOT_H - bh) * 0.5f;
                    C2D_DrawRectSolid(0.0f, by, 0.90f, BOT_W, bh, C2D_Color32(204, 251, 241, 248));
                } else {
                    float t = (pcCloseTicks - 32.0f) / 12.0f;
                    if (t > 1.0f) t = 1.0f;
                    float ease = t * t;
                    float bw = BOT_W * (1.0f - ease);
                    float bh = 6.0f * (1.0f - ease * 0.65f);
                    float bx = (BOT_W - bw) * 0.5f;
                    float by = (BOT_H - bh) * 0.5f;
                    u8 a = static_cast<u8>((1.0f - ease) * 255.0f);
                    if (a > 2 && bw > 1.0f) {
                        C2D_DrawRectSolid(bx, by - 4.0f, 0.88f, bw, bh + 8.0f, C2D_Color32(45, 212, 191, static_cast<u8>(a * 0.55f)));
                        C2D_DrawRectSolid(bx, by,        0.90f, bw, bh,        C2D_Color32(240, 253, 250, a));
                    }
                }
            }
        }
    }

    // Top Screen remains Prof. PJ's Library Lab UI during Box Picker
    void drawTopMonitor(int stagedCount) {
        C2D_TargetClear(topTarget, C2D_Color32(9, 13, 22, 255));
        C2D_SceneBegin(topTarget);
        if (labBgSheet && C2D_SpriteSheetCount(labBgSheet) > IDX_LAB_BG_HD) {
            C2D_DrawSprite(&sprLabBg);
        }
        if (labPortraitsSheet && C2D_SpriteSheetCount(labPortraitsSheet) >= COUNT_LAB_PORTRAITS) {
            int poseIdx = (stagedCount >= 6) ? 7 : 5;
            C2D_SpriteSetPos(&sprProfPoses[poseIdx], 316.0f, 223.0f);
            C2D_DrawSprite(&sprProfPoses[poseIdx]);
        }
        if (labSheet && C2D_SpriteSheetCount(labSheet) >= COUNT_LAB_INTRO_SHEET) {
            C2D_SpriteSetPos(&sprDialogueBox, 0.0f, 174.0f);
            C2D_DrawSprite(&sprDialogueBox);
            C2D_SpriteSetPos(&sprNameTag, 12.0f, 156.0f);
            C2D_DrawSprite(&sprNameTag);
        }
        if (dialogueBuf) {
            char prompt[160];
            char wrappedPrompt[200];
            if (stagedCount >= 6) {
                std::snprintf(prompt, sizeof(prompt), "All SIX Pokemon are locked into the boxes on the right! Tap MIGRATE when you're ready to transfer!");
            } else {
                std::snprintf(prompt, sizeof(prompt), "Choose SIX Pokemon from your PC Box below! Selected Pokemon will appear in the 6 boxes on the right.");
            }
            wrapDialogueToWidth(prompt, wrappedPrompt, sizeof(wrappedPrompt), 374.0f, 0.54f);

            C2D_Text nameTxt, bodyTxt;
            if (uiFont) {
                C2D_TextFontParse(&nameTxt, uiFont, dialogueBuf, "Prof. PJ");
                C2D_TextFontParse(&bodyTxt, uiFont, dialogueBuf, wrappedPrompt);
            } else {
                C2D_TextParse(&nameTxt, dialogueBuf, "Prof. PJ");
                C2D_TextParse(&bodyTxt, dialogueBuf, wrappedPrompt);
            }
            C2D_TextOptimize(&nameTxt);
            C2D_TextOptimize(&bodyTxt);
            C2D_DrawText(&nameTxt, C2D_WithColor, 26.0f, 157.0f, 0.5f, 0.54f, 0.54f, CLR_WHITE);
            C2D_DrawText(&bodyTxt, C2D_WithColor, 13.0f, 182.0f, 0.5f, 0.54f, 0.54f, C2D_Color32(15, 23, 42, 255));
        }
    }
};
