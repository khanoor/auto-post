// s47 "Shehad kaise banta hai?" - story: Mithu ka pehla din. Text, banners, captions, cards (times from timeline47.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out47"; constexpr int KEY = 0;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18,
       C2a, C2b, C3a, C3b, C6a, C6b, P1, P2, P3,
       QM, T_DAY1, T_WATER, T_NOT, T_MAKE, T_BAG, T_THIN, T_THICK, T_STILL, T_WAX, T_HONEY, T_LIFE, T_NECTAR, NT };
constexpr TDef TX[NT] = {
    {0, 36, "MITHU KA PEHLA DIN"}, {0, 36, "DIDI KA RAAZ"}, {0, 36, "PHOOLON KA RAS"}, {0, 36, "MUNH SE MUNH"}, {0, 36, "CHHATTE KE KHAANE"}, {0, 36, "PANKHON KI HAWA"}, {0, 36, "SUNEHRA SHEHAD"}, {0, 36, "MITHU KI MEHNAT"},
    {0, 54, "KAAM KA PEHLA DIN!"}, {0, 54, "PHOOLON KA RAS LAAYI"}, {0, 54, "YE TOH PAANI JAISA HAI!"}, {0, 54, "SHEHAD KAHAN HAI?"},
    {0, 54, "DIDI MUSKURAAYI..."}, {0, 52, "SHEHAD BANAANA PADTA HAI!"}, {0, 52, "PHOOL PHOOL SE CHOOSA RAS"}, {0, 52, "PET KI KHAAS THAILI MEIN"},
    {0, 52, "EK MAKKHI SE DOOSRI KO"}, {0, 52, "HAR BAAR THODA BADLA"}, {0, 52, "CHHOTE KHAANON MEIN BHARA"}, {0, 54, "PAR AB BHI PATLA!"},
    {0, 54, "SABNE PANKH CHALAAYE!"}, {0, 52, "PAANI UDA, RAS GAADHA HUA"}, {0, 54, "BAN GAYA SHEHAD!"}, {0, 52, "MOM KE DHAKKAN SE BAND"},
    {0, 52, "POORI ZINDAGI KI MEHNAT"}, {0, 50, "EK CHHOTE CHAMMACH SE KAM!"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "PHOOL KA RAS"}, {0, 34, "THAILI MEIN BHARA"}, {0, 40, "MUNH SE MUNH"}, {0, 34, "RAS BADALTA HAI"}, {0, 40, "MOM KA DHAKKAN"}, {0, 34, "SHEHAD SURAKSHIT"},
    {0, 38, "ROTI"}, {0, 38, "DOODH"}, {0, 38, "TOAST"},
    {0, 120, "?"}, {0, 34, "PEHLA DIN"}, {0, 38, "PAANI JAISA!"}, {0, 38, "MILTA NAHI..."}, {0, 38, "BANAANA PADTA HAI!"}, {0, 32, "KHAAS THAILI"}, {0, 32, "PATLA"}, {0, 32, "GAADHA"}, {0, 38, "AB BHI PATLA!"},
    {0, 32, "MOM"}, {0, 34, "SHEHAD"}, {0, 36, "EK MAKKHI, POORI ZINDAGI"}, {0, 32, "PHOOLON KA RAS"},
};
constexpr double RAS = PH[0][1], THIN = PH[0][2], WHERE = PH[0][3], NOTGET = PH[1][1], MAKE = PH[1][2], BAG = PH[2][1], CHANGE = PH[3][1], STILL = PH[4][1];
constexpr double DRY = PH[5][1], THICK = PH[5][2], GOLDT = PH[6][1], WAX = PH[6][2], SPOON = V[7] + 1.7, WITH = PH[7][2], CMT = PH[7][3];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {RAS, K1}, {THIN, K2}, {WHERE, K3}, {SC[1], K4}, {MAKE, K5}, {SC[2], K6}, {BAG, K7}, {SC[3], K8}, {CHANGE, K9}, {SC[4], K10}, {STILL, K11},
                         {SC[5], K12}, {DRY, K13}, {SC[6], K14}, {WAX, K15}, {SC[7], K16}, {SPOON, K17}, {CMT, K18}};
constexpr CardE CARDS[] = {{2, 2, C2a, C2b, 1, BAG}, {3, 2, C3a, C3b, 0, CHANGE}, {6, 2, C6a, C6b, 1, WAX + 0.3}};
constexpr PillE PILLS[] = {{7, 3, P1, WITH + 0.3, 0.45}};
constexpr double EXTRA_POPS[] = {WHERE, MAKE, STILL, GOLDT, WAX + 0.25, WAX + 0.5, WAX + 0.75, WAX + 1.0, WAX + 1.25};
constexpr double RUMBLES[] = {0};
}
