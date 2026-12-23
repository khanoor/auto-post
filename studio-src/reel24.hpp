// s24 "Ped apna khaana kaise banaate hain?" - text, banners, captions, cards (times from timeline24.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out24"; constexpr int KEY = 5;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C1c, C1d, C2a, C2b, C2c, C2d, C3a, C3b, C4a, C4b, C5a, C5b, QM, T_CO2, T_O2, T_H2O, T_GLU, NT };
constexpr TDef TX[NT] = {
    {0, 36, "PED KI RASOI"}, {0, 36, "SURAJ KI ROSHNI"}, {0, 36, "PAANI + HAWA"}, {0, 36, "PHOTOSYNTHESIS"},
    {0, 36, "OXYGEN NIKLI"}, {0, 36, "PED LAGAO!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "PED KHAANA KAISE BANAATE?"}, {0, 50, "PATTIYAAN ROSHNI PAKADTI HAIN"},
    {0, 52, "JADEIN PAANI KHEENCHTI HAIN"}, {0, 52, "PATTIYAAN HAWA SE CO2 LETI"}, {0, 54, "ROSHNI + PAANI + CO2"},
    {0, 52, "= GLUCOSE, PED KA KHAANA!"}, {0, 54, "SAATH MEIN NIKLI OXYGEN!"}, {0, 52, "JISSE HUM SAANS LETE HAIN"},
    {0, 52, "PED LAGAO, SAANSEIN BACHAO!"}, {0, 52, "AAPNE KITNE PED LAGAAYE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "PED KA KHAANA?"}, {0, 40, "PATTIYAAN"}, {0, 34, "ROSHNI PAKADTI"}, {0, 40, "SOLAR PANEL"}, {0, 34, "JAISI!"},
    {0, 40, "JADEIN"}, {0, 34, "PAANI KHEENCHE"}, {0, 40, "CO2"}, {0, 34, "HAWA SE"},
    {0, 40, "PED KA KHAANA"}, {0, 34, "GLUCOSE"}, {0, 40, "OXYGEN"}, {0, 34, "HUMAARI SAANS"}, {0, 40, "1 PED"}, {0, 34, "SAALON TAK OXYGEN"},
    {0, 120, "?"}, {0, 30, "CO2"}, {0, 30, "O2"}, {0, 30, "PAANI"}, {0, 34, "GLUCOSE"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {PH[2][1], K4}, {SC[3], K5}, {PH[3][1], K6},
                         {SC[4], K7}, {PH[4][1], K8}, {SC[5], K9}, {PH[5][2], K10}, {PH[5][3], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 0, C1a, C1b, 0, V[1] + 0.3}, {1, 1, C1c, C1d, 1, PH[1][1]},
                           {2, 0, C2a, C2b, 0, V[2] + 0.4}, {2, 1, C2c, C2d, 1, PH[2][1]}, {3, 2, C3a, C3b, 1, PH[3][2]},
                           {4, 2, C4a, C4b, 1, V[4] + 0.6}, {5, 2, C5a, C5b, 1, SC[5] + 0.3}};
constexpr PillE PILLS[] = {{-1, 0, 0, 0, 0}};
constexpr double EXTRA_POPS[] = {PH[3][1]};
constexpr double RUMBLES[] = {0};
}
