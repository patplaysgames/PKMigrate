#pragma once
#include <cstdint>
#include <cstring>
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
    if (c >= 0xA1 && c <= 0xAA) return 0x0121 + (c - 0xA1);
    if (c >= 0xBB && c <= 0xD4) return 0x012B + (c - 0xBB);
    if (c >= 0xD5 && c <= 0xEE) return 0x0145 + (c - 0xD5);
    return 0x01DE;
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

inline void convert_pk3_to_ek4(const PK3Info& pk3, uint8_t outEk4[EK4_PARTY_SIZE]) {
    uint8_t dec[EK4_PARTY_SIZE];
    std::memset(dec, 0, EK4_PARTY_SIZE);
    write_u32(dec + 0x00, pk3.pid);
    write_u16(dec + 0x08, pk3.natDex);
    write_u16(dec + 0x0A, (pk3.heldItem <= 12) ? pk3.heldItem : 0);
    write_u16(dec + 0x0C, static_cast<uint16_t>(pk3.otid & 0xFFFF));
    write_u16(dec + 0x0E, static_cast<uint16_t>(pk3.otid >> 16));
    write_u32(dec + 0x10, pk3.exp);
    dec[0x14] = 70; dec[0x15] = 1; dec[0x16] = pk3.markings & 0x0F;
    dec[0x17] = pk3.language ? pk3.language : 2;
    for (int i = 0; i < 6; ++i) { dec[0x18 + i] = pk3.evs[i]; dec[0x1E + i] = pk3.contest[i]; }
    for (int i = 0; i < 4; ++i) {
        write_u16(dec + 0x28 + i * 2, pk3.moves[i]);
        dec[0x30 + i] = pk3.pp[i];
        dec[0x34 + i] = (pk3.ppBonuses >> (i * 2)) & 0x03;
    }
    uint32_t ivWord = 0;
    for (int i = 0; i < 6; ++i) ivWord |= static_cast<uint32_t>(pk3.ivs[i] & 0x1F) << (i * 5);
    write_u32(dec + 0x38, ivWord);
    write_u32(dec + 0x3C, pk3.ribbons);
    dec[0x40] = pk3.fateful ? 1 : 0;
    write_u16(dec + 0x46, PAL_PARK_MET);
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
    write_u16(dec + 0x80, PAL_PARK_MET);
    dec[0x82] = pk3.pokerus;
    dec[0x83] = (pk3.pokeball >= 1 && pk3.pokeball <= 12) ? pk3.pokeball : 4;
    dec[0x84] = (pk3.level & 0x7F) | ((pk3.otGender & 1) << 7);

    uint16_t chk = 0;
    for (size_t off = 0x08; off < 0x88; off += 2) chk = static_cast<uint16_t>(chk + read_u16(dec + off));
    write_u16(dec + 0x06, chk);
    dec[0x8C] = pk3.level;
    uint16_t hp = static_cast<uint16_t>(((150 + pk3.ivs[0]) * pk3.level) / 100 + pk3.level + 10);
    uint16_t st = static_cast<uint16_t>(((150 + 20) * pk3.level) / 100 + 5);
    write_u16(dec + 0x8E, hp); write_u16(dec + 0x90, hp);
    for (int i = 0; i < 5; ++i) write_u16(dec + 0x92 + i * 2, st);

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
