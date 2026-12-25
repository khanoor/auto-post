// s45 "Jugnu kaise chamakta hai?" - story: Chiku aur Nani. Text, banners, captions, cards (times from timeline45.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out45"; constexpr int KEY = -2;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17,
       C3a, C3b, C4a, C4b, C4c, C4d, P1, P2, P3,
       QM, T_RAS, T_OXY, T_LIGHT, T_HOT, T_COLD, T_HERE, T_WHERE, T_FIRE, NT };
constexpr TDef TX[NT] = {
    {0, 36, "GAON KI ANDHERI RAAT"}, {0, 36, "NANI KA JAWAAB"}, {0, 36, "CHIKU HAIRAAN!"}, {0, 36, "PET KA RAAZ"}, {0, 36, "THANDI ROSHNI"}, {0, 36, "EK AUR SAWAAL"}, {0, 36, "JUGNU KI BHAASHA"}, {0, 36, "NAYA DOST"},
    {0, 54, "BIJLI CHALI GAYI!"}, {0, 52, "ANDHERE MEIN YE KYA HAI?"}, {0, 54, "INKI BATTERY KAHAN HAI?"},
    {0, 54, "YE TOH JUGNU HAIN!"}, {0, 52, "BATTERY NAHI, PET CHAMAKTA HAI"}, {0, 54, "PET MEIN AAG?!"}, {0, 54, "PHIR JALTA KYUN NAHI?"},
    {0, 52, "PET MEIN KHAAS RASAAYAN"}, {0, 50, "RASAAYAN + OXYGEN = ROSHNI!"}, {0, 54, "YE ROSHNI THANDI HAI!"}, {0, 52, "BULB GARAM, JUGNU NAHI"},
    {0, 52, "PAR YE TIM-TIMAATE KYUN?"}, {0, 54, "YE UNKI BHAASHA HAI!"}, {0, 52, "HAR CHAMAK EK SANDESH"},
    {0, 52, "CHIKU NE TORCH TIMTIMAAYI..."}, {0, 54, "EK JUGNU PAAS AA GAYA!"}, {0, 52, "AAPNE JUGNU DEKHA HAI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "PET KE ANDAR"}, {0, 34, "RASAAYAN + OXYGEN"}, {0, 40, "BULB"}, {0, 34, "GARAM ROSHNI"}, {0, 40, "JUGNU"}, {0, 34, "THANDI ROSHNI"},
    {0, 38, "HAAN!"}, {0, 38, "ABHI NAHI"}, {0, 38, "BAHUT SAARE"},
    {0, 120, "?"}, {0, 32, "KHAAS RASAAYAN"}, {0, 32, "OXYGEN"}, {0, 40, "ROSHNI!"}, {0, 34, "GARAM!"}, {0, 34, "THANDI!"}, {0, 38, "MAIN YAHAN HOON!"}, {0, 38, "TUM KAHAN HO?"}, {0, 40, "AAG?"},
};
constexpr double DARK = 1.15, SEE = PH[0][1], ASK = PH[0][2], NAME = PH[1][1], NOBAT = PH[1][2], BELLY = PH[1][3], FIRE = PH[2][1], BURN = PH[2][2];
constexpr double CHEM = PH[3][1], OXY = PH[3][2], LIT = PH[3][2] + 1.5, BULB = PH[4][1], COOL = PH[4][2], BLINK = PH[5][1], MSG = PH[6][1], HERE = PH[6][2], WHERE = PH[6][2] + 0.75;
constexpr double COME = PH[7][1], SEEN = PH[7][2], CMT = PH[7][3];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {SEE, K1}, {ASK, K2}, {SC[1], K3}, {NOBAT, K4}, {SC[2], K5}, {BURN, K6}, {SC[3], K7}, {OXY, K8}, {SC[4], K9}, {BULB, K10},
                         {SC[5], K11}, {SC[6], K12}, {MSG, K13}, {SC[7], K14}, {COME, K15}, {SEEN, K16}, {CMT, K17}};
constexpr CardE CARDS[] = {{3, 2, C3a, C3b, 1, CHEM + 0.3}, {4, 0, C4a, C4b, 0, BULB}, {4, 1, C4c, C4d, 1, COOL}};
constexpr PillE PILLS[] = {{7, 3, P1, SEEN + 0.3, 0.45}};
constexpr double EXTRA_POPS[] = {ASK, LIT, HERE, WHERE, COME + 0.6};
constexpr double RUMBLES[] = {0};
}
