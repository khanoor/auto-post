// s50 "Pyaaz kaatne par aansu kyun?" - story: Mummy ko kisne rulaaya? Text, banners, captions, cards (times from timeline50.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out50"; constexpr int KEY = 2;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18,
       C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_WHO, T_PYAAZ, T_HAND, T_GAS, T_INVIS, T_BURN, T_WASH, T_COLD, T_MORE, T_LESS, T_HOT, T_CHILL, K19, K20, NT };
constexpr TDef TX[NT] = {
    {0, 36, "RASOI MEIN AANSU"}, {0, 36, "MUMMY KA JAWAAB"}, {0, 36, "GOLU HAIRAAN!"}, {0, 36, "PYAAZ KA RAAZ"}, {0, 36, "AANKHON TAK SAFAR"}, {0, 36, "AANSU KA KAAM"}, {0, 36, "GOLU KI TARKEEB"}, {0, 36, "SAB KHUSH!"},
    {0, 54, "MUMMY RO RAHI THI!"}, {0, 54, "GOLU DAUDKAR AAYA"}, {0, 52, "AAPKO KISNE RULAAYA?"}, {0, 54, "MUMMY HANSI..."}, {0, 54, "IS PYAAZ NE!"},
    {0, 54, "GOLU HAIRAAN REH GAYA"}, {0, 52, "PYAAZ KE TOH HAATH NAHI"}, {0, 54, "PHIR RULAATA KAISE?"}, {0, 54, "PYAAZ KAATTE HI..."}, {0, 54, "EK GAS NIKALTI HAI"}, {0, 54, "JO DIKHTI NAHI!"},
    {0, 52, "GAS AANKHON TAK PAHUNCHI"}, {0, 54, "AUR JALAN HONE LAGI!"}, {0, 54, "AANKHEIN BOLI..."}, {0, 54, "ISE DHO DAALO!"}, {0, 54, "AUR AANSU NIKAL AAYE"},
    {0, 52, "PYAAZ KO FRIDGE MEIN RAKHA"}, {0, 52, "THANDA PYAAZ = KAM GAS"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "PYAAZ KATA"}, {0, 34, "GAS NIKLI"}, {0, 40, "GAS + AANKH"}, {0, 34, "HALKI JALAN"},
    {0, 38, "MUMMY"}, {0, 38, "PAPA"}, {0, 38, "MAIN!"},
    {0, 120, "?"}, {0, 38, "KISNE RULAAYA?"}, {0, 44, "PYAAZ!"}, {0, 38, "HAATH?"}, {0, 38, "GAS"}, {0, 32, "DIKHTI NAHI"}, {0, 44, "JALAN!"}, {0, 42, "DHO DAALO!"}, {0, 36, "THODI DER"},
    {0, 34, "ZYAADA GAS"}, {0, 34, "KAM GAS"}, {0, 34, "BAHAR KA PYAAZ"}, {0, 34, "FRIDGE KA PYAAZ"}, {0, 54, "EK TARKEEB LAGAAYI!"}, {0, 54, "MUMMY KHUSH, GOLU KHUSH"},
};
constexpr double RUN = PH[0][1], WHO = PH[0][3], THIS = PH[1][1], HAND = PH[2][1], HOW = PH[2][2], CUT = PH[3][1], INVIS = PH[3][2], BURN = PH[4][1], WASH = PH[5][1], TEAR = PH[5][2];
constexpr double FRIDGE = PH[6][2], COLD = 34.98, LESS = PH[6][3], HOME = PH[7][2], CMT = PH[7][4];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {RUN, K1}, {WHO, K2}, {SC[1], K3}, {THIS, K4}, {SC[2], K5}, {HAND, K6}, {HOW, K7}, {SC[3], K8}, {CUT + 0.8, K9}, {INVIS, K10}, {SC[4], K11}, {BURN, K12}, {SC[5], K13}, {WASH, K14}, {TEAR, K15},
                         {SC[6], K19}, {FRIDGE, K16}, {COLD, K17}, {SC[7], K20}, {CMT, K18}};
constexpr CardE CARDS[] = {{3, 2, C3a, C3b, 1, CUT + 0.6}, {4, 2, C4a, C4b, 0, BURN}};
constexpr PillE PILLS[] = {{7, 3, P1, HOME + 1.3, 0.4}};
constexpr double EXTRA_POPS[] = {WHO + 0.05, THIS + 0.1, HAND + 0.5, HOW, CUT + 0.1, BURN + 0.1, WASH + 0.05, COLD, LESS};
constexpr double RUMBLES[] = {0};
}
