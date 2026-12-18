// PKMigrate — Native Nintendo 3DS Homebrew (.3dsx / .cia)
// Permanently moves 6 Gen 3 GBA Pokemon (PK3) directly into Gen 4 (DP / Pt / HGSS) Pal Park (EK4).
// Direct SD card access strictly inside sdmc:/roms (.sav / .srm only) — overwrites detected saves in place with no backup copy.

#include <3ds.h>
#include <citro2d.h>
#include <dirent.h>
#include <sys/stat.h>
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include "crc16.hpp"
#include "gen3.hpp"
#include "gen4.hpp"
#include "ui_3ds.hpp"

// Raise libctru main thread stack from 32 KB default to 256 KB (matches StackSize: 0x40000 in PKMigrate.rsf)
extern "C" {
u32 __stacksize__ = 256 * 1024;
}

static const char* ROMS_DIR = "sdmc:/roms";

static bool read_file(const std::string& path, std::vector<uint8_t>& out) {
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) return false;
    std::fseek(f, 0, SEEK_END);
    long sz = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    if (sz <= 0) { std::fclose(f); return false; }
    out.resize(static_cast<size_t>(sz));
    std::fread(out.data(), 1, out.size(), f);
    std::fclose(f);
    return true;
}

// Overwrites the exact detected save file path in place (same filename & same .sav/.srm file type, no backup copy created)
static bool write_file_inplace(const std::string& path, const std::vector<uint8_t>& buf) {
    FILE* f = std::fopen(path.c_str(), "wb");
    if (!f) return false;
    size_t n = std::fwrite(buf.data(), 1, buf.size(), f);
    std::fclose(f);
    return n == buf.size();
}

// Accepts ONLY .sav and .srm for both GBA and NDS saves
static bool has_save_extension(const std::string& name) {
    size_t dot = name.rfind('.');
    if (dot == std::string::npos) return false;
    std::string ext = name.substr(dot);
    for (char& c : ext) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return ext == ".sav" || ext == ".srm";
}

struct DetectedSaveEntry {
    std::string fullPath;  // Exact detected path inside sdmc:/roms (overwritten in place)
    std::string fileName;  // Exact original filename + extension (.sav or .srm)
    std::vector<uint8_t> bytes;
    Gen4Spec g4Spec{};
    int g4ActiveSlot = 0;
    int palParkOccupied = 0;
};

// Recursively scans ONLY inside sdmc:/roms for .sav and .srm GBA & NDS save files
static void scan_roms_recursive(
    const std::string& dirPath,
    std::vector<DetectedSaveEntry>& gbaOut,
    std::vector<DetectedSaveEntry>& ndsOut,
    int depth
) {
    if (depth > 6 || (gbaOut.size() >= 5 && ndsOut.size() >= 5)) return;
    DIR* dir = opendir(dirPath.c_str());
    if (!dir) return;
    while (struct dirent* ent = readdir(dir)) {
        if (ent->d_name[0] == '.') continue;
        std::string fname(ent->d_name);
        std::string fullPath = dirPath + "/" + fname;

        struct stat st{};
        if (stat(fullPath.c_str(), &st) != 0) continue;
        if (S_ISDIR(st.st_mode)) {
            scan_roms_recursive(fullPath, gbaOut, ndsOut, depth + 1);
            continue;
        }
        if (!has_save_extension(fname)) continue;

        DetectedSaveEntry item;
        item.fileName = fname;
        item.fullPath = fullPath;
        if (!read_file(item.fullPath, item.bytes)) continue;

        uint16_t crc = 0;
        if (ndsOut.size() < 5 && detect_gen4(item.bytes.data(), item.bytes.size(), item.g4Spec, item.g4ActiveSlot, crc)) {
            item.palParkOccupied = count_pal_park_occupied(item.bytes.data(), item.bytes.size(), item.g4Spec, item.g4ActiveSlot);
            ndsOut.push_back(std::move(item));
        } else if (gbaOut.size() < 5 && is_valid_gen3_save(item.bytes.data(), item.bytes.size())) {
            gbaOut.push_back(std::move(item));
        }
    }
    closedir(dir);
}

static void populate_box_grid(
    const std::vector<PK3Info>& allMon,
    int activeBox,
    const std::vector<int>& stagedGlobalIndices,
    BoxCellPreview grid[30]
) {
    for (int i = 0; i < 30; ++i) grid[i] = BoxCellPreview{};
    for (size_t idx = 0; idx < allMon.size(); ++idx) {
        const PK3Info& m = allMon[idx];
        if (m.box != activeBox || m.slot < 0 || m.slot >= 30) continue;
        BoxCellPreview& cell = grid[m.slot];
        cell.occupied = true;
        cell.species  = m.natDex;
        cell.level    = m.level;
        cell.isShiny  = m.isShiny;
        cell.hasItem  = (m.heldItem > 0);
        cell.blocked  = (m.isEgg || m.hasHM || m.hasMail);
        std::strncpy(cell.nick, m.nickAscii, sizeof(cell.nick) - 1);
        cell.nick[sizeof(cell.nick) - 1] = '\0';
        cell.ringed   = (std::find(stagedGlobalIndices.begin(), stagedGlobalIndices.end(), static_cast<int>(idx)) != stagedGlobalIndices.end());
    }
}

static std::string to_lower_copy(const std::string& s) {
    std::string out = s;
    for (char& c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return out;
}

static int infer_gba_boxart_idx(const std::string& fileName) {
    std::string lo = to_lower_copy(fileName);
    if (lo.find("ruby") != std::string::npos) return 1;
    if (lo.find("sapphire") != std::string::npos) return 2;
    if (lo.find("firered") != std::string::npos || lo.find("fire red") != std::string::npos || lo.find("fire_red") != std::string::npos) return 3;
    if (lo.find("leafgreen") != std::string::npos || lo.find("leaf green") != std::string::npos || lo.find("leaf_green") != std::string::npos) return 4;
    return 0; // Emerald default
}

static void infer_nds_display_info(const DetectedSaveEntry& entry, int& outBoxart, const char*& outTitle, const char*& outDest) {
    std::string lo = to_lower_copy(entry.fileName);
    if (entry.g4Spec.game == Gen4Game::Platinum) {
        outBoxart = 5; outTitle = "Pokemon Platinum"; outDest = "Route 221";
    } else if (entry.g4Spec.game == Gen4Game::HGSS) {
        if (lo.find("soulsilver") != std::string::npos || lo.find("soul silver") != std::string::npos || lo.find("soul_silver") != std::string::npos || lo.find("_ss") != std::string::npos) {
            outBoxart = 9; outTitle = "Pokemon SoulSilver"; outDest = "Fuchsia City";
        } else {
            outBoxart = 6; outTitle = "Pokemon HeartGold"; outDest = "Fuchsia City";
        }
    } else {
        if (lo.find("pearl") != std::string::npos) {
            outBoxart = 8; outTitle = "Pokemon Pearl"; outDest = "Route 221";
        } else {
            outBoxart = 7; outTitle = "Pokemon Diamond"; outDest = "Route 221";
        }
    }
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    static PalParkUI3DS ui;
    ui.init();
    hidSetRepeatParameters(18, 6);

    AppStage stage = AppStage::StartupTitle;

    int activeBox = 0;
    int focusedSlot = 0;

    // Scan ONLY inside sdmc:/roms for .sav / .srm GBA and NDS save files
    std::vector<DetectedSaveEntry> gbaSaves;
    std::vector<DetectedSaveEntry> ndsSaves;
    scan_roms_recursive(ROMS_DIR, gbaSaves, ndsSaves, 0);

    // Wire real detected save metadata (count, boxart, Trainer OT | ID, Pal Park status) into 3DS Lab UI
    if (!gbaSaves.empty()) {
        ui.gbaCount = static_cast<int>(gbaSaves.size() > 5 ? 5 : gbaSaves.size());
        for (int i = 0; i < ui.gbaCount; ++i) {
            std::string otName;
            uint16_t tid = 0;
            read_gen3_trainer_info(gbaSaves[static_cast<size_t>(i)].bytes.data(), gbaSaves[static_cast<size_t>(i)].bytes.size(), otName, tid);
            ui.gbaBoxartIdx[i] = infer_gba_boxart_idx(gbaSaves[static_cast<size_t>(i)].fileName);
            std::snprintf(ui.gbaOtId[i], sizeof(ui.gbaOtId[i]), "%s | ID No. %05u", otName.c_str(), static_cast<unsigned>(tid));
        }
    }
    if (!ndsSaves.empty()) {
        ui.ndsCount = static_cast<int>(ndsSaves.size() > 5 ? 5 : ndsSaves.size());
        for (int i = 0; i < ui.ndsCount; ++i) {
            const auto& entry = ndsSaves[static_cast<size_t>(i)];
            std::string otName;
            uint16_t tid = 0;
            read_gen4_trainer_info(entry.bytes.data(), entry.bytes.size(), entry.g4Spec, entry.g4ActiveSlot, otName, tid);
            int boxIdx = 5;
            const char* title = "Pokemon Platinum";
            const char* dest = "Route 221";
            infer_nds_display_info(entry, boxIdx, title, dest);
            ui.ndsBoxartIdx[i] = boxIdx;
            ui.ndsRequirementsMet[i] = check_gen4_pal_park_unlocked(entry.bytes.data(), entry.bytes.size(), entry.g4Spec, entry.g4ActiveSlot);
            ui.ndsPalParkOccupied[i] = (entry.palParkOccupied > 0);
            std::snprintf(ui.ndsOtId[i], sizeof(ui.ndsOtId[i]), "%s | ID No. %05u", otName.c_str(), static_cast<unsigned>(tid));
            std::snprintf(ui.ndsGameTitle[i], sizeof(ui.ndsGameTitle[i]), "%s", title);
            std::snprintf(ui.ndsDestArea[i], sizeof(ui.ndsDestArea[i]), "%s", dest);
        }
    }

    std::vector<PK3Info> gbaPokemon;
    std::vector<int> stagedGlobalIndices;
    int loadedGbaIdx = -1;
    auto ensureGbaLoaded = [&](int idx) {
        if (idx == loadedGbaIdx) return;
        loadedGbaIdx = idx;
        gbaPokemon.clear();
        stagedGlobalIndices.clear();
        activeBox = 0;
        focusedSlot = 0;
        if (idx >= 0 && static_cast<size_t>(idx) < gbaSaves.size()) {
            load_gen3_pc_pokemon(gbaSaves[static_cast<size_t>(idx)].bytes.data(), gbaSaves[static_cast<size_t>(idx)].bytes.size(), gbaPokemon);
        }
    };

    BoxCellPreview grid[30];

    while (aptMainLoop()) {
        hidScanInput();
        u32 down = hidKeysDown();
        u32 repeatNav = hidKeysDownRepeat();

        // Unified directional input: D-Pad + Circle Pad (Joypad) + New 3DS C-Stick
        constexpr u32 NAV_UP    = KEY_DUP    | KEY_CPAD_UP    | KEY_CSTICK_UP;
        constexpr u32 NAV_DOWN  = KEY_DDOWN  | KEY_CPAD_DOWN  | KEY_CSTICK_DOWN;
        constexpr u32 NAV_LEFT  = KEY_DLEFT  | KEY_CPAD_LEFT  | KEY_CSTICK_LEFT;
        constexpr u32 NAV_RIGHT = KEY_DRIGHT | KEY_CPAD_RIGHT | KEY_CSTICK_RIGHT;

        // Execute permanent Move + in-place overwrite on detected save files (no backup copy created)
        if (ui.labNeedsWriteSave) {
            ui.labNeedsWriteSave = false;
            if (ui.selectedNdsIdx >= 0 && static_cast<size_t>(ui.selectedNdsIdx) < ndsSaves.size() && stagedGlobalIndices.size() == 6) {
                auto& targetNds = ndsSaves[static_cast<size_t>(ui.selectedNdsIdx)];
                // Double-check both progression unlock ruleset and empty Pal Park before writing
                if (check_gen4_pal_park_unlocked(targetNds.bytes.data(), targetNds.bytes.size(), targetNds.g4Spec, targetNds.g4ActiveSlot) &&
                    count_pal_park_occupied(targetNds.bytes.data(), targetNds.bytes.size(), targetNds.g4Spec, targetNds.g4ActiveSlot) == 0) {
                    uint8_t ek4s[6][EK4_PARTY_SIZE];
                    PK3Info chosen[6];
                    for (int i = 0; i < 6; ++i) {
                        chosen[i] = gbaPokemon[static_cast<size_t>(stagedGlobalIndices[static_cast<size_t>(i)])];
                        convert_pk3_to_ek4(chosen[i], ek4s[i]);
                    }
                    // Patch active slot directly inside targetNds.bytes and overwrite the exact detected NDS .sav/.srm file in place
                    inject_pal_park_6(targetNds.bytes.data(), targetNds.g4Spec, targetNds.g4ActiveSlot, ek4s, false);
                    write_file_inplace(targetNds.fullPath, targetNds.bytes);
                    targetNds.palParkOccupied = 6;
                    ui.ndsPalParkOccupied[ui.selectedNdsIdx] = true;

                    // Always Move: permanently remove the 6 migrated Pokemon from the detected Gen 3 GBA save (no backup copy kept)
                    if (ui.selectedGbaIdx >= 0 && static_cast<size_t>(ui.selectedGbaIdx) < gbaSaves.size()) {
                        auto& srcGba = gbaSaves[static_cast<size_t>(ui.selectedGbaIdx)];
                        remove_gen3_pc_slots_inplace(srcGba.bytes.data(), srcGba.bytes.size(), chosen, 6);
                        write_file_inplace(srcGba.fullPath, srcGba.bytes);
                        loadedGbaIdx = -1;
                        stagedGlobalIndices.clear();
                    }
                }
            } else if (ui.selectedNdsIdx >= 0 && ui.selectedNdsIdx < 5) {
                ui.ndsPalParkOccupied[ui.selectedNdsIdx] = true;
            }
        }

        if (stage == AppStage::StartupTitle) {
            if (!ui.titleExiting) {
                if (down & (KEY_START | KEY_A)) {
                    ui.beginTitleExit();
                } else if (down & KEY_SELECT) {
                    break; // Exit to Homebrew Launcher / HOME Menu
                }
                if (down & KEY_TOUCH) {
                    touchPosition touch;
                    hidTouchRead(&touch);
                    auto hit = PalParkUI3DS::hitTestStartupBottom(touch.px, touch.py);
                    if (hit.type == PalParkUI3DS::TouchHit::PressStart) {
                        ui.beginTitleExit();
                    }
                }
            } else if (ui.isTitleExitComplete()) {
                ui.finishTitleExit();
                stage = AppStage::LabIntro;
            }
        } else if (stage == AppStage::LabIntro) {
            if (!ui.labExiting) {
                u32 labNav = ui.labHasGamePicker() ? repeatNav : down;
                if (labNav & (NAV_UP | NAV_LEFT))    ui.moveLabCursor(-1);
                if (labNav & (NAV_DOWN | NAV_RIGHT)) ui.moveLabCursor(1);
                if (down & KEY_TOUCH) {
                    touchPosition touch;
                    hidTouchRead(&touch);
                    ui.handleLabBottomTouch(touch.px, touch.py);
                } else if (down & (KEY_A | KEY_START)) {
                    ui.advanceLabDialogue();
                } else if (down & KEY_B) {
                    // B button is disabled during Lab dialogue except on choice/option menus
                    ui.handleLabCancelB();
                }
            } else if (ui.isLabExitComplete()) {
                ui.labExiting = false;
                if (ui.labWantsTitle) {
                    ui.stopLabBgm();
                    ui.resetTitleAnimation();
                    stagedGlobalIndices.clear();
                    stage = AppStage::StartupTitle;
                } else {
                    ensureGbaLoaded(ui.selectedGbaIdx);
                    populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                    // Keep Prof. PJ's Lab UI & HQ Lab BGM running on Top Screen, play PC power-on SFX & CRT zoom-in on Bottom Screen
                    ui.beginPickerPcBoot();
                    stage = AppStage::BoxPicker;
                }
            }
        } else {
            if (down & KEY_SELECT) break;
            if (ui.pcClosing) {
                if (ui.isPickerPcCloseComplete()) {
                    ui.pcClosing = false;
                    ui.enterLabScript(PalParkUI3DS::LabScript::Script13ConfirmPokemon);
                    stage = AppStage::LabIntro;
                }
            } else {
            auto triggerPickerAction = [&]() {
                ui.triggerActionBtnAnim();
                if (stagedGlobalIndices.size() == 6) {
                    u16 dex[6] = { 384, 282, 330, 376, 350, 373 };
                    char names[6][16] = { "RAYQUAZA", "GARDEVOIR", "FLYGON", "METAGROSS", "MILOTIC", "SALAMENCE" };
                    for (int i = 0; i < 6; ++i) {
                        const PK3Info& m = gbaPokemon[static_cast<size_t>(stagedGlobalIndices[static_cast<size_t>(i)])];
                        dex[i] = m.natDex;
                        std::strncpy(names[i], m.nickAscii, sizeof(names[i]) - 1);
                        names[i][sizeof(names[i]) - 1] = '\0';
                    }
                    ui.setStagedPreview(dex, names);
                    ui.beginPickerPcClose();
                } else if (!stagedGlobalIndices.empty()) {
                    stagedGlobalIndices.clear();
                    populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                    ui.playClickSfx();
                } else {
                    ui.playClickSfx();
                }
            };

            if (down & KEY_B) {
                // Return from Pal Park Box Picker directly to Game Selection script
                ui.playClickSfx();
                ui.enterLabScript(PalParkUI3DS::LabScript::Script8SelectGba, 0);
                stage = AppStage::LabIntro;
            }
            if ((down & KEY_X) || ((down & KEY_START) && stagedGlobalIndices.size() == 6)) {
                triggerPickerAction();
            }
            if (repeatNav & NAV_LEFT)  focusedSlot = (focusedSlot % 6 == 0) ? focusedSlot + 5 : focusedSlot - 1;
            if (repeatNav & NAV_RIGHT) focusedSlot = (focusedSlot % 6 == 5) ? focusedSlot - 5 : focusedSlot + 1;
            if (repeatNav & NAV_UP)    focusedSlot = (focusedSlot < 6) ? focusedSlot + 24 : focusedSlot - 6;
            if (repeatNav & NAV_DOWN)  focusedSlot = (focusedSlot >= 24) ? focusedSlot - 24 : focusedSlot + 6;
            if (down & KEY_L) {
                activeBox = (activeBox + 13) % 14;
                populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                ui.triggerBoxPrevAnim();
                ui.playClickSfx();
            }
            if (down & KEY_R) {
                activeBox = (activeBox + 1) % 14;
                populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                ui.triggerBoxNextAnim();
                ui.playClickSfx();
            }

            auto toggleFocusedPokemon = [&](int slotIdx) {
                for (size_t idx = 0; idx < gbaPokemon.size(); ++idx) {
                    const PK3Info& m = gbaPokemon[idx];
                    if (m.box == activeBox && m.slot == slotIdx) {
                        if (m.isEgg || m.hasHM || m.hasMail) return;
                        auto it = std::find(stagedGlobalIndices.begin(), stagedGlobalIndices.end(), static_cast<int>(idx));
                        if (it != stagedGlobalIndices.end()) {
                            stagedGlobalIndices.erase(it);
                            ui.triggerBoxDeselectAnim(slotIdx);
                        } else if (stagedGlobalIndices.size() < 6) {
                            int newPartyIdx = static_cast<int>(stagedGlobalIndices.size());
                            stagedGlobalIndices.push_back(static_cast<int>(idx));
                            ui.triggerBoxSelectAnim(slotIdx, newPartyIdx);
                        } else {
                            return;
                        }
                        populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                        ui.playClickSfx();
                        return;
                    }
                }
            };

            if (down & KEY_A) {
                toggleFocusedPokemon(focusedSlot);
            }

            if (down & KEY_TOUCH) {
                touchPosition touch;
                hidTouchRead(&touch);
                auto hit = PalParkUI3DS::hitTestPicker(touch.px, touch.py);
                if (hit.type == PalParkUI3DS::TouchHit::GridSlot) {
                    focusedSlot = hit.index;
                    toggleFocusedPokemon(focusedSlot);
                } else if (hit.type == PalParkUI3DS::TouchHit::PartySlot && hit.index < static_cast<int>(stagedGlobalIndices.size())) {
                    ui.triggerPartySlotPress(hit.index);
                    stagedGlobalIndices.erase(stagedGlobalIndices.begin() + hit.index);
                    populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                    ui.playClickSfx();
                } else if (hit.type == PalParkUI3DS::TouchHit::PrevBox) {
                    activeBox = (activeBox + 13) % 14;
                    populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                    ui.triggerBoxPrevAnim();
                    ui.playClickSfx();
                } else if (hit.type == PalParkUI3DS::TouchHit::NextBox) {
                    activeBox = (activeBox + 1) % 14;
                    populate_box_grid(gbaPokemon, activeBox, stagedGlobalIndices, grid);
                    ui.triggerBoxNextAnim();
                    ui.playClickSfx();
                } else if (hit.type == PalParkUI3DS::TouchHit::ActionBtn) {
                    triggerPickerAction();
                }
            }
            }
        }

        ui.updateAudio();
        ui.beginFrameText();
        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        if (stage == AppStage::StartupTitle) {
            ui.drawStartupTitle();
        } else if (stage == AppStage::LabIntro) {
            ui.drawLabIntro();
        } else {
            u16 stagedDexList[6] = { 0, 0, 0, 0, 0, 0 };
            for (size_t i = 0; i < stagedGlobalIndices.size() && i < 6; ++i) {
                int gIdx = stagedGlobalIndices[i];
                if (gIdx >= 0 && static_cast<size_t>(gIdx) < gbaPokemon.size()) {
                    stagedDexList[i] = gbaPokemon[static_cast<size_t>(gIdx)].natDex;
                }
            }
            ui.drawTopMonitor(static_cast<int>(stagedGlobalIndices.size()));
            ui.drawBottomBoxPicker(grid, focusedSlot, static_cast<int>(stagedGlobalIndices.size()), stagedDexList, activeBox);
        }
        C3D_FrameEnd(0);
    }

    ui.exit();
    return 0;
}
