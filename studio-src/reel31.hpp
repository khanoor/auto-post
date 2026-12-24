// s31 "Haathi paani kaise peeta hai?" - text, banners, captions, cards (times from timeline31.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out31"; constexpr int KEY = 1;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, C4c, C4d, P1, P2, P3, QM, T_PIPE, T_8L, T_GULP, T_SPLASH, NT };
constexpr TDef TX[NT] = {
    {0, 36, "HAATHI KA PAANI"}, {0, 36, "SOOND = PIPE"}, {0, 36, "PAANI KHEENCHO"}, {0, 36, "SEEDHA MUNH MEIN"},
    {0, 36, "KITNA PAANI?"}, {0, 36, "SOOND KA SHOWER!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "HAATHI PAANI KAISE PEETA?"}, {0, 54, "SOOND SE NAHI PEETA!"},
    {0, 54, "SOOND EK PIPE JAISI"}, {0, 52, "SOOND MEIN ~8 LITRE PAANI"}, {0, 52, "SOOND MODI... MUNH MEIN!"},
    {0, 54, "DIN MEIN 100-200 LITRE!"}, {0, 52, "GARMI MEIN SOOND = SHOWER!"}, {0, 52, "AAPKA FAVOURITE JAANWAR?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KAISE PEETA?"}, {0, 40, "SOOND"}, {0, 34, "PIPE JAISI"}, {0, 40, "EK BAAR MEIN"}, {0, 34, "~8 LITRE"},
    {0, 40, "SOOND MODI"}, {0, 34, "MUNH MEIN DAALA"}, {0, 40, "ROZ"}, {0, 34, "100-200 LITRE"}, {0, 40, "YAANI"}, {0, 34, "10-20 BAALTI!"},
    {0, 40, "HAATHI"}, {0, 40, "SHER"}, {0, 40, "BANDAR"},
    {0, 120, "?"}, {0, 32, "PIPE"}, {0, 34, "8 LITRE"}, {0, 40, "GATAK!"}, {0, 40, "SPLASH!"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][3], K3}, {SC[2], K4}, {SC[3], K5}, {SC[4], K6},
                         {SC[5], K7}, {PH[5][2], K8}, {PH[5][3], K9}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, PH[1][3]}, {2, 2, C2a, C2b, 1, V[2] + 1.3},
                           {3, 2, C3a, C3b, 0, V[3] + 0.5}, {4, 0, C4a, C4b, 0, V[4] + 0.4}, {4, 1, C4c, C4d, 1, PH[4][2]}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][2] + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {V[3] + 1.2, SC[5] + 0.6};
constexpr double RUMBLES[] = {0};
}
