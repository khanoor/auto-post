// s46 "Popcorn phoot-ta kyun hai?" - story: Makku ka daana. Text, banners, captions, cards (times from timeline46.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out46"; constexpr int KEY = 3;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17,
       C2a, C2b, C3a, C3b, C5a, C5b, P1, P2, P3,
       QM, T_HARD, T_DROP, T_STEAM, T_HULL, T_NO, T_PHAT, T_PHAT2, T_WOW, T_PRESS, T_SOFT, NT };
constexpr TDef TX[NT] = {
    {0, 36, "GARAM KADHAAI"}, {0, 36, "MAKKU KA RAAZ"}, {0, 36, "ANDAR KYA HAI?"}, {0, 36, "BOOND SE BHAAP"}, {0, 36, "DABAAV!"}, {0, 36, "PHATAAK!"}, {0, 36, "NAYA MAKKU"}, {0, 36, "POPCORN PARTY"},
    {0, 54, "MAKKU DARR RAHA THA..."}, {0, 54, "SAARE DOST UCHHAL RAHE!"}, {0, 54, "INHE HO KYA RAHA HAI?"},
    {0, 52, "MAKKE KA CHHOTA SA DAANA"}, {0, 54, "BAHAR SE SAKHT..."}, {0, 54, "ANDAR EK RAAZ!"},
    {0, 54, "PAANI KI NANHI BOOND!"}, {0, 54, "BOOND BANI BHAAP"}, {0, 52, "BHAAP BAHAR AANA CHAAHE"}, {0, 52, "PAR CHHILKA MAZBOOT HAI"},
    {0, 54, "DABAAV BADHTA GAYA..."}, {0, 54, "AB AUR NAHI!"}, {0, 54, "AUR PHIR..."}, {0, 54, "PHATAAK! CHHILKA PHATA"}, {0, 52, "NARAM HISSA PHOOLKAR BAHAR"},
    {0, 54, "ARE WAH! YE MAIN HOON?"}, {0, 52, "GARMI NE BANAAYA POPCORN!"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "DAANE KE ANDAR"}, {0, 34, "THODA SA PAANI"}, {0, 40, "GARMI SE"}, {0, 34, "PAANI BANA BHAAP"}, {0, 40, "PHATAAK!"}, {0, 34, "ANDAR KA HISSA BAHAR"},
    {0, 38, "NAMKEEN"}, {0, 38, "BUTTER"}, {0, 38, "CARAMEL"},
    {0, 120, "?"}, {0, 34, "SAKHT CHHILKA"}, {0, 34, "PAANI KI BOOND"}, {0, 34, "BHAAP"}, {0, 34, "MAZBOOT CHHILKA"}, {0, 38, "AB NAHI RUK SAKTA!"}, {0, 130, "PHATAAK!"}, {0, 44, "PHAT!"}, {0, 38, "SAFED BAADAL!"}, {0, 34, "DABAAV"}, {0, 34, "NARAM HISSA"},
};
constexpr double JUMP = PH[0][1], WHAT = PH[0][2], HARD = PH[1][2], SECRET = PH[1][3], DROP = PH[2][1], STEAM = PH[3][1], OUTW = PH[3][2], HULL = PH[3][3];
constexpr double YELL = PH[4][1], NOMORE = PH[4][2], POP = PH[5][1], SPLIT = PH[5][2], SOFT = PH[5][3], WOW = PH[6][1], CLOUD = PH[6][2], MADE = PH[7][1], WHICH = PH[7][2], CMT = PH[7][3];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {JUMP, K1}, {WHAT, K2}, {SC[1], K3}, {HARD, K4}, {SECRET, K5}, {SC[2], K6}, {SC[3], K7}, {OUTW, K8}, {HULL, K9},
                         {SC[4], K10}, {YELL, K11}, {SC[5], K12}, {POP, K13}, {SOFT, K14}, {SC[6], K15}, {SC[7], K16}, {CMT, K17}};
constexpr CardE CARDS[] = {{2, 2, C2a, C2b, 1, DROP}, {3, 2, C3a, C3b, 0, STEAM + 0.2}, {5, 2, C5a, C5b, 1, SOFT}};
constexpr PillE PILLS[] = {{7, 3, P1, WHICH + 0.3, 0.45}};
constexpr double EXTRA_POPS[] = {0.9, 1.7, JUMP, JUMP + 0.45, JUMP + 0.9, JUMP + 1.3, WHAT, SECRET, POP, POP + 0.08, POP + 0.16, SOFT};
constexpr double RUMBLES[] = {V[4] + 0.6, POP};
}
