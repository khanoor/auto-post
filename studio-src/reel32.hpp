// s32 "Oont registaan mein kaise zinda rehta hai?" - text, banners, captions, cards (times from timeline32.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out32"; constexpr int KEY = 5;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, C4c, C4d, C5a, C5b,
       QM, T_FAT, T_NOWATER, T_DAYS, T_100L, T_LASH, T_FEET, NT };
constexpr TDef TX[NT] = {
    {0, 36, "OONT KA RAAZ"}, {0, 36, "KUBAD MEIN KYA?"}, {0, 36, "BINA PAANI KE"}, {0, 36, "EK SAATH 100 LITRE!"},
    {0, 36, "REGISTAAN KE HATHIYAAR"}, {0, 36, "REGISTAAN KA JAHAAZ"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "OONT REGISTAAN MEIN KAISE?"}, {0, 52, "KUBAD MEIN PAANI NAHI..."},
    {0, 54, "...CHARBI BHARI HAI!"}, {0, 52, "CHARBI SE MILTI TAAQAT"}, {0, 52, "KAI DIN BINA PAANI KE!"},
    {0, 52, "MINUTON MEIN 100 LITRE!"}, {0, 52, "LAMBI PALKEIN = RET SE BACHAAV"}, {0, 52, "CHAUDE PAIR RET MEIN NAHI DHANSTE"},
    {0, 54, "REGISTAAN KA JAHAAZ!"}, {0, 52, "OONT KI SAWAARI KI HAI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KAISE ZINDA?"}, {0, 40, "KUBAD"}, {0, 34, "CHARBI KA BHANDAAR"}, {0, 40, "KAI DIN"}, {0, 34, "BINA PAANI KE"},
    {0, 40, "~100 LITRE"}, {0, 34, "KUCH HI MINUTON MEIN"}, {0, 40, "PALKEIN"}, {0, 34, "DO KATAAR MEIN"}, {0, 40, "PAIR"}, {0, 34, "CHAUDE GADDI JAISE"},
    {0, 40, "RAJASTHAN"}, {0, 34, "KA DOST"},
    {0, 120, "?"}, {0, 34, "CHARBI"}, {0, 32, "PAANI NAHI!"}, {0, 34, "DIN 1, 2, 3..."}, {0, 40, "GATAK GATAK!"}, {0, 30, "RET"}, {0, 30, "GADDI"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][1] + 1.0, K3}, {SC[2], K4}, {PH[2][1], K5}, {SC[3], K6},
                         {SC[4], K7}, {PH[4][1], K8}, {SC[5], K9}, {PH[5][2], K10}, {PH[5][3], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, PH[1][1] + 1.0}, {2, 2, C2a, C2b, 0, PH[2][1]},
                           {3, 2, C3a, C3b, 1, PH[3][1]}, {4, 0, C4a, C4b, 0, V[4] + 0.4}, {4, 1, C4c, C4d, 1, PH[4][1]},
                           {5, 2, C5a, C5b, 1, SC[5] + 0.3}};
constexpr PillE PILLS[] = {{-1, 0, 0, 0, 0}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
