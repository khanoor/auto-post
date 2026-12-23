// s20 "Baarish kaise hoti hai?" - text, banners, captions, cards (times from timeline20.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out20"; constexpr int KEY = 2;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C1c, C1d, C2a, C2b, C2c, C2d, C3a, C3b, P1, P2, P3, P4, QM, TAP, T_RIVER, NT };
constexpr TDef TX[NT] = {
    {0, 36, "PAANI KA SAFAR"}, {0, 36, "EVAPORATION"}, {0, 36, "BAADAL KAISE BANE"}, {0, 36, "BHAARI BOONDEIN"},
    {0, 36, "BAARISH!"}, {0, 36, "JAL CHAKRA - WATER CYCLE"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "BAARISH KA PAANI KAHAAN SE?"}, {0, 54, "SURAJ NE PAANI GARAM KIYA"},
    {0, 54, "BHAAP BANKAR UPAR!"}, {0, 54, "THAND MEIN BAADAL BANE"}, {0, 54, "BOONDEIN BHAARI HO GAYIN"},
    {0, 54, "TAP! TAP! TAP!"}, {0, 54, "BAARISH!"}, {0, 54, "NADI SE WAPAS SAMUDRA"}, {0, 54, "YAHI HAI JAL CHAKRA!"},
    {0, 52, "BAARISH MEIN KYA KARTE HO?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "PAANI KAHAAN SE?"}, {0, 40, "SURAJ KI GARMI"}, {0, 34, "PAANI GARAM"}, {0, 40, "BHAAP BANI"}, {0, 34, "UPAR UDI"},
    {0, 40, "UPAR THAND"}, {0, 34, "BHAAP SE BOONDEIN"}, {0, 40, "BOONDEIN"}, {0, 34, "BAADAL BANI"},
    {0, 40, "BHAARI BOONDEIN"}, {0, 34, "AB GIRENGI!"},
    {0, 36, "SAMUDRA"}, {0, 36, "BHAAP"}, {0, 36, "BAADAL"}, {0, 36, "BAARISH"}, {0, 120, "?"}, {0, 40, "TAP!"}, {0, 34, "NADI"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {V[1] + 2.0, K3}, {SC[2], K4}, {SC[3], K5}, {SC[4], K6},
                         {PH[4][4], K7}, {SC[5], K8}, {PH[5][1], K9}, {PH[5][2], K10}, {PH[5][3], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 0, C1a, C1b, 0, V[1] + 0.3}, {1, 1, C1c, C1d, 1, V[1] + 2.0},
                           {2, 0, C2a, C2b, 0, V[2] + 0.3}, {2, 1, C2c, C2d, 1, PH[2][1]}, {3, 2, C3a, C3b, 0, V[3] + 0.8}};
constexpr PillE PILLS[] = {{5, 4, P1, SC[5] + 0.3, 0.55}};
constexpr double RUMBLES[] = {0};
constexpr double EXTRA_POPS[] = {PH[4][1], PH[4][2], PH[4][3]};
}
