// s30 "Jwaalamukhi kaise phat-ta hai?" - text, banners, captions, cards (times from timeline30.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out30"; constexpr int KEY = -2;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C2c, C2d, C3a, C3b, C4a, C4b, C4c, C4d, C5a, C5b,
       QM, T_MAGMA, T_GAS, T_BOOM, T_LAVA, T_ROCK, T_CORE, NT };
constexpr TDef TX[NT] = {
    {0, 36, "JWAALAMUKHI KA RAAZ"}, {0, 36, "DHARTI KE ANDAR"}, {0, 36, "MAGMA + GAS"}, {0, 36, "DHADAAM!"},
    {0, 36, "GARMA-GARAM LAAVA"}, {0, 36, "BHAARAT KA JWAALAMUKHI"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "JWAALAMUKHI KAISE PHAT-TA?"}, {0, 52, "CHATTAANEIN PIGHAL GAYIN!"},
    {0, 52, "MAGMA UPAR UTHTA HAI"}, {0, 52, "SAATH MEIN GAS JAMA HOTI"}, {0, 54, "DABAAV BADHA... DHADAAM!"},
    {0, 52, "LAAVA ~1000 DEGREE GARAM!"}, {0, 52, "THANDA HOKAR NAYI CHATTAAN"}, {0, 52, "BARREN ISLAND, ANDAMAN"},
    {0, 52, "BHAARAT KA EKLAUTA JEEVIT!"}, {0, 50, "JWAALAMUKHI DEKHNA CHAHOGE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KAISE PHAT-TA?"}, {0, 40, "MAGMA"}, {0, 34, "PIGHLI CHATTAAN"},
    {0, 40, "MAGMA"}, {0, 34, "UPAR UTHTA"}, {0, 40, "GAS"}, {0, 34, "DABAAV BADHAATI"}, {0, 40, "ERUPTION!"}, {0, 34, "PAHAAD PHATA"},
    {0, 40, "LAAVA"}, {0, 34, "~1000 DEGREE"}, {0, 40, "THANDA LAAVA"}, {0, 34, "= NAYI CHATTAAN"}, {0, 40, "BARREN ISLAND"}, {0, 34, "ANDAMAN"},
    {0, 120, "?"}, {0, 32, "MAGMA"}, {0, 32, "GAS"}, {0, 70, "DHADAAM!"}, {0, 32, "LAAVA"}, {0, 32, "NAYI CHATTAAN"}, {0, 32, "BAHUT GARAM!"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {PH[2][1], K4}, {SC[3], K5}, {SC[4], K6},
                         {PH[4][2], K7}, {SC[5], K8}, {PH[5][1], K9}, {PH[5][2], K10}, {PH[5][3], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 1.2},
                           {2, 0, C2a, C2b, 0, V[2] + 0.4}, {2, 1, C2c, C2d, 1, PH[2][1]}, {3, 2, C3a, C3b, 1, PH[3][2]},
                           {4, 0, C4a, C4b, 0, PH[4][1]}, {4, 1, C4c, C4d, 1, PH[4][2]}, {5, 2, C5a, C5b, 1, SC[5] + 0.3}};
constexpr PillE PILLS[] = {{-1, 0, 0, 0, 0}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {V[1] + 0.5, PH[3][2] - 0.05, PH[3][2] + 1.2};
}
