// s29 "Internet ka taar samundar ke neeche kaise jaata hai?" - text, banners, captions, cards (times from timeline29.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out29"; constexpr int KEY = 3;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C2c, C2d, C3a, C3b, C3c, C3d, C4a, C4b, C4c, C4d, P1, P2, P3,
       QM, T_SHIP, T_PLOUGH, T_DEEP, T_FIBER, T_THANKS, T_INDIA, T_WORLD, K_THX, NT };
constexpr TDef TX[NT] = {
    {0, 36, "SAMUNDAR KA INTERNET"}, {0, 36, "99% DATA!"}, {0, 36, "CABLE WAALA JAHAAZ"}, {0, 36, "KINAARA VS GEHRAAI"},
    {0, 36, "CABLE KE ANDAR"}, {0, 36, "THANK YOU SAMUNDAR!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "INTERNET SAMUNDAR KE NEECHE?"}, {0, 54, "LAGBHAG 99% INTERNET DATA"},
    {0, 52, "SAMUNDAR KI CABLE SE CHALTA!"}, {0, 52, "JAHAAZ HAZAARON KM CABLE LAAYA"}, {0, 52, "DHEERE-DHEERE PAANI MEIN"},
    {0, 52, "KINAARE PAR RET MEIN DABI"}, {0, 52, "GEHRE PAANI MEIN TAL PAR"}, {0, 52, "BAAL JITNE PATLE SHEESHE KE TAAR"},
    {0, 54, "DATA = ROSHNI!"}, {0, 50, "ROZ KITNE GHANTE INTERNET?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "TAAR KAHAAN SE?"}, {0, 40, "99%"}, {0, 34, "SAMUNDAR KI CABLE SE"},
    {0, 40, "CABLE SHIP"}, {0, 34, "BADA SA REEL"}, {0, 40, "HAZAARON KM"}, {0, 34, "EK HI CABLE"},
    {0, 40, "KINAARE PAR"}, {0, 34, "RET MEIN DABI"}, {0, 40, "GEHRE PAANI MEIN"}, {0, 34, "TAL PAR LETI"},
    {0, 40, "FIBER"}, {0, 34, "BAAL JITNA PATLA"}, {0, 40, "DATA"}, {0, 34, "ROSHNI BANKAR DAUDE"},
    {0, 40, "1 GHANTA"}, {0, 40, "2 GHANTE"}, {0, 40, "3+ GHANTE"},
    {0, 120, "?"}, {0, 34, "CABLE SHIP"}, {0, 32, "PLOUGH MACHINE"}, {0, 32, "KAI KM GEHRAAI"}, {0, 32, "FIBER"},
    {0, 44, "THANK YOU!"}, {0, 32, "BHAARAT"}, {0, 32, "DUNIYA"}, {0, 52, "SAMUNDAR KO THANK YOU!"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][1], K3}, {SC[2], K4}, {PH[2][2], K5}, {SC[3], K6},
                         {PH[3][2], K7}, {SC[4], K8}, {PH[4][1], K9}, {SC[5], K_THX}, {PH[5][2], K10}, {PH[5][3], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.5},
                           {2, 0, C2a, C2b, 0, V[2] + 0.4}, {2, 1, C2c, C2d, 1, PH[2][1]},
                           {3, 0, C3a, C3b, 0, PH[3][1]}, {3, 1, C3c, C3d, 1, PH[3][2]},
                           {4, 0, C4a, C4b, 0, V[4] + 0.4}, {4, 1, C4c, C4d, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][2] + 0.3, 0.6}};
constexpr double EXTRA_POPS[] = {PH[5][1] + 0.4};
constexpr double RUMBLES[] = {0};
}
