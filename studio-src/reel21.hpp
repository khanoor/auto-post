// s21 "Indradhanush kaise banta hai?" - text, banners, captions, cards (times from timeline21.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out21"; constexpr int KEY = 4;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9,
       C0a, C0b, C1a, C1b, C2a, C2b, C2c, C2d, C3a, C3b, C5a, C5b, PV, PI_, PB, PG, PY, PO, PR, QM, NT };
constexpr TDef TX[NT] = {
    {0, 36, "INDRADHANUSH KA RAAZ"}, {0, 36, "BAARISH KE BAAD"}, {0, 36, "REFRACTION - ROSHNI MUDI"}, {0, 36, "7 RANG"},
    {0, 36, "V I B G Y O R"}, {0, 36, "SURAJ KI ULTI TARAF"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "INDRADHANUSH KAISE BANTA HAI?"}, {0, 54, "HAWA MEIN LAAKHON BOONDEIN"},
    {0, 54, "ROSHNI BOOND MEIN GHUSI"}, {0, 54, "AUR MUD GAYI!"}, {0, 54, "SAFED ROSHNI = 7 RANG!"}, {0, 54, "V - I - B - G - Y - O - R"},
    {0, 54, "SURAJ KI ULTI TARAF!"}, {0, 50, "AAPNE AAKHIRI BAAR KAB DEKHA?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "RAINBOW KAISE?"}, {0, 40, "LAAKHON BOONDEIN"}, {0, 34, "HAWA MEIN TAIRTI"},
    {0, 40, "ROSHNI"}, {0, 34, "BOOND MEIN GHUSI"}, {0, 40, "MUD GAYI!"}, {0, 34, "REFRACTION"},
    {0, 40, "SAFED ROSHNI"}, {0, 34, "7 RANGON MEIN BANTI"}, {0, 40, "SURAJ PEECHHE"}, {0, 34, "RAINBOW SAAMNE"},
    {0, 40, "V"}, {0, 40, "I"}, {0, 40, "B"}, {0, 40, "G"}, {0, 40, "Y"}, {0, 40, "O"}, {0, 40, "R"}, {0, 120, "?"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {PH[2][1], K4}, {SC[3], K5}, {SC[4], K6},
                         {SC[5], K7}, {PH[5][1], K8}, {PH[5][3], K9}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 0, V[1] + 0.4}, {2, 0, C2a, C2b, 0, V[2] + 0.4},
                           {2, 1, C2c, C2d, 1, PH[2][1]}, {3, 2, C3a, C3b, 1, PH[3][1]}, {5, 2, C5a, C5b, 1, SC[5] + 0.3}};
constexpr PillE PILLS[] = {{4, 7, PV, V[4] + 0.1, 0.5}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
