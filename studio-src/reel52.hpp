// s52 "Doodh se dahi kaise banta hai?" - story: Matke ke andar kaun? Text, banners, captions, cards (times from timeline52.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out52"; constexpr int KEY = 0;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18, K19, K20,
       C3a, C3b, C5a, C5b, P1, P2,
       QM, T_WHAT, T_MILK, T_SPOON, T_MAGIC, T_JEEV, T_SMALL, T_SWEET, T_1, T_2, T_4, T_8, T_SOUR, T_SET, T_DAHI, T_WHO, NT };
constexpr TDef TX[NT] = {
    {0, 36, "RAAT KI RASOI"}, {0, 36, "DADI KA JAADU"}, {0, 36, "PINKI KI SOCH"}, {0, 36, "NANHE JEEVAANU"}, {0, 36, "EK SE AATH!"}, {0, 36, "DOODH JAMA"}, {0, 36, "SUBAH KA JAADU"}, {0, 36, "RAAT BHAR KI MEHNAT"},
    {0, 50, "DOODH MEIN 1 CHAMMACH DAHI"}, {0, 54, "PINKI BOLI..."}, {0, 54, "DADI, YE KYA?"}, {0, 54, "DADI MUSKURAAYI..."}, {0, 54, "SUBAH TAK JAADU HOGA!"}, {0, 54, "PINKI KO NEEND NAHI AAYI"}, {0, 52, "MATKE MEIN KAUN HAI?"},
    {0, 52, "DAHI MEIN NANHE JEEVAANU"}, {0, 54, "ITNE CHHOTE..."}, {0, 54, "KI DIKHTE HI NAHI!"}, {0, 52, "DOODH KI MITHAAS KHAATE"}, {0, 54, "EK SE DO, DO SE CHAAR..."}, {0, 54, "CHAAR SE AATH!"}, {0, 54, "DOODH HUA THODA KHATTA"}, {0, 54, "AUR JAMNE LAGA!"},
    {0, 54, "DHAKKAN KHOLA..."}, {0, 54, "ARE WAAH!"}, {0, 54, "DOODH BAN GAYA DAHI!"}, {0, 50, "JEEVAANUON NE KI MEHNAT"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 54, "AAPKO KAISA PASAND?"},
    {0, 40, "JEEVAANU"}, {0, 34, "DAHI KE NANHE DOST"}, {0, 40, "KHATTA HOTE HI"}, {0, 34, "DOODH JAM JAATA"},
    {0, 38, "MEETHA"}, {0, 38, "NAMKEEN"},
    {0, 120, "?"}, {0, 38, "YE KYA?"}, {0, 32, "GUNGUNA DOODH"}, {0, 32, "1 CHAMMACH DAHI"}, {0, 40, "JAADU HOGA!"}, {0, 40, "JEEVAANU"}, {0, 34, "BAHUT CHHOTE!"}, {0, 32, "MITHAAS"}, {0, 110, "1"}, {0, 110, "2"}, {0, 110, "4"}, {0, 110, "8"}, {0, 36, "KHATTA"}, {0, 46, "JAM GAYA!"}, {0, 60, "DAHI!"}, {0, 38, "KAUN HAI?"},
};
constexpr double SPOON = PH[0][1], PSAY = PH[0][2] - 1.6, WHAT = PH[0][3], MAGIC = PH[1][1], INPOT = PH[2][1], SMALL = PH[3][2], UNSEEN = PH[3][3], TWO = PH[4][1], FOUR = PH[4][2], EIGHT = PH[4][3], SET = PH[5][1], SETS = PH[5][2];
constexpr double WOW = PH[6][1], DAHI = PH[6][2], LIKE = PH[7][2], CMT = PH[7][4];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {4.44, K1}, {WHAT, K2}, {SC[1], K3}, {MAGIC, K4}, {SC[2], K5}, {INPOT, K6}, {SC[3], K7}, {SMALL, K8}, {UNSEEN, K9}, {SC[4], K10}, {TWO, K11}, {EIGHT, K12}, {SC[5], K13}, {SETS, K14},
                         {SC[6], K15}, {WOW, K16}, {DAHI, K17}, {SC[7], K18}, {LIKE, K20}, {CMT, K19}};
constexpr CardE CARDS[] = {{3, 2, C3a, C3b, 1, V[3] + 1.4}, {5, 2, C5a, C5b, 1, SETS}};
constexpr PillE PILLS[] = {{7, 2, P1, LIKE + 1.85, 0.6}};
constexpr double EXTRA_POPS[] = {SPOON + 0.6, WHAT, MAGIC, INPOT, UNSEEN, TWO + 0.35, FOUR + 0.15, EIGHT + 0.15, SETS + 0.9, WOW, DAHI + 0.3};
constexpr double RUMBLES[] = {0};
}
