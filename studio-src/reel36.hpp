// s36 "Machhli paani mein saans kaise leti hai?" - text, banners, captions, cards (times from timeline36.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out36"; constexpr int KEY = 1;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C1c, C1d, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_AIR, T_WATER, T_O2, T_GILL, T_IN, T_OUT, NT };
constexpr TDef TX[NT] = {
    {0, 36, "MACHHLI KA RAAZ"}, {0, 36, "HAWA AUR PAANI"}, {0, 36, "PAANI KA RAASTA"}, {0, 36, "GALPHADE"},
    {0, 36, "PAANI SE BAAHAR"}, {0, 36, "PAANI MEIN GHAR"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "MACHHLI KAISE SAANS LETI?"}, {0, 50, "HUM HAWA SE OXYGEN LETE"},
    {0, 52, "PAANI MEIN BHI OXYGEN!"}, {0, 52, "MUNH SE PAANI ANDAR"}, {0, 52, "GALPHADON SE BAAHAR"},
    {0, 50, "GALPHADE OXYGEN KHEENCHTE"}, {0, 50, "BAAHAR GALPHADE SOOKH JAATE"}, {0, 52, "ZAMEEN PAR SAANS NAHI"},
    {0, 50, "PAANI HI MACHHLI KA GHAR!"}, {0, 52, "GHAR MEIN MACHHLI HAI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "PAANI MEIN SAANS?"}, {0, 40, "HAWA"}, {0, 34, "BAHUT OXYGEN"}, {0, 40, "PAANI"}, {0, 34, "THODI OXYGEN"},
    {0, 40, "RAASTA"}, {0, 34, "MUNH SE GALPHADE"}, {0, 40, "GALPHADE"}, {0, 34, "LAAL JHAALAR"}, {0, 40, "ZAMEEN PAR"}, {0, 34, "GALPHADE CHIPKE"},
    {0, 40, "GOLDFISH"}, {0, 40, "GUPPY"}, {0, 40, "BETTA"},
    {0, 120, "?"}, {0, 32, "HAWA"}, {0, 32, "PAANI"}, {0, 26, "O2"}, {0, 32, "GALPHADE"}, {0, 32, "PAANI ANDAR"}, {0, 32, "PAANI BAAHAR"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][2], K3}, {SC[2], K4}, {PH[2][1], K5}, {SC[3], K6},
                         {SC[4], K7}, {PH[4][1], K8}, {SC[5], K9}, {PH[5][1], K10}, {PH[5][2], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 0, C1a, C1b, 1, PH[1][1]}, {1, 1, C1c, C1d, 0, PH[1][3]},
                           {2, 2, C2a, C2b, 1, V[2] + 0.5}, {3, 2, C3a, C3b, 0, V[3] + 0.5}, {4, 2, C4a, C4b, 0, V[4] + 0.5}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][1] + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {SC[5] + 0.2};
constexpr double RUMBLES[] = {0};
}
