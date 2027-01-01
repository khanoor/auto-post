// s54 "Ek ki ubaasi, sabko kyun?" - story: Class mein ubaasi. Text, banners, captions, cards (times from timeline54.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out54"; constexpr int KEY = -3;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18, K19, K20,
       C5a, C5b, P1, P2, P3,
       QM, T_BOARD, T_AAH, T_WHAT, T_COLD, T_BRAIN, T_COPY, T_HAHA, T_FAST, T_SECRET, T_YOU, NT };
constexpr TDef TX[NT] = {
    {0, 36, "CLASS MEIN UBAASI"}, {0, 36, "EK, DO, TEEN..."}, {0, 36, "TEACHER BHI!"}, {0, 36, "CHIKU KA SAWAAL"}, {0, 36, "DIMAAG KA KAMAAL"}, {0, 36, "DIMAAG KI NAKAL"}, {0, 36, "DOST KI UBAASI"}, {0, 36, "AB AAPKI BAARI!"},
    {0, 54, "SAB CHUPCHAAP PADH RAHE"}, {0, 54, "CHIKU NE LI UBAASI!"}, {0, 54, "PHIR RIYA NE..."}, {0, 54, "PHIR MOHAN NE..."}, {0, 54, "PHIR POORI CLASS NE!"}, {0, 54, "YE KYA HO RAHA HAI?"}, {0, 54, "TEACHER KO BHI AA GAYI!"},
    {0, 54, "CHIKU NE POOCHHA..."}, {0, 50, "ZUKAAM KI TARAH FAILTI HAI?"}, {0, 54, "KOI KEETAANU NAHI!"}, {0, 52, "YE DIMAAG KA KAMAAL HAI"}, {0, 52, "KISI KI UBAASI DEKHI..."}, {0, 52, "DIMAAG NE NAKAL KI!"}, {0, 54, "JAISE HANSI DEKHKAR..."}, {0, 54, "HANSI AA JAATI HAI!"},
    {0, 54, "DOSTON KI UBAASI..."}, {0, 54, "AUR JALDI LAGTI HAI!"}, {0, 54, "POORA RAAZ ABHI BAAKI"}, {0, 52, "AAPKO BHI UBAASI AAYI?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 54, "SACH BATAO..."},
    {0, 40, "DEKHA"}, {0, 34, "AUR NAKAL KI"},
    {0, 38, "HAAN!"}, {0, 38, "NAHI"}, {0, 38, "AA RAHI HAI..."},
    {0, 120, "?"}, {0, 46, "2 + 2 = 4"}, {0, 46, "AAAH..."}, {0, 38, "YE KYA HO RAHA HAI?"}, {0, 38, "ZUKAAM?"}, {0, 44, "DIMAAG!"}, {0, 42, "NAKAL!"}, {0, 46, "HA HA!"}, {0, 38, "JALDI!"}, {0, 42, "RAAZ?"}, {0, 42, "AUR AAP?"},
};
constexpr double YAWN = PH[0][1], RIYAT = V[1] + 0.9, MOHT = PH[1][1], ALL = PH[1][2], WHATT = PH[2][1], TYAWN = PH[2][3], ASK = PH[3][2], NOGERM = PH[4][2], BRAINT = PH[4][3], COPY = PH[5][1], LAUGH = PH[5][2], LAUGH2 = PH[5][3];
constexpr double FAST = PH[6][1], SECRET = PH[6][2], SCI = PH[6][3], YOU = PH[7][1], CMT = PH[7][2];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {YAWN, K1}, {SC[1], K2}, {MOHT, K3}, {ALL, K4}, {SC[2], K5}, {TYAWN, K6}, {SC[3], K7}, {ASK, K8}, {SC[4], K9}, {BRAINT, K10}, {SC[5], K11}, {COPY, K12}, {LAUGH, K13}, {LAUGH2, K14},
                         {SC[6], K15}, {FAST, K16}, {SECRET, K17}, {SC[7], K20}, {YOU, K18}, {CMT, K19}};
constexpr CardE CARDS[] = {{5, 2, C5a, C5b, 1, COPY}};
constexpr PillE PILLS[] = {{7, 3, P1, YOU + 1.2, 0.45}};
constexpr double EXTRA_POPS[] = {PH[0][2] + 0.1, RIYAT, MOHT, ALL, WHATT, TYAWN + 0.3, ASK, NOGERM + 0.7, BRAINT + 0.1, COPY + 0.1, LAUGH, LAUGH2, FAST, SECRET + 0.1, YOU};
constexpr double RUMBLES[] = {0};
}
