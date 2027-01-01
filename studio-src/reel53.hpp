// s53 "Girgit rang kaise badalta hai?" - story: Rangu ki chhupan-chhupaai. Text, banners, captions, cards (times from timeline53.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out53"; constexpr int KEY = 3;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18, K19, K20,
       C3a, C3b, C4a, C4b, C4c, C4d, P1, P2, P3,
       QM, T_CHEAT, T_HOW, T_PAINT, T_SKIN, T_LIGHT, T_CRYS, T_NEAR, T_FAR, T_ANG, T_FEAR, T_COLD, T_HOT, T_GOT, T_COUNT, NT };
constexpr TDef TX[NT] = {
    {0, 36, "CHHUPAN-CHHUPAAI"}, {0, 36, "YE TOH CHEATING!"}, {0, 36, "RANGU KA JAWAAB"}, {0, 36, "TVACHA KE ANDAR"}, {0, 36, "PAAS YA DOOR?"}, {0, 36, "RANG = MOOD"}, {0, 36, "PAKDA GAYA!"}, {0, 36, "RANGU KI BOLI"},
    {0, 52, "JUNGLE MEIN CHHUPAN-CHHUPAAI"}, {0, 54, "RANGU KABHI HARA..."}, {0, 54, "KABHI PEELA..."}, {0, 54, "KABHI LAAL!"}, {0, 54, "YE TOH CHEATING HAI!"}, {0, 52, "RANG KAISE BADALTE HO?"}, {0, 54, "KOI PAINT NAHI HAI!"}, {0, 54, "RAAZ MERI TVACHA MEIN"},
    {0, 52, "ANDAR CHHOTE CRYSTAL HAIN"}, {0, 50, "ROSHNI TAKRAAKAR RANG BANE"}, {0, 54, "CRYSTAL PAAS = HARA"}, {0, 54, "CRYSTAL DOOR..."}, {0, 54, "= PEELA YA LAAL!"}, {0, 52, "SIRF CHHUPNE KE LIYE NAHI"}, {0, 52, "GUSSA, DARR, THAND, GARMI"}, {0, 54, "RANG SAB BATA DETA!"},
    {0, 54, "RANGU BAHUT KHUSH HUA"}, {0, 54, "CHAMKEELA PEELA!"}, {0, 54, "DOSTON NE PAKAD LIYA!"}, {0, 54, "RANG HI USKI BOLI HAI"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "CRYSTAL"}, {0, 34, "BAHUT CHHOTE"}, {0, 40, "PAAS-PAAS"}, {0, 34, "HARA RANG"}, {0, 40, "DOOR-DOOR"}, {0, 34, "PEELA YA LAAL"},
    {0, 38, "HARA"}, {0, 38, "LAAL"}, {0, 38, "NEELA"},
    {0, 120, "?"}, {0, 40, "CHEATING!"}, {0, 38, "RANG KAISE?"}, {0, 36, "PAINT NAHI"}, {0, 38, "TVACHA"}, {0, 34, "ROSHNI"}, {0, 34, "CRYSTAL"}, {0, 36, "PAAS"}, {0, 36, "DOOR"},
    {0, 38, "GUSSA"}, {0, 38, "DARR"}, {0, 38, "THAND"}, {0, 38, "GARMI"}, {0, 46, "PAKAD LIYA!"}, {0, 40, "1, 2, 3..."},
};
constexpr double GREEN = PH[0][1], YELL = PH[0][2], REDT = PH[0][3], CHEAT = PH[1][1], HOW = PH[1][2], NOPA = PH[2][1], SKINT = PH[2][2], CRY = PH[3][1], RAY = PH[3][2], MAKE = PH[3][3];
constexpr double GR = PH[4][1], FAR = PH[4][2], YR = PH[4][3], M0 = PH[5][1], M1 = PH[5][2], M2 = PH[5][3], M3 = PH[5][4], TELL = PH[5][5], GLOW = PH[6][1], CATCH = PH[6][2], IFU = PH[7][1], CMT = PH[7][3];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {GREEN, K1}, {YELL, K2}, {REDT, K3}, {SC[1], K4}, {HOW, K5}, {SC[2], K6}, {SKINT, K7}, {SC[3], K8}, {RAY, K9}, {SC[4], K10}, {FAR, K11}, {YR, K12}, {SC[5], K13}, {M0, K14}, {TELL, K15},
                         {SC[6], K16}, {GLOW, K17}, {CATCH, K18}, {SC[7], K19}, {CMT, K20}};
constexpr CardE CARDS[] = {{3, 2, C3a, C3b, 1, CRY}, {4, 0, C4a, C4b, 1, V[4] + 0.6}, {4, 1, C4c, C4d, 0, FAR + 0.3}};
constexpr PillE PILLS[] = {{7, 3, P1, PH[7][2] + 0.2, 0.4}};
constexpr double EXTRA_POPS[] = {GREEN + 0.6, YELL + 0.1, REDT + 0.1, CHEAT, HOW, NOPA + 0.6, SKINT, MAKE, FAR + 0.1, YR + 0.05, M0 + 0.05, M1, M2, M3, GLOW + 0.1, CATCH + 0.05};
constexpr double RUMBLES[] = {0};
}
