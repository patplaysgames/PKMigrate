#pragma once
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <string>
#include <vector>
#include "crc16.hpp"

constexpr size_t   GEN3_SECTOR_SIZE = 0x1000;
constexpr int      GEN3_NUM_SECTORS = 14;
constexpr uint32_t GEN3_MAGIC       = 0x08012025;
constexpr size_t   GEN3_PK3_SIZE    = 80;

static constexpr uint16_t GEN3_SECTION_SIZES[14] = {
    3884, 3968, 3968, 3968, 3848,
    3968, 3968, 3968, 3968, 3968, 3968, 3968, 3968, 2000
};

static constexpr uint8_t GEN3_ORDERS[24][4] = {
    {0,1,2,3},{0,1,3,2},{0,2,1,3},{0,2,3,1},{0,3,1,2},{0,3,2,1},
    {1,0,2,3},{1,0,3,2},{1,2,0,3},{1,2,3,0},{1,3,0,2},{1,3,2,0},
    {2,0,1,3},{2,0,3,1},{2,1,0,3},{2,1,3,0},{2,3,0,1},{2,3,1,0},
    {3,0,1,2},{3,0,2,1},{3,1,0,2},{3,1,2,0},{3,2,0,1},{3,2,1,0}
};

static constexpr uint16_t GEN3_HOENN_TO_NATDEX[135] = {
    252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,
    267,268,269,270,271,272,273,274,275,290,291,292,276,277,285,
    286,327,278,279,283,284,320,321,300,301,352,343,344,299,324,
    302,339,340,370,341,342,349,350,318,319,328,329,330,296,297,
    309,310,322,323,363,364,365,331,332,361,362,337,338,298,325,
    326,311,312,303,307,308,333,334,360,355,356,315,287,288,289,
    316,317,357,293,294,295,366,367,368,359,353,354,336,335,369,
    304,305,306,351,313,314,345,346,347,348,280,281,282,371,372,
    373,374,375,376,377,378,379,382,383,384,380,381,385,386,358
};

inline uint16_t gen3_to_natdex(uint16_t idx) {
    if (idx == 0) return 0;
    if (idx <= 251) return idx;
    if (idx >= 277 && idx <= 411) return GEN3_HOENN_TO_NATDEX[idx - 277];
    return 0;
}

inline bool is_gen3_hm(uint16_t move) {
    return move == 15 || move == 19 || move == 57 || move == 70 ||
           move == 127 || move == 148 || move == 249 || move == 291;
}

inline std::string decode_gen3_ascii(const uint8_t* bytes, size_t maxLen) {
    std::string out;
    for (size_t i = 0; i < maxLen; ++i) {
        uint8_t b = bytes[i];
        if (b == 0xFF) break;
        if (b == 0x00) out.push_back(' ');
        else if (b >= 0xA1 && b <= 0xAA) out.push_back(static_cast<char>('0' + (b - 0xA1)));
        else if (b >= 0xBB && b <= 0xD4) out.push_back(static_cast<char>('A' + (b - 0xBB)));
        else if (b >= 0xD5 && b <= 0xEE) out.push_back(static_cast<char>('a' + (b - 0xD5)));
        else if (b == 0xAE) out.push_back('-');
        else if (b == 0xAD) out.push_back('.');
        else out.push_back('?');
    }
    return out;
}

struct PK3Info {
    int box, slot;
    uint32_t pid, otid, exp, ribbons;
    uint16_t natDex, heldItem;
    uint8_t level, ppBonuses, language, markings, pokerus, gameOfOrigin, pokeball, otGender;
    uint16_t moves[4];
    uint8_t pp[4], evs[6], contest[6], ivs[6];
    bool isEgg, isShiny, fateful, hasHM, hasMail;
    uint8_t nickRaw[10], otRaw[7];
    char nickAscii[11];
};

inline uint8_t estimate_level(uint32_t exp) {
    uint8_t lvl = 1;
    while (lvl < 100 && static_cast<uint32_t>(lvl + 1) * (lvl + 1) * (lvl + 1) <= exp) ++lvl;
    return lvl;
}

inline uint16_t gen3_sector_checksum(const uint8_t* sec, uint16_t sectionId) {
    uint16_t len = (sectionId < 14) ? GEN3_SECTION_SIZES[sectionId] : 3968;
    uint32_t sum = 0;
    for (uint16_t off = 0; off < len; off += 4) sum += read_u32(sec + off);
    return static_cast<uint16_t>((sum >> 16) + (sum & 0xFFFF));
}

inline bool parse_pk3(const uint8_t* raw, int box, int slot, PK3Info& out) {
    uint32_t pid = read_u32(raw + 0x00);
    uint32_t otid = read_u32(raw + 0x04);
    uint8_t flags = raw[0x13];
    if (pid == 0 && otid == 0 && !(flags & 0x02)) return false;

    uint32_t key = pid ^ otid;
    uint8_t dec[48];
    for (int i = 0; i < 12; ++i) write_u32(dec + i * 4, read_u32(raw + 0x20 + i * 4) ^ key);

    const uint8_t* ord = GEN3_ORDERS[pid % 24];
    int pos[4] = {0, 0, 0, 0};
    for (int i = 0; i < 4; ++i) pos[ord[i]] = i * 12;

    uint16_t natDex = gen3_to_natdex(read_u16(dec + pos[0] + 0));
    if (natDex == 0) return false;

    out.box = box; out.slot = slot; out.pid = pid; out.otid = otid;
    out.natDex = natDex;
    out.heldItem = read_u16(dec + pos[0] + 2);
    out.exp = read_u32(dec + pos[0] + 4);
    out.level = estimate_level(out.exp);
    out.ppBonuses = dec[pos[0] + 8];
    out.language = raw[0x12];
    out.markings = raw[0x1B];
    std::memcpy(out.nickRaw, raw + 0x08, 10);
    std::memcpy(out.otRaw, raw + 0x14, 7);

    std::string nick = decode_gen3_ascii(out.nickRaw, 10);
    std::snprintf(out.nickAscii, sizeof(out.nickAscii), "%s", nick.empty() ? "POKEMON" : nick.c_str());

    uint16_t tid = static_cast<uint16_t>(otid & 0xFFFF);
    uint16_t sid = static_cast<uint16_t>(otid >> 16);
    out.isShiny = ((tid ^ sid ^ static_cast<uint16_t>(pid >> 16) ^ static_cast<uint16_t>(pid & 0xFFFF)) < 8);

    out.hasHM = false;
    for (int i = 0; i < 4; ++i) {
        out.moves[i] = read_u16(dec + pos[1] + i * 2);
        out.pp[i] = dec[pos[1] + 8 + i];
        if (is_gen3_hm(out.moves[i])) out.hasHM = true;
    }
    for (int i = 0; i < 6; ++i) {
        out.evs[i] = dec[pos[2] + i];
        out.contest[i] = dec[pos[2] + 6 + i];
    }

    out.pokerus = dec[pos[3] + 0];
    uint16_t origins = read_u16(dec + pos[3] + 2);
    out.gameOfOrigin = (origins >> 7) & 0x0F;
    out.pokeball = (origins >> 11) & 0x0F;
    out.otGender = (origins >> 15) & 0x01;

    uint32_t ivWord = read_u32(dec + pos[3] + 4);
    for (int i = 0; i < 6; ++i) out.ivs[i] = (ivWord >> (i * 5)) & 0x1F;
    out.isEgg = ((ivWord >> 30) & 1) || (flags & 0x04);
    out.hasMail = (out.heldItem >= 121 && out.heldItem <= 132);

    uint32_t rib = read_u32(dec + pos[3] + 8);
    out.ribbons = rib & 0x7FFFFFFF;
    out.fateful = (rib >> 31) & 1;
    return true;
}

inline int find_gen3_active_slot(const uint8_t* sav, size_t size) {
    if (size < GEN3_SECTOR_SIZE * 28) return 0;
    uint32_t bestIdx[2] = {0, 0};
    bool valid[2] = {false, false};
    for (int slot = 0; slot < 2; ++slot) {
        for (int i = 0; i < GEN3_NUM_SECTORS; ++i) {
            const uint8_t* sec = sav + (slot * GEN3_NUM_SECTORS + i) * GEN3_SECTOR_SIZE;
            if (read_u32(sec + 0xFF8) == GEN3_MAGIC) {
                valid[slot] = true;
                uint32_t saveIdx = read_u32(sec + 0xFFC);
                if (saveIdx > bestIdx[slot]) bestIdx[slot] = saveIdx;
            }
        }
    }
    if (valid[1] && (!valid[0] || bestIdx[1] > bestIdx[0])) return 1;
    return 0;
}

inline void read_gen3_trainer_info(const uint8_t* sav, size_t size, std::string& outName, uint16_t& outTid) {
    outName = "TRAINER";
    outTid = 0;
    if (size < GEN3_SECTOR_SIZE * GEN3_NUM_SECTORS) return;
    int activeSlot = find_gen3_active_slot(sav, size);
    for (int i = 0; i < GEN3_NUM_SECTORS; ++i) {
        const uint8_t* sec = sav + (activeSlot * GEN3_NUM_SECTORS + i) * GEN3_SECTOR_SIZE;
        if (read_u16(sec + 0xFF4) == 0) {
            std::string decoded = decode_gen3_ascii(sec + 0x00, 7);
            if (!decoded.empty()) outName = decoded;
            outTid = read_u16(sec + 0x0A);
            return;
        }
    }
}

inline bool is_valid_gen3_save(const uint8_t* sav, size_t size) {
    if (size < GEN3_SECTOR_SIZE * GEN3_NUM_SECTORS || size > 0x24000) return false;
    int maxSlots = (size >= GEN3_SECTOR_SIZE * 28) ? 2 : 1;
    int bestValid = 0;
    for (int slot = 0; slot < maxSlots; ++slot) {
        int slotValid = 0;
        for (int i = 0; i < GEN3_NUM_SECTORS; ++i) {
            const uint8_t* sec = sav + (slot * GEN3_NUM_SECTORS + i) * GEN3_SECTOR_SIZE;
            if (read_u32(sec + 0xFF8) == GEN3_MAGIC) ++slotValid;
        }
        if (slotValid > bestValid) bestValid = slotValid;
    }
    return bestValid >= 10;
}

inline void load_gen3_pc_pokemon(const uint8_t* sav, size_t size, std::vector<PK3Info>& outList) {
    outList.clear();
    if (size < GEN3_SECTOR_SIZE * GEN3_NUM_SECTORS) return;
    int activeSlot = find_gen3_active_slot(sav, size);
    const uint8_t* secById[14] = { nullptr };
    for (int i = 0; i < GEN3_NUM_SECTORS; ++i) {
        const uint8_t* sec = sav + (activeSlot * GEN3_NUM_SECTORS + i) * GEN3_SECTOR_SIZE;
        uint16_t id = read_u16(sec + 0xFF4);
        if (id < 14) secById[id] = sec;
    }
    uint8_t pcBuf[33744];
    std::memset(pcBuf, 0, sizeof(pcBuf));
    size_t writePos = 0;
    for (int id = 5; id <= 13; ++id) {
        size_t chunk = (id == 13) ? 2000 : 3968;
        if (secById[id] && writePos + chunk <= sizeof(pcBuf)) {
            std::memcpy(pcBuf + writePos, secById[id], chunk);
        }
        writePos += chunk;
    }
    // 4-byte current box header followed by 14 boxes x 30 slots x 80 bytes
    for (int b = 0; b < 14; ++b) {
        for (int s = 0; s < 30; ++s) {
            size_t off = 4 + static_cast<size_t>(b * 30 + s) * GEN3_PK3_SIZE;
            if (off + GEN3_PK3_SIZE > sizeof(pcBuf)) break;
            PK3Info mon{};
            if (parse_pk3(pcBuf + off, b, s, mon)) {
                outList.push_back(mon);
            }
        }
    }
}

inline void remove_gen3_pc_slots_inplace(uint8_t* sav, size_t size, const PK3Info* targets, int count) {
    if (size < GEN3_SECTOR_SIZE * GEN3_NUM_SECTORS || count <= 0) return;
    int activeSlot = find_gen3_active_slot(sav, size);
    uint8_t* secById[14] = { nullptr };
    for (int i = 0; i < GEN3_NUM_SECTORS; ++i) {
        uint8_t* sec = sav + (activeSlot * GEN3_NUM_SECTORS + i) * GEN3_SECTOR_SIZE;
        uint16_t id = read_u16(sec + 0xFF4);
        if (id < 14) secById[id] = sec;
    }
    uint8_t pcBuf[33744];
    std::memset(pcBuf, 0, sizeof(pcBuf));
    size_t pos = 0;
    for (int id = 5; id <= 13; ++id) {
        size_t chunk = (id == 13) ? 2000 : 3968;
        if (secById[id] && pos + chunk <= sizeof(pcBuf)) {
            std::memcpy(pcBuf + pos, secById[id], chunk);
        }
        pos += chunk;
    }
    for (int i = 0; i < count; ++i) {
        size_t off = 4 + static_cast<size_t>(targets[i].box * 30 + targets[i].slot) * GEN3_PK3_SIZE;
        if (off + GEN3_PK3_SIZE <= sizeof(pcBuf)) {
            std::memset(pcBuf + off, 0, GEN3_PK3_SIZE);
        }
    }
    pos = 0;
    for (int id = 5; id <= 13; ++id) {
        size_t chunk = (id == 13) ? 2000 : 3968;
        if (secById[id] && pos + chunk <= sizeof(pcBuf)) {
            std::memcpy(secById[id], pcBuf + pos, chunk);
            write_u16(secById[id] + 0xFF6, gen3_sector_checksum(secById[id], static_cast<uint16_t>(id)));
        }
        pos += chunk;
    }
}
