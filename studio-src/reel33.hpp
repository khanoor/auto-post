// s33 "Mount Everest par insaan zinda kaise rehta hai?" - text, banners, captions, cards (times from timeline33.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out33"; constexpr int KEY = -4;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C3c, C3d, C4a, C4b, C4c, C4d, P1, P2, P3,
       QM, T_SEA, T_TOP, T_BASE, T_SHERPA, T_COLD, T_M, K_FIN, NT };
constexpr TDef TX[NT] = {
    {0, 36, "EVEREST KA RAAZ"}, {0, 36, "DUNIYA KI CHHAT"}, {0, 36, "PATLI HAWA"}, {0, 36, "DHEERE-DHEERE"},
    {0, 36, "KADAAKE KI THAND"}, {0, 36, "HIMMAT + TAIYAARI"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "EVEREST PAR ZINDA KAISE?"}, {0, 54, "8,849 METER UNCHA!"},
    {0, 52, "DUNIYA KA SABSE UNCHA PAHAAD"}, {0, 52, "UPAR HAWA BAHUT PATLI"}, {0, 52, "OXYGEN SIRF ~1/3!"},
    {0, 52, "DHEERE CHADHO, AADAT DAALO"}, {0, 52, "SAATH MEIN OXYGEN CYLINDER"}, {0, 52, "MOTA DOWN SUIT PEHNO"},
    {0, 52, "SHERPA DIKHAATE RAASTA"}, {0, 50, "AAP KIS PAHAAD PAR JAAOGE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "WAHAAN ZINDA KAISE?"}, {0, 40, "8,849 M"}, {0, 34, "SABSE UNCHA"},
    {0, 40, "OXYGEN"}, {0, 34, "SIRF ~1/3"}, {0, 40, "CAMP SE CAMP"}, {0, 34, "SHAREER KO AADAT"},
    {0, 40, "OXYGEN"}, {0, 34, "CYLINDER + MASK"}, {0, 40, "MINUS 30 DEGREE"}, {0, 34, "YA AUR BHI THANDA"},
    {0, 40, "SHERPA"}, {0, 34, "PAHAADON KE USTAAD"},
    {0, 40, "HIMMAT"}, {0, 40, "TAIYAARI"}, {0, 40, "TEAMWORK"},
    {0, 120, "?"}, {0, 32, "SAMUNDAR TAL"}, {0, 32, "EVEREST"}, {0, 32, "BASE CAMP"}, {0, 32, "SHERPA"}, {0, 34, "BRRR!"}, {0, 36, "8,849 M"}, {0, 52, "HIMMAT + TAIYAARI ZAROORI!"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][2], K3}, {SC[2], K4}, {PH[2][3], K5}, {SC[3], K6},
                         {PH[3][1], K7}, {SC[4], K8}, {PH[4][1], K9}, {SC[5], K_FIN}, {PH[5][2], K10}, {PH[5][3], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.4}, {2, 2, C2a, C2b, 0, PH[2][3]},
                           {3, 0, C3a, C3b, 0, V[3] + 0.4}, {3, 1, C3c, C3d, 1, PH[3][1]},
                           {4, 0, C4a, C4b, 0, V[4] + 0.4}, {4, 1, C4c, C4d, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{5, 3, P1, SC[5] + 0.3, 0.6}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
