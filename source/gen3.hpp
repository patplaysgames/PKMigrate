#pragma once
#include <cctype>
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

// Official Gen 3 (Pokemon Emerald) species table for National Dex #0..#386:
// { baseHP, baseAtk, baseDef, baseSpe, baseSpA, baseSpD, ability1, ability2, genderThreshold, growthRate }
// growthRate: 0=MediumFast, 1=Erratic, 2=Fluctuating, 3=MediumSlow, 4=Fast, 5=Slow
static constexpr uint8_t GEN3_SPECIES_DATA[387][10] = {
    {0,0,0,0,0,0,0,0,255,0},
    {45,49,49,45,65,65,65,0,31,3},
    {60,62,63,60,80,80,65,0,31,3},
    {80,82,83,80,100,100,65,0,31,3},
    {39,52,43,65,60,50,66,0,31,3},
    {58,64,58,80,80,65,66,0,31,3},
    {78,84,78,100,109,85,66,0,31,3},
    {44,48,65,43,50,64,67,0,31,3},
    {59,63,80,58,65,80,67,0,31,3},
    {79,83,100,78,85,105,67,0,31,3},
    {45,30,35,45,20,20,19,0,127,0},
    {50,20,55,30,25,25,61,0,127,0},
    {60,45,50,70,80,80,14,0,127,0},
    {40,35,30,50,20,20,19,0,127,0},
    {45,25,50,35,25,25,61,0,127,0},
    {65,80,40,75,45,80,68,0,127,0},
    {40,45,40,56,35,35,51,0,127,3},
    {63,60,55,71,50,50,51,0,127,3},
    {83,80,75,91,70,70,51,0,127,3},
    {30,56,35,72,25,35,50,62,127,0},
    {55,81,60,97,50,70,50,62,127,0},
    {40,60,30,70,31,31,51,0,127,0},
    {65,90,65,100,61,61,51,0,127,0},
    {35,60,44,55,40,54,22,61,127,0},
    {60,85,69,80,65,79,22,61,127,0},
    {35,55,30,90,50,40,9,0,127,0},
    {60,90,55,100,90,80,9,0,127,0},
    {50,75,85,40,20,30,8,0,127,0},
    {75,100,110,65,45,55,8,0,127,0},
    {55,47,52,41,40,40,38,0,254,3},
    {70,62,67,56,55,55,38,0,254,3},
    {90,82,87,76,75,85,38,0,254,3},
    {46,57,40,50,40,40,38,0,0,3},
    {61,72,57,65,55,55,38,0,0,3},
    {81,92,77,85,85,75,38,0,0,3},
    {70,45,48,35,60,65,56,0,191,4},
    {95,70,73,60,85,90,56,0,191,4},
    {38,41,40,65,50,65,18,0,191,0},
    {73,76,75,100,81,100,18,0,191,0},
    {115,45,20,20,45,25,56,0,191,4},
    {140,70,45,45,75,50,56,0,191,4},
    {40,45,35,55,30,40,39,0,127,0},
    {75,80,70,90,65,75,39,0,127,0},
    {45,50,55,30,75,65,34,0,127,3},
    {60,65,70,40,85,75,34,0,127,3},
    {75,80,85,50,100,90,34,0,127,3},
    {35,70,55,25,45,55,27,0,127,0},
    {60,95,80,30,60,80,27,0,127,0},
    {60,55,50,45,40,55,14,0,127,0},
    {70,65,60,90,90,75,19,0,127,0},
    {10,55,25,95,35,45,8,71,127,0},
    {35,80,50,120,50,70,8,71,127,0},
    {40,45,35,90,40,40,53,0,127,0},
    {65,70,60,115,65,65,7,0,127,0},
    {50,52,48,55,65,50,6,13,127,0},
    {80,82,78,85,95,80,6,13,127,0},
    {40,80,35,70,35,45,72,0,127,0},
    {65,105,60,95,60,70,72,0,127,0},
    {55,70,45,60,70,50,22,18,63,5},
    {90,110,80,95,100,80,22,18,63,5},
    {40,50,40,90,40,40,11,6,127,3},
    {65,65,65,90,50,50,11,6,127,3},
    {90,85,95,70,70,90,11,6,127,3},
    {25,20,15,90,105,55,28,39,63,3},
    {40,35,30,105,120,70,28,39,63,3},
    {55,50,45,120,135,85,28,39,63,3},
    {70,80,50,35,35,35,62,0,63,3},
    {80,100,70,45,50,60,62,0,63,3},
    {90,130,80,55,65,85,62,0,63,3},
    {50,75,35,40,70,30,34,0,127,3},
    {65,90,50,55,85,45,34,0,127,3},
    {80,105,65,70,100,60,34,0,127,3},
    {40,40,35,70,50,100,29,64,127,5},
    {80,70,65,100,80,120,29,64,127,5},
    {40,80,100,20,30,30,69,5,127,3},
    {55,95,115,35,45,45,69,5,127,3},
    {80,110,130,45,55,65,69,5,127,3},
    {50,85,55,90,65,65,50,18,127,0},
    {65,100,70,105,80,80,50,18,127,0},
    {90,65,65,15,40,40,12,20,127,0},
    {95,75,110,30,100,80,12,20,127,0},
    {25,35,70,45,95,55,42,5,255,0},
    {50,60,95,70,120,70,42,5,255,0},
    {52,65,55,60,58,62,51,39,127,0},
    {35,85,45,75,35,35,50,48,127,0},
    {60,110,70,100,60,60,50,48,127,0},
    {65,45,55,45,45,70,47,0,127,0},
    {90,70,80,70,70,95,47,0,127,0},
    {80,80,50,25,40,50,1,60,127,0},
    {105,105,75,50,65,100,1,60,127,0},
    {30,65,100,40,45,25,75,0,127,5},
    {50,95,180,70,85,45,75,0,127,5},
    {30,35,30,80,100,35,26,0,127,3},
    {45,50,45,95,115,55,26,0,127,3},
    {60,65,60,110,130,75,26,0,127,3},
    {35,45,160,70,30,45,69,5,127,0},
    {60,48,45,42,43,90,15,0,127,0},
    {85,73,70,67,73,115,15,0,127,0},
    {30,105,90,50,25,25,52,75,127,0},
    {55,130,115,75,50,50,52,75,127,0},
    {40,30,50,100,55,55,43,9,255,0},
    {60,50,70,140,80,80,43,9,255,0},
    {60,40,80,40,60,45,34,0,127,5},
    {95,95,85,55,125,65,34,0,127,5},
    {50,50,95,35,40,50,69,31,127,0},
    {60,80,110,45,50,80,69,31,127,0},
    {50,120,53,87,35,110,7,0,0,0},
    {50,105,79,76,35,110,51,0,0,0},
    {90,55,75,30,60,75,20,12,127,0},
    {40,65,95,35,60,45,26,0,127,0},
    {65,90,120,60,85,70,26,0,127,0},
    {80,85,95,25,30,30,31,69,127,5},
    {105,130,120,40,45,45,31,69,127,5},
    {250,5,5,50,35,105,30,32,254,4},
    {65,55,115,60,100,40,34,0,127,0},
    {105,95,80,90,40,80,48,0,254,0},
    {30,40,70,60,70,25,33,0,127,0},
    {55,65,95,85,95,45,38,0,127,0},
    {45,67,60,63,35,50,33,41,127,0},
    {80,92,65,68,65,80,33,41,127,0},
    {30,45,55,85,70,55,35,30,255,5},
    {60,75,85,115,100,85,35,30,255,5},
    {40,45,65,90,100,120,43,0,127,0},
    {70,110,80,105,55,80,68,0,127,0},
    {65,50,35,95,115,95,12,0,254,0},
    {65,83,57,105,95,85,9,0,63,0},
    {65,95,57,93,100,85,49,0,63,0},
    {65,125,100,85,55,70,52,0,127,5},
    {75,100,95,110,40,70,22,0,0,5},
    {20,10,55,80,15,20,33,0,127,5},
    {95,125,79,81,60,100,22,0,127,5},
    {130,85,80,60,85,95,11,75,127,5},
    {48,48,48,48,48,48,7,0,255,0},
    {55,55,50,55,45,65,50,0,31,0},
    {130,65,60,65,110,95,11,0,31,0},
    {65,65,60,130,110,95,10,0,31,0},
    {65,130,60,65,95,110,18,0,31,0},
    {65,60,70,40,85,75,36,0,255,0},
    {35,40,100,35,90,55,33,75,31,0},
    {70,60,125,55,115,70,33,75,31,0},
    {30,80,90,55,55,45,33,4,31,0},
    {60,115,105,80,65,70,33,4,31,0},
    {80,105,65,130,60,75,69,46,31,5},
    {160,110,65,30,65,110,17,47,31,5},
    {90,85,100,85,95,125,46,0,255,5},
    {90,90,85,100,125,90,46,0,255,5},
    {90,100,90,90,125,85,46,0,255,5},
    {41,64,45,50,50,50,61,0,127,5},
    {61,84,65,70,70,70,61,0,127,5},
    {91,134,95,80,100,100,39,0,127,5},
    {106,110,90,130,154,90,46,0,255,5},
    {100,100,100,100,100,100,28,0,255,3},
    {45,49,65,45,49,65,65,0,31,3},
    {60,62,80,60,63,80,65,0,31,3},
    {80,82,100,80,83,100,65,0,31,3},
    {39,52,43,65,60,50,66,0,31,3},
    {58,64,58,80,80,65,66,0,31,3},
    {78,84,78,100,109,85,66,0,31,3},
    {50,65,64,43,44,48,67,0,31,3},
    {65,80,80,58,59,63,67,0,31,3},
    {85,105,100,78,79,83,67,0,31,3},
    {35,46,34,20,35,45,50,51,127,0},
    {85,76,64,90,45,55,50,51,127,0},
    {60,30,30,50,36,56,15,51,127,0},
    {100,50,50,70,76,96,15,51,127,0},
    {40,20,30,55,40,80,68,48,127,4},
    {55,35,50,85,55,110,68,48,127,4},
    {40,60,40,30,40,40,68,15,127,4},
    {70,90,70,40,60,60,68,15,127,4},
    {85,90,80,130,70,80,39,0,127,0},
    {75,38,38,67,56,56,10,35,127,5},
    {125,58,58,67,76,76,10,35,127,5},
    {20,40,15,60,35,35,9,0,127,0},
    {50,25,28,15,45,55,56,0,191,4},
    {90,30,15,15,40,20,56,0,191,4},
    {35,20,65,20,40,65,55,32,31,4},
    {55,40,85,40,80,105,55,32,31,4},
    {40,50,45,70,70,45,28,48,127,0},
    {65,75,70,95,95,70,28,48,127,0},
    {55,40,40,35,65,45,9,0,127,3},
    {70,55,55,45,80,60,9,0,127,3},
    {90,75,75,55,115,90,9,0,127,3},
    {75,80,85,50,90,100,34,0,127,3},
    {70,20,50,40,20,50,47,37,127,4},
    {100,50,80,50,50,80,47,37,127,4},
    {70,100,115,30,30,65,5,69,127,0},
    {90,75,75,70,90,100,11,6,127,3},
    {35,35,40,50,35,55,34,0,127,3},
    {55,45,50,80,45,65,34,0,127,3},
    {75,55,70,110,55,85,34,0,127,3},
    {55,70,55,85,40,55,50,53,127,4},
    {30,30,30,30,30,30,34,0,127,3},
    {75,75,55,30,105,85,34,0,127,3},
    {65,65,45,95,75,45,3,14,127,0},
    {55,45,45,15,25,25,6,11,127,0},
    {95,85,85,35,65,65,6,11,127,0},
    {65,65,60,110,130,95,28,0,31,0},
    {95,65,110,65,60,130,28,0,31,0},
    {60,85,42,91,85,42,15,0,127,3},
    {95,75,80,30,100,110,12,20,127,0},
    {60,60,60,85,85,85,26,0,127,4},
    {48,72,48,48,72,48,26,0,255,0},
    {190,33,58,33,33,58,23,0,127,0},
    {70,80,65,85,90,65,39,48,127,0},
    {50,65,90,15,35,35,5,0,127,0},
    {75,90,140,40,60,60,5,0,127,0},
    {100,70,70,45,65,65,32,50,127,0},
    {65,75,105,85,35,65,52,8,127,3},
    {75,85,200,30,55,65,69,5,127,0},
    {60,80,50,30,40,40,22,50,191,4},
    {90,120,75,45,60,60,22,22,191,4},
    {65,95,75,85,55,55,38,33,127,0},
    {70,130,100,65,55,80,68,0,127,0},
    {20,10,230,5,10,230,5,0,127,3},
    {80,125,75,85,40,95,68,62,127,5},
    {55,95,55,115,35,75,39,51,127,3},
    {60,80,50,40,50,50,53,0,127,0},
    {90,130,75,55,75,75,62,0,127,0},
    {40,40,40,20,70,40,40,49,127,0},
    {50,50,120,30,80,80,40,49,127,0},
    {50,50,40,50,30,30,12,0,127,5},
    {100,100,80,50,60,60,12,0,127,5},
    {55,55,85,35,65,85,55,30,191,4},
    {35,65,35,65,65,35,55,0,127,0},
    {75,105,75,45,105,75,21,0,127,0},
    {45,55,45,75,65,45,72,55,127,4},
    {65,40,70,70,80,140,33,11,127,5},
    {65,80,140,70,40,70,51,5,127,5},
    {45,60,30,65,80,50,48,18,127,5},
    {75,90,50,95,110,80,48,18,127,5},
    {75,95,95,85,95,95,33,0,127,0},
    {90,60,60,40,40,40,53,0,127,0},
    {90,120,120,50,60,60,5,0,127,0},
    {85,80,90,60,105,95,36,0,255,0},
    {73,95,62,85,85,65,22,0,127,5},
    {55,20,35,75,20,45,20,0,127,4},
    {35,35,35,35,35,35,62,0,0,0},
    {50,95,95,70,35,110,22,0,0,0},
    {45,30,15,65,85,65,12,0,254,0},
    {45,63,37,95,65,55,9,0,63,0},
    {45,75,37,83,70,55,49,0,63,0},
    {95,80,105,100,40,70,47,0,254,5},
    {255,10,10,55,75,135,30,32,254,4},
    {90,85,75,115,115,100,46,0,255,5},
    {115,115,85,100,90,75,46,0,255,5},
    {100,75,115,85,90,115,46,0,255,5},
    {50,64,50,41,45,50,62,0,127,5},
    {70,84,70,51,65,70,61,0,127,5},
    {100,134,110,61,95,100,45,0,127,5},
    {106,90,130,110,90,154,46,0,255,5},
    {106,130,90,90,110,154,46,0,255,5},
    {100,100,100,100,100,100,30,0,255,3},
    {40,45,35,70,65,55,65,0,31,3},
    {50,65,45,95,85,65,65,0,31,3},
    {70,85,65,120,105,85,65,0,31,3},
    {45,60,40,45,70,50,66,0,31,3},
    {60,85,60,55,85,60,66,0,31,3},
    {80,120,70,80,110,70,66,0,31,3},
    {50,70,50,40,50,50,67,0,31,3},
    {70,85,70,50,60,70,67,0,31,3},
    {100,110,90,60,85,90,67,0,31,3},
    {35,55,35,35,30,30,50,0,127,0},
    {70,90,70,70,60,60,22,0,127,0},
    {38,30,41,60,30,41,53,0,127,0},
    {78,70,61,100,50,61,53,0,127,0},
    {45,45,35,20,20,30,19,0,127,0},
    {50,35,55,15,25,25,61,0,127,0},
    {60,70,50,65,90,50,68,0,127,0},
    {50,35,55,15,25,25,61,0,127,0},
    {60,50,70,65,50,90,19,0,127,0},
    {40,30,30,30,40,50,33,44,127,3},
    {60,50,50,50,60,70,33,44,127,3},
    {80,70,70,70,90,100,33,44,127,3},
    {40,40,50,30,30,30,34,48,127,3},
    {70,70,40,60,60,40,34,48,127,3},
    {90,100,60,80,90,60,34,48,127,3},
    {40,55,30,85,30,30,62,0,127,3},
    {60,85,60,125,50,50,62,0,127,3},
    {40,30,30,85,55,30,51,0,127,0},
    {60,50,100,65,85,70,51,0,127,0},
    {28,25,25,40,45,35,28,36,127,5},
    {38,35,35,50,65,55,28,36,127,5},
    {68,65,65,80,125,115,28,36,127,5},
    {40,30,32,65,50,52,33,0,127,0},
    {70,60,62,60,80,82,22,0,127,0},
    {60,40,60,35,40,60,27,0,127,2},
    {60,130,80,70,60,60,27,0,127,2},
    {60,60,60,30,35,35,54,0,127,5},
    {80,80,80,90,55,55,72,0,127,5},
    {150,160,100,100,95,65,54,0,127,5},
    {31,45,90,40,30,30,14,0,127,1},
    {61,90,45,160,50,50,3,0,127,1},
    {1,90,45,40,30,30,25,0,255,1},
    {64,51,23,28,51,23,43,0,127,3},
    {84,71,43,48,71,43,43,0,127,3},
    {104,91,63,68,91,63,43,0,127,3},
    {72,60,30,25,20,30,47,62,63,2},
    {144,120,60,50,40,60,47,62,63,2},
    {50,20,40,20,20,40,47,37,191,4},
    {30,45,135,30,45,90,5,42,127,0},
    {50,45,45,50,35,35,56,0,191,4},
    {70,65,65,70,55,55,56,0,191,4},
    {50,75,75,50,65,65,51,0,127,3},
    {50,85,85,50,55,55,52,22,127,4},
    {50,70,100,30,40,40,5,69,127,5},
    {60,90,140,40,50,50,5,69,127,5},
    {70,110,180,50,60,60,5,69,127,5},
    {30,40,55,60,40,55,74,0,127,0},
    {60,60,75,80,60,75,74,0,127,0},
    {40,45,40,65,65,40,9,31,127,5},
    {70,75,60,105,105,60,9,31,127,5},
    {60,50,40,95,85,75,57,0,127,0},
    {60,40,50,95,75,85,58,0,127,0},
    {65,73,55,85,47,75,35,68,0,1},
    {65,47,55,85,73,75,12,0,254,2},
    {50,60,45,65,100,80,30,38,127,3},
    {70,43,53,40,43,53,64,60,127,2},
    {100,73,83,55,73,83,64,60,127,2},
    {45,90,20,65,65,20,24,0,127,5},
    {70,120,40,95,95,40,24,0,127,5},
    {130,70,35,60,70,35,41,12,127,2},
    {170,90,45,60,90,45,41,12,127,2},
    {60,60,40,35,65,45,12,0,127,0},
    {70,100,70,40,105,75,40,0,127,0},
    {70,85,140,20,85,70,73,0,127,0},
    {60,25,35,60,70,80,47,20,127,4},
    {80,45,65,80,90,110,47,20,127,4},
    {60,60,60,60,60,60,20,0,127,4},
    {45,100,45,10,45,45,52,71,127,3},
    {50,70,50,70,50,50,26,26,127,3},
    {80,100,80,100,80,80,26,26,127,3},
    {50,85,40,35,85,40,8,0,127,3},
    {70,115,60,55,115,60,8,0,127,3},
    {45,40,60,50,40,75,30,0,127,1},
    {75,70,90,80,70,105,30,0,127,1},
    {73,115,60,90,60,60,17,0,127,1},
    {73,100,60,65,100,60,61,0,127,2},
    {70,55,65,70,95,85,26,0,255,4},
    {70,95,85,70,55,65,26,0,255,4},
    {50,48,43,60,46,41,12,0,127,0},
    {110,78,73,60,76,71,12,0,127,0},
    {43,80,65,35,50,35,52,75,127,2},
    {63,120,85,55,90,55,52,75,127,2},
    {40,40,55,55,40,70,26,0,255,0},
    {60,70,105,75,70,120,26,0,255,0},
    {66,41,77,23,61,87,21,0,31,1},
    {86,81,97,43,81,107,21,0,31,1},
    {45,95,50,75,40,50,4,0,31,1},
    {75,125,100,45,70,80,4,0,31,1},
    {20,15,20,80,10,55,33,0,127,1},
    {95,60,79,81,100,125,63,0,127,1},
    {70,70,70,70,70,70,59,0,127,0},
    {60,90,70,40,60,120,16,0,127,3},
    {44,75,35,45,63,33,15,0,127,4},
    {64,115,65,65,83,63,15,0,127,4},
    {20,40,90,25,30,90,26,0,127,4},
    {40,70,130,25,60,130,46,0,127,4},
    {99,68,83,51,72,87,34,0,127,5},
    {65,50,70,65,95,80,26,0,127,4},
    {65,130,60,75,75,60,46,0,127,3},
    {95,23,48,23,23,48,23,0,127,0},
    {50,50,50,50,50,50,39,0,127,0},
    {80,80,80,80,80,80,39,0,127,0},
    {70,40,50,25,55,50,47,0,127,3},
    {90,60,70,45,75,70,47,0,127,3},
    {110,80,90,65,95,90,47,0,127,3},
    {35,64,85,32,74,55,75,0,127,1},
    {55,104,105,52,94,75,33,0,127,1},
    {55,84,105,52,114,75,33,0,127,1},
    {100,90,130,55,45,65,33,69,31,5},
    {43,30,55,97,40,65,33,0,191,4},
    {45,75,60,50,40,30,69,0,127,5},
    {65,95,100,50,60,50,69,0,127,5},
    {95,135,80,100,110,80,22,0,127,5},
    {40,55,80,30,35,60,29,0,255,5},
    {60,75,100,50,55,80,29,0,255,5},
    {80,135,130,70,95,90,29,0,255,5},
    {80,100,200,50,50,100,29,0,255,5},
    {80,50,100,50,100,200,29,0,255,5},
    {80,75,150,50,75,150,29,0,255,5},
    {80,80,90,110,110,130,26,0,254,5},
    {80,90,80,110,130,110,26,0,0,5},
    {100,100,90,90,150,140,2,0,255,5},
    {100,150,140,90,100,90,70,0,255,5},
    {105,150,90,95,150,90,77,0,255,5},
    {100,100,100,100,100,100,32,0,255,5},
    {50,150,50,150,150,50,46,0,255,5}
};

static constexpr const char* GEN3_SPECIES_NAMES[387] = {
    "NONE","BULBASAUR","IVYSAUR","VENUSAUR","CHARMANDER","CHARMELEON","CHARIZARD","SQUIRTLE","WARTORTLE","BLASTOISE","CATERPIE","METAPOD",
    "BUTTERFREE","WEEDLE","KAKUNA","BEEDRILL","PIDGEY","PIDGEOTTO","PIDGEOT","RATTATA","RATICATE","SPEAROW","FEAROW","EKANS",
    "ARBOK","PIKACHU","RAICHU","SANDSHREW","SANDSLASH","NIDORANF","NIDORINA","NIDOQUEEN","NIDORANM","NIDORINO","NIDOKING","CLEFAIRY",
    "CLEFABLE","VULPIX","NINETALES","JIGGLYPUFF","WIGGLYTUFF","ZUBAT","GOLBAT","ODDISH","GLOOM","VILEPLUME","PARAS","PARASECT",
    "VENONAT","VENOMOTH","DIGLETT","DUGTRIO","MEOWTH","PERSIAN","PSYDUCK","GOLDUCK","MANKEY","PRIMEAPE","GROWLITHE","ARCANINE",
    "POLIWAG","POLIWHIRL","POLIWRATH","ABRA","KADABRA","ALAKAZAM","MACHOP","MACHOKE","MACHAMP","BELLSPROUT","WEEPINBELL","VICTREEBEL",
    "TENTACOOL","TENTACRUEL","GEODUDE","GRAVELER","GOLEM","PONYTA","RAPIDASH","SLOWPOKE","SLOWBRO","MAGNEMITE","MAGNETON","FARFETCH'D",
    "DODUO","DODRIO","SEEL","DEWGONG","GRIMER","MUK","SHELLDER","CLOYSTER","GASTLY","HAUNTER","GENGAR","ONIX",
    "DROWZEE","HYPNO","KRABBY","KINGLER","VOLTORB","ELECTRODE","EXEGGCUTE","EXEGGUTOR","CUBONE","MAROWAK","HITMONLEE","HITMONCHAN",
    "LICKITUNG","KOFFING","WEEZING","RHYHORN","RHYDON","CHANSEY","TANGELA","KANGASKHAN","HORSEA","SEADRA","GOLDEEN","SEAKING",
    "STARYU","STARMIE","MR. MIME","SCYTHER","JYNX","ELECTABUZZ","MAGMAR","PINSIR","TAUROS","MAGIKARP","GYARADOS","LAPRAS",
    "DITTO","EEVEE","VAPOREON","JOLTEON","FLAREON","PORYGON","OMANYTE","OMASTAR","KABUTO","KABUTOPS","AERODACTYL","SNORLAX",
    "ARTICUNO","ZAPDOS","MOLTRES","DRATINI","DRAGONAIR","DRAGONITE","MEWTWO","MEW","CHIKORITA","BAYLEEF","MEGANIUM","CYNDAQUIL",
    "QUILAVA","TYPHLOSION","TOTODILE","CROCONAW","FERALIGATR","SENTRET","FURRET","HOOTHOOT","NOCTOWL","LEDYBA","LEDIAN","SPINARAK",
    "ARIADOS","CROBAT","CHINCHOU","LANTURN","PICHU","CLEFFA","IGGLYBUFF","TOGEPI","TOGETIC","NATU","XATU","MAREEP",
    "FLAAFFY","AMPHAROS","BELLOSSOM","MARILL","AZUMARILL","SUDOWOODO","POLITOED","HOPPIP","SKIPLOOM","JUMPLUFF","AIPOM","SUNKERN",
    "SUNFLORA","YANMA","WOOPER","QUAGSIRE","ESPEON","UMBREON","MURKROW","SLOWKING","MISDREAVUS","UNOWN","WOBBUFFET","GIRAFARIG",
    "PINECO","FORRETRESS","DUNSPARCE","GLIGAR","STEELIX","SNUBBULL","GRANBULL","QWILFISH","SCIZOR","SHUCKLE","HERACROSS","SNEASEL",
    "TEDDIURSA","URSARING","SLUGMA","MAGCARGO","SWINUB","PILOSWINE","CORSOLA","REMORAID","OCTILLERY","DELIBIRD","MANTINE","SKARMORY",
    "HOUNDOUR","HOUNDOOM","KINGDRA","PHANPY","DONPHAN","PORYGON2","STANTLER","SMEARGLE","TYROGUE","HITMONTOP","SMOOCHUM","ELEKID",
    "MAGBY","MILTANK","BLISSEY","RAIKOU","ENTEI","SUICUNE","LARVITAR","PUPITAR","TYRANITAR","LUGIA","HO-OH","CELEBI",
    "TREECKO","GROVYLE","SCEPTILE","TORCHIC","COMBUSKEN","BLAZIKEN","MUDKIP","MARSHTOMP","SWAMPERT","POOCHYENA","MIGHTYENA","ZIGZAGOON",
    "LINOONE","WURMPLE","SILCOON","BEAUTIFLY","CASCOON","DUSTOX","LOTAD","LOMBRE","LUDICOLO","SEEDOT","NUZLEAF","SHIFTRY",
    "TAILLOW","SWELLOW","WINGULL","PELIPPER","RALTS","KIRLIA","GARDEVOIR","SURSKIT","MASQUERAIN","SHROOMISH","BRELOOM","SLAKOTH",
    "VIGOROTH","SLAKING","NINCADA","NINJASK","SHEDINJA","WHISMUR","LOUDRED","EXPLOUD","MAKUHITA","HARIYAMA","AZURILL","NOSEPASS",
    "SKITTY","DELCATTY","SABLEYE","MAWILE","ARON","LAIRON","AGGRON","MEDITITE","MEDICHAM","ELECTRIKE","MANECTRIC","PLUSLE",
    "MINUN","VOLBEAT","ILLUMISE","ROSELIA","GULPIN","SWALOT","CARVANHA","SHARPEDO","WAILMER","WAILORD","NUMEL","CAMERUPT",
    "TORKOAL","SPOINK","GRUMPIG","SPINDA","TRAPINCH","VIBRAVA","FLYGON","CACNEA","CACTURNE","SWABLU","ALTARIA","ZANGOOSE",
    "SEVIPER","LUNATONE","SOLROCK","BARBOACH","WHISCASH","CORPHISH","CRAWDAUNT","BALTOY","CLAYDOL","LILEEP","CRADILY","ANORITH",
    "ARMALDO","FEEBAS","MILOTIC","CASTFORM","KECLEON","SHUPPET","BANETTE","DUSKULL","DUSCLOPS","TROPIUS","CHIMECHO","ABSOL",
    "WYNAUT","SNORUNT","GLALIE","SPHEAL","SEALEO","WALREIN","CLAMPERL","HUNTAIL","GOREBYSS","RELICANTH","LUVDISC","BAGON",
    "SHELGON","SALAMENCE","BELDUM","METANG","METAGROSS","REGIROCK","REGICE","REGISTEEL","LATIAS","LATIOS","KYOGRE","GROUDON",
    "RAYQUAZA","JIRACHI","DEOXYS"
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

inline uint32_t calc_gen3_exp_for_level(uint8_t growthRate, uint32_t level) {
    if (level <= 1) return 0;
    uint64_t n = level;
    uint64_t n3 = n * n * n;
    switch (growthRate) {
        case 0: // Medium Fast
            return static_cast<uint32_t>(n3);
        case 1: // Erratic
            if (n <= 50) return static_cast<uint32_t>((n3 * (100 - n)) / 50);
            if (n <= 68) return static_cast<uint32_t>((n3 * (150 - n)) / 100);
            if (n <= 98) return static_cast<uint32_t>((n3 * ((1911 - 10 * n) / 3)) / 500);
            return static_cast<uint32_t>((n3 * (160 - n)) / 100);
        case 2: // Fluctuating
            if (n <= 15) return static_cast<uint32_t>((n3 * ((n + 1) / 3 + 24)) / 50);
            if (n <= 36) return static_cast<uint32_t>((n3 * (n + 14)) / 50);
            return static_cast<uint32_t>((n3 * (n / 2 + 32)) / 50);
        case 3: { // Medium Slow
            int64_t val = static_cast<int64_t>((6 * n3) / 5) - static_cast<int64_t>(15 * n * n) + static_cast<int64_t>(100 * n) - 140;
            return val > 0 ? static_cast<uint32_t>(val) : 0u;
        }
        case 4: // Fast
            return static_cast<uint32_t>((4 * n3) / 5);
        case 5: // Slow
            return static_cast<uint32_t>((5 * n3) / 4);
        default:
            return static_cast<uint32_t>(n3);
    }
}

inline uint8_t calc_gen3_level(uint16_t natDex, uint32_t exp) {
    uint8_t growthRate = (natDex >= 1 && natDex <= 386) ? GEN3_SPECIES_DATA[natDex][9] : 0;
    uint8_t lvl = 1;
    for (uint32_t l = 2; l <= 100; ++l) {
        if (exp >= calc_gen3_exp_for_level(growthRate, l)) lvl = static_cast<uint8_t>(l);
        else break;
    }
    return lvl;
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
        else if (b == 0xAB) out.push_back('!');
        else if (b == 0xAC) out.push_back('?');
        else if (b == 0xAD || b == 0xB0) out.push_back('.');
        else if (b == 0xAE) out.push_back('-');
        else if (b == 0xB1 || b == 0xB2) out.push_back('"');
        else if (b == 0xB3 || b == 0xB4) out.push_back('\'');
        else if (b == 0xB5) out.push_back('M');
        else if (b == 0xB6) out.push_back('F');
        else if (b == 0xB8) out.push_back(',');
        else if (b == 0xBA) out.push_back('/');
        else out.push_back('?');
    }
    return out;
}

struct PK3Info {
    int box, slot;
    uint32_t pid, otid, exp, ribbons;
    uint16_t natDex, heldItem;
    uint8_t level, ppBonuses, language, markings, pokerus, gameOfOrigin, pokeball, otGender, abilityBit;
    uint16_t moves[4];
    uint8_t pp[4], evs[6], contest[6], ivs[6];
    bool isEgg, isShiny, fateful, hasHM, hasMail;
    uint8_t nickRaw[10], otRaw[7];
    char nickAscii[11];
};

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
    out.level = calc_gen3_level(out.natDex, out.exp);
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
    out.abilityBit = static_cast<uint8_t>((ivWord >> 31) & 1);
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
    std::vector<uint8_t> pcBuf(33744, 0);
    size_t writePos = 0;
    for (int id = 5; id <= 13; ++id) {
        size_t chunk = (id == 13) ? 2000 : 3968;
        if (secById[id] && writePos + chunk <= pcBuf.size()) {
            std::memcpy(pcBuf.data() + writePos, secById[id], chunk);
        }
        writePos += chunk;
    }
    // 4-byte current box header followed by 14 boxes x 30 slots x 80 bytes
    for (int b = 0; b < 14; ++b) {
        for (int s = 0; s < 30; ++s) {
            size_t off = 4 + static_cast<size_t>(b * 30 + s) * GEN3_PK3_SIZE;
            if (off + GEN3_PK3_SIZE > pcBuf.size()) break;
            PK3Info mon{};
            if (parse_pk3(pcBuf.data() + off, b, s, mon)) {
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
    std::vector<uint8_t> pcBuf(33744, 0);
    size_t pos = 0;
    for (int id = 5; id <= 13; ++id) {
        size_t chunk = (id == 13) ? 2000 : 3968;
        if (secById[id] && pos + chunk <= pcBuf.size()) {
            std::memcpy(pcBuf.data() + pos, secById[id], chunk);
        }
        pos += chunk;
    }
    for (int i = 0; i < count; ++i) {
        size_t off = 4 + static_cast<size_t>(targets[i].box * 30 + targets[i].slot) * GEN3_PK3_SIZE;
        if (off + GEN3_PK3_SIZE <= pcBuf.size()) {
            std::memset(pcBuf.data() + off, 0, GEN3_PK3_SIZE);
        }
    }
    pos = 0;
    for (int id = 5; id <= 13; ++id) {
        size_t chunk = (id == 13) ? 2000 : 3968;
        if (secById[id] && pos + chunk <= pcBuf.size()) {
            std::memcpy(secById[id], pcBuf.data() + pos, chunk);
            write_u16(secById[id] + 0xFF6, gen3_sector_checksum(secById[id], static_cast<uint16_t>(id)));
        }
        pos += chunk;
    }
}
