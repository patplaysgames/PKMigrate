#pragma once
#include <cstdint>
#include <cstring>
#include <ctime>
#include "crc16.hpp"
#include "gen3.hpp"

constexpr size_t   EK4_PARTY_SIZE = 236;
constexpr uint16_t PAL_PARK_MET   = 0x0037;

static constexpr uint8_t GEN4_ORDERS[24][4] = {
    {0,1,2,3},{0,1,3,2},{0,2,1,3},{0,2,3,1},{0,3,1,2},{0,3,2,1},
    {1,0,2,3},{1,0,3,2},{1,2,0,3},{1,2,3,0},{1,3,0,2},{1,3,2,0},
    {2,0,1,3},{2,0,3,1},{2,1,0,3},{2,1,3,0},{2,3,0,1},{2,3,1,0},
    {3,0,1,2},{3,0,2,1},{3,1,0,2},{3,1,2,0},{3,2,0,1},{3,2,1,0}
};

// Official Gen 3 -> Gen 4 held item ID mapping (339 entries, Mail & Key Items mapped to 0)
static constexpr uint16_t GEN3_TO_GEN4_ITEMS[339] = {
    0,1,2,3,4,5,6,7,8,9,10,11,12,17,18,19,
    20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,
    36,37,38,39,40,41,42,65,66,67,68,69,43,44,70,71,
    72,73,74,75,0,0,0,0,0,0,0,0,0,0,0,45,
    46,47,48,49,50,51,52,53,0,55,56,57,58,59,60,61,
    63,64,0,76,77,78,79,0,0,0,0,0,0,80,81,82,
    83,84,85,0,0,0,0,86,87,0,88,89,90,91,92,93,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,149,150,151,152,153,154,155,156,157,158,159,
    160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,
    176,177,178,179,180,181,182,183,201,202,203,204,205,206,207,208,
    0,0,0,213,214,215,216,217,218,219,220,221,222,223,224,225,
    226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,
    242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,
    258,259,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,260,261,
    262,263,264,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,328,329,330,331,332,333,334,335,336,337,338,339,340,341,342,
    343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,
    359,360,361,362,363,364,365,366,367,368,369,370,371,372,373,374,
    375,376,377
};

inline uint16_t map_gen3_item_to_gen4(uint16_t item3) {
    if (item3 == 0 || item3 >= 339) return 0;
    if (item3 >= 121 && item3 <= 132) return 0; // Gen 3 Mail cannot transfer
    return GEN3_TO_GEN4_ITEMS[item3];
}

inline uint8_t get_gen4_ability(uint16_t natDex, uint8_t abilityBit) {
    if (natDex >= 1 && natDex <= 386) {
        uint8_t ab1 = GEN3_SPECIES_DATA[natDex][6];
        uint8_t ab2 = GEN3_SPECIES_DATA[natDex][7];
        return (abilityBit && ab2 != 0) ? ab2 : ab1;
    }
    return 1;
}

inline uint8_t get_gen3_gender_from_pid(uint16_t natDex, uint32_t pid) {
    uint8_t threshold = (natDex >= 1 && natDex <= 386) ? GEN3_SPECIES_DATA[natDex][8] : 255;
    if (threshold == 255) return 2; // Genderless
    if (threshold == 254) return 1; // Always Female
    if (threshold == 0)   return 0; // Always Male
    return ((pid & 0xFFu) < threshold) ? 1 : 0;
}

inline uint8_t get_gen3_form_for_gen4(uint16_t natDex, uint32_t pid, uint8_t originGame) {
    if (natDex == 201) {
        uint32_t bits =
            (((pid >> 24) & 3u) << 6) |
            (((pid >> 16) & 3u) << 4) |
            (((pid >> 8) & 3u) << 2) |
            (pid & 3u);
        return static_cast<uint8_t>(bits % 28u);
    }
    if (natDex == 386) {
        if (originGame == 4) return 1; // FireRed -> Attack
        if (originGame == 5) return 2; // LeafGreen -> Defense
        if (originGame == 3) return 3; // Emerald -> Speed
        return 0;                      // Ruby/Sapphire -> Normal
    }
    return 0;
}

// Nature stat modifiers: nature = pid % 25; plusStat = nature / 5, minusStat = nature % 5
// Stat order in nature grid: 0=Atk, 1=Def, 2=Spe, 3=SpA, 4=SpD (matches GEN3_SPECIES_DATA[1..5]!)
inline uint16_t calc_gen4_stat(uint8_t base, uint8_t iv, uint8_t ev, uint8_t level, bool isHp, int statOffset0to4, uint32_t pid) {
    if (isHp) {
        if (base == 1) return 1; // Shedinja
        return static_cast<uint16_t>(((2u * base + iv + (ev / 4u)) * level) / 100u + level + 10u);
    }
    uint32_t raw = ((2u * base + iv + (ev / 4u)) * level) / 100u + 5u;
    uint32_t nature = pid % 25u;
    int plusIdx = static_cast<int>(nature / 5u);
    int minusIdx = static_cast<int>(nature % 5u);
    if (plusIdx != minusIdx) {
        if (statOffset0to4 == plusIdx) raw = (raw * 11u) / 10u;
        else if (statOffset0to4 == minusIdx) raw = (raw * 9u) / 10u;
    }
    return static_cast<uint16_t>(raw);
}

enum class Gen4Game { Unknown, DP, Platinum, HGSS };

struct Gen4Spec {
    Gen4Game game;
    const char* name;
    uint32_t generalSize, footerOffset, crcOffset, saveCountOffset, blockSizeOffset, palParkOffset;
};

static constexpr Gen4Spec GEN4_SPECS[3] = {
    { Gen4Game::Platinum, "PLATINUM",   0xCF2C, 0xCF18, 0xCF2A, 0xCF18, 0xCF20, 0xC7F0 },
    { Gen4Game::HGSS,     "HG / SS",    0xF628, 0xF618, 0xF626, 0xF618, 0xF61C, 0xB3C0 },
    { Gen4Game::DP,       "DIAMOND/PL", 0xC100, 0xC0EC, 0xC0FE, 0xC0EC, 0xC0F4, 0xBA28 },
};

inline uint16_t map_gen3_char_to_gen4(uint8_t c) {
    if (c == 0xFF) return 0xFFFF;
    if (c == 0x00) return 0x01DE;
    if (c >= 0xA1 && c <= 0xAA) return static_cast<uint16_t>(0x0121 + (c - 0xA1));
    if (c >= 0xBB && c <= 0xD4) return static_cast<uint16_t>(0x012B + (c - 0xBB));
    if (c >= 0xD5 && c <= 0xEE) return static_cast<uint16_t>(0x0145 + (c - 0xD5));
    switch (c) {
        case 0xAB: return 0x01AB; // !
        case 0xAC: return 0x01AC; // ?
        case 0xAD: return 0x01AE; // .
        case 0xAE: return 0x01BE; // -
        case 0xB0: return 0x01AF; // ellipsis
        case 0xB1: return 0x01B4; // open double quote
        case 0xB2: return 0x01B5; // close double quote
        case 0xB3: return 0x01B2; // open single quote
        case 0xB4: return 0x01B3; // close single quote / apostrophe
        case 0xB5: return 0x01B8; // male symbol
        case 0xB6: return 0x01B9; // female symbol
        case 0xB8: return 0x01AD; // ,
        case 0xBA: return 0x01B1; // /
        default:   return 0x01DE;
    }
}

inline void read_gen4_trainer_info(const uint8_t* sav, size_t size, const Gen4Spec& spec, int activeSlot, std::string& outName, uint16_t& outTid) {
    outName = "TRAINER";
    outTid = 0;
    if (size < 0x80000) return;
    const uint8_t* base = sav + activeSlot * 0x40000;
    size_t nameOff = (spec.game == Gen4Game::Platinum) ? 0x68 : 0x64;
    size_t tidOff  = (spec.game == Gen4Game::Platinum) ? 0x78 : 0x74;
    outTid = read_u16(base + tidOff);
    std::string decoded;
    for (int i = 0; i < 8; ++i) {
        uint16_t ch = read_u16(base + nameOff + static_cast<size_t>(i) * 2);
        if (ch == 0xFFFF || ch == 0x0000) break;
        if (ch == 0x01DE) decoded.push_back(' ');
        else if (ch >= 0x0121 && ch <= 0x012A) decoded.push_back(static_cast<char>('0' + (ch - 0x0121)));
        else if (ch >= 0x012B && ch <= 0x0144) decoded.push_back(static_cast<char>('A' + (ch - 0x012B)));
        else if (ch >= 0x0145 && ch <= 0x015E) decoded.push_back(static_cast<char>('a' + (ch - 0x0145)));
        else if (ch == 0x01AB) decoded.push_back('!');
        else if (ch == 0x01AC) decoded.push_back('?');
        else if (ch == 0x01AD) decoded.push_back(',');
        else if (ch == 0x01AE) decoded.push_back('.');
        else if (ch == 0x01B1) decoded.push_back('/');
        else if (ch == 0x01B2 || ch == 0x01B3) decoded.push_back('\'');
        else if (ch == 0x01BE) decoded.push_back('-');
        else decoded.push_back('?');
    }
    if (!decoded.empty()) outName = decoded;
}

inline bool detect_gen4(const uint8_t* sav, size_t size, Gen4Spec& outSpec, int& outActiveSlot, uint16_t& outCrc) {
    if (size < 0x80000) return false;
    for (const auto& spec : GEN4_SPECS) {
        bool valid[2] = {false, false};
        uint32_t count[2] = {0, 0};
        uint16_t crcs[2] = {0, 0};
        for (int s = 0; s < 2; ++s) {
            const uint8_t* base = sav + s * 0x40000;
            uint32_t bsz = read_u32(base + spec.blockSizeOffset);
            uint16_t stored = read_u16(base + spec.crcOffset);
            uint16_t calc = crc16_ccitt(base, spec.footerOffset);
            count[s] = read_u32(base + spec.saveCountOffset);
            crcs[s] = stored;
            valid[s] = (bsz == spec.generalSize && stored == calc);
        }
        if (valid[0] || valid[1]) {
            outSpec = spec;
            outActiveSlot = (valid[1] && (!valid[0] || count[1] > count[0])) ? 1 : 0;
            outCrc = crcs[outActiveSlot];
            return true;
        }
    }
    return false;
}

// Verifies official Gen 4 Pal Park progression requirements from save flags:
// - DP / Platinum: Defeated Elite Four (GameClear) + Obtained National Dex
// - HGSS:          Defeated Elite Four (GameClear) + Obtained National Dex + Visited Fuchsia City
inline bool check_gen4_pal_park_unlocked(const uint8_t* sav, size_t size, const Gen4Spec& spec, int activeSlot) {
    if (size < 0x80000) return false;
    size_t activeBase = static_cast<size_t>(activeSlot) * 0x40000;
    if (activeBase + 0x1700 > size) return false;
    const uint8_t* base = sav + activeBase;

    size_t trainer1 = (spec.game == Gen4Game::Platinum) ? 0x68 : 0x64;
    uint8_t progress = base[trainer1 + 0x1D];
    bool hasGameClear = (progress & 0x01) != 0;
    bool hasNatDex    = (progress & 0x02) != 0;

    if (spec.game == Gen4Game::HGSS) {
        auto getHgssFlag = [&](uint32_t flag) -> bool {
            return (base[0x10C4 + (flag >> 3)] & (1u << (flag & 7u))) != 0;
        };
        bool flagGameClear  = getHgssFlag(0x964); // FLAG_GAME_CLEAR
        bool visitedFuchsia = getHgssFlag(0x9B7); // FLAG_SYS_FLYPOINT_FUCHSIA
        bool hgssNatDex     = hasNatDex || (base[0x15ED] != 0);
        return (hasGameClear || flagGameClear) && hgssNatDex && visitedFuchsia;
    }
    if (spec.game == Gen4Game::Platinum) {
        bool ptNatDex = hasNatDex || (base[0x1641] != 0);
        return hasGameClear && ptNatDex;
    }
    bool dpNatDex = hasNatDex || (base[0x1413] != 0);
    return hasGameClear && dpNatDex;
}

inline bool is_gen3_mon_nicknamed(const PK3Info& pk3) {
    // Only compare against English species names for English-language Pokemon
    if (pk3.language != 2 || pk3.natDex < 1 || pk3.natDex > 386) return false;
    const char* defName = GEN3_SPECIES_NAMES[pk3.natDex];
    const char* cur = pk3.nickAscii;
    size_t i = 0;
    while (cur[i] != '\0' && defName[i] != '\0') {
        char a = static_cast<char>(std::toupper(static_cast<unsigned char>(cur[i])));
        char b = static_cast<char>(std::toupper(static_cast<unsigned char>(defName[i])));
        if (a != b) return true;
        ++i;
    }
    return cur[i] != defName[i];
}

inline void convert_pk3_to_ek4(const PK3Info& pk3, uint8_t outEk4[EK4_PARTY_SIZE]) {
    uint8_t dec[EK4_PARTY_SIZE];
    std::memset(dec, 0, EK4_PARTY_SIZE);
    write_u32(dec + 0x00, pk3.pid);
    write_u16(dec + 0x08, pk3.natDex);
    write_u16(dec + 0x0A, map_gen3_item_to_gen4(pk3.heldItem));
    write_u16(dec + 0x0C, static_cast<uint16_t>(pk3.otid & 0xFFFF));
    write_u16(dec + 0x0E, static_cast<uint16_t>(pk3.otid >> 16));
    write_u32(dec + 0x10, pk3.exp);
    dec[0x14] = 70; // Official Pal Park resets friendship to 70
    dec[0x15] = get_gen4_ability(pk3.natDex, pk3.abilityBit);
    dec[0x16] = pk3.markings & 0x0F;
    dec[0x17] = pk3.language ? pk3.language : 2;
    for (int i = 0; i < 6; ++i) {
        dec[0x18 + i] = pk3.evs[i];
        dec[0x1E + i] = pk3.contest[i];
    }
    for (int i = 0; i < 4; ++i) {
        write_u16(dec + 0x28 + i * 2, pk3.moves[i]);
        dec[0x30 + i] = pk3.pp[i];
        dec[0x34 + i] = (pk3.ppBonuses >> (i * 2)) & 0x03;
    }
    uint32_t ivWord = 0;
    for (int i = 0; i < 6; ++i) ivWord |= static_cast<uint32_t>(pk3.ivs[i] & 0x1F) << (i * 5);
    if (is_gen3_mon_nicknamed(pk3)) ivWord |= (1u << 31);
    write_u32(dec + 0x38, ivWord);

    // Expand Gen 3 3-bit Contest Ribbon tiers + special ribbons into Gen 4 1-bit Hoenn Ribbon flags (0x3C..0x3F)
    auto expandTier = [](uint32_t count) -> uint8_t {
        if (count >= 4) return 0x0F;
        if (count == 3) return 0x07;
        if (count == 2) return 0x03;
        if (count == 1) return 0x01;
        return 0x00;
    };
    uint32_t r3 = pk3.ribbons;
    uint8_t coolBits   = expandTier(r3 & 7u);
    uint8_t beautyBits = expandTier((r3 >> 3) & 7u);
    uint8_t cuteBits   = expandTier((r3 >> 6) & 7u);
    uint8_t smartBits  = expandTier((r3 >> 9) & 7u);
    uint8_t toughBits  = expandTier((r3 >> 12) & 7u);
    dec[0x3C] = static_cast<uint8_t>(coolBits | (beautyBits << 4));
    dec[0x3D] = static_cast<uint8_t>(cuteBits | (smartBits << 4));
    dec[0x3E] = static_cast<uint8_t>(toughBits | (((r3 >> 15) & 0x0Fu) << 4));
    dec[0x3F] = static_cast<uint8_t>((r3 >> 19) & 0xFFu);

    // Byte 0x40: bit 0 = fateful, bits 1..2 = gender (0=M, 1=F, 2=Genderless), bits 3..7 = form
    uint8_t gender = get_gen3_gender_from_pid(pk3.natDex, pk3.pid);
    uint8_t form   = get_gen3_form_for_gen4(pk3.natDex, pk3.pid, pk3.gameOfOrigin);
    dec[0x40] = static_cast<uint8_t>((pk3.fateful ? 0x01u : 0x00u) | ((gender & 0x03u) << 1) | ((form & 0x1Fu) << 3));

    // Official Pal Park sets Pt/HGSS Met Location (0x46) = 0x0000 and DP Met Location (0x80) = 0x0037 (Pal Park)
    write_u16(dec + 0x46, 0x0000);

    for (int i = 0; i < 10; ++i) {
        uint16_t ch = map_gen3_char_to_gen4(pk3.nickRaw[i]);
        write_u16(dec + 0x48 + i * 2, ch);
        if (ch == 0xFFFF) break;
        if (i == 9) write_u16(dec + 0x48 + 20, 0xFFFF);
    }
    dec[0x5F] = pk3.gameOfOrigin ? pk3.gameOfOrigin : 3;
    for (int i = 0; i < 7; ++i) {
        uint16_t ch = map_gen3_char_to_gen4(pk3.otRaw[i]);
        write_u16(dec + 0x68 + i * 2, ch);
        if (ch == 0xFFFF) break;
        if (i == 6) write_u16(dec + 0x68 + 14, 0xFFFF);
    }

    // Stamp Met Date (0x7B..0x7D) from real 3DS RTC clock
    std::time_t now = std::time(nullptr);
    std::tm* lt = std::localtime(&now);
    if (lt) {
        dec[0x7B] = static_cast<uint8_t>((lt->tm_year + 1900) % 100);
        dec[0x7C] = static_cast<uint8_t>(lt->tm_mon + 1);
        dec[0x7D] = static_cast<uint8_t>(lt->tm_mday);
    } else {
        dec[0x7B] = 26;
        dec[0x7C] = 1;
        dec[0x7D] = 1;
    }

    write_u16(dec + 0x80, PAL_PARK_MET);
    dec[0x82] = pk3.pokerus;
    dec[0x83] = (pk3.pokeball >= 1 && pk3.pokeball <= 12) ? pk3.pokeball : 4;
    dec[0x84] = static_cast<uint8_t>((pk3.level & 0x7F) | ((pk3.otGender & 1) << 7));
    dec[0x85] = 0x00; // Pal Park encounter type

    uint16_t chk = 0;
    for (size_t off = 0x08; off < 0x88; off += 2) chk = static_cast<uint16_t>(chk + read_u16(dec + off));
    write_u16(dec + 0x06, chk);

    // Exact Gen 4 party battle stats (0x8C..0x9B) using species base stats, IVs, EVs, and Nature
    const uint8_t* sp = (pk3.natDex >= 1 && pk3.natDex <= 386) ? GEN3_SPECIES_DATA[pk3.natDex] : GEN3_SPECIES_DATA[1];
    dec[0x8C] = pk3.level;
    dec[0x8D] = 0;
    uint16_t maxHp = calc_gen4_stat(sp[0], pk3.ivs[0], pk3.evs[0], pk3.level, true,  0, pk3.pid);
    uint16_t atk   = calc_gen4_stat(sp[1], pk3.ivs[1], pk3.evs[1], pk3.level, false, 0, pk3.pid);
    uint16_t def   = calc_gen4_stat(sp[2], pk3.ivs[2], pk3.evs[2], pk3.level, false, 1, pk3.pid);
    uint16_t spe   = calc_gen4_stat(sp[3], pk3.ivs[3], pk3.evs[3], pk3.level, false, 2, pk3.pid);
    uint16_t spa   = calc_gen4_stat(sp[4], pk3.ivs[4], pk3.evs[4], pk3.level, false, 3, pk3.pid);
    uint16_t spd   = calc_gen4_stat(sp[5], pk3.ivs[5], pk3.evs[5], pk3.level, false, 4, pk3.pid);
    write_u16(dec + 0x8E, maxHp);
    write_u16(dec + 0x90, maxHp);
    write_u16(dec + 0x92, atk);
    write_u16(dec + 0x94, def);
    write_u16(dec + 0x96, spe);
    write_u16(dec + 0x98, spa);
    write_u16(dec + 0x9A, spd);

    std::memcpy(outEk4, dec, 8);
    const uint8_t* ord = GEN4_ORDERS[((pk3.pid >> 13) & 31) % 24];
    for (int pos = 0; pos < 4; ++pos) std::memcpy(outEk4 + 0x08 + pos * 32, dec + 0x08 + ord[pos] * 32, 32);
    std::memcpy(outEk4 + 0x88, dec + 0x88, EK4_PARTY_SIZE - 0x88);

    uint32_t seed = chk;
    for (size_t off = 0x08; off < 0x88; off += 2) {
        seed = gen4_prng(seed);
        write_u16(outEk4 + off, read_u16(outEk4 + off) ^ static_cast<uint16_t>(seed >> 16));
    }
    seed = pk3.pid;
    for (size_t off = 0x88; off < EK4_PARTY_SIZE; off += 2) {
        seed = gen4_prng(seed);
        write_u16(outEk4 + off, read_u16(outEk4 + off) ^ static_cast<uint16_t>(seed >> 16));
    }
}

inline int count_pal_park_occupied(const uint8_t* sav, size_t size, const Gen4Spec& spec, int activeSlot) {
    if (size < 0x80000) return 0;
    const uint8_t* base = sav + activeSlot * 0x40000;
    int count = 0;
    for (int i = 0; i < 6; ++i) {
        size_t off = spec.palParkOffset + static_cast<size_t>(i) * EK4_PARTY_SIZE;
        if (off + EK4_PARTY_SIZE > spec.footerOffset) break;
        const uint8_t* slot = base + off;
        uint32_t pid = read_u32(slot + 0x00);
        uint16_t chk = read_u16(slot + 0x06);
        if (pid != 0 || chk != 0) ++count;
    }
    return count;
}

inline uint16_t inject_pal_park_6(uint8_t* sav, const Gen4Spec& spec, int activeSlot, const uint8_t ek4s[6][EK4_PARTY_SIZE], bool mirrorToBackup) {
    auto patchSlot = [&](int slotIdx) -> uint16_t {
        uint8_t* base = sav + slotIdx * 0x40000;
        for (int i = 0; i < 6; ++i) std::memcpy(base + spec.palParkOffset + i * EK4_PARTY_SIZE, ek4s[i], EK4_PARTY_SIZE);
        uint16_t newCrc = crc16_ccitt(base, spec.footerOffset);
        write_u16(base + spec.crcOffset, newCrc);
        return newCrc;
    };
    uint16_t finalCrc = patchSlot(activeSlot);
    if (mirrorToBackup) patchSlot(activeSlot == 0 ? 1 : 0);
    return finalCrc;
}
