// s34 "Paani se bijli kaise banti hai?" - text, banners, captions, cards (times from timeline34.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out34"; constexpr int KEY = 3;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, C4c, C4d, P1, P2, P3,
       QM, T_DAM, T_PIPE, T_TURB, T_MAG, T_COIL, T_HOUSE, NT };
constexpr TDef TX[NT] = {
    {0, 36, "PAANI KI BIJLI"}, {0, 36, "BAANDH"}, {0, 36, "TEZ GIRTA PAANI"}, {0, 36, "TURBINE"},
    {0, 36, "GENERATOR"}, {0, 36, "GHAR TAK!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "PAANI SE BIJLI KAISE?"}, {0, 52, "NADI PAR BADA BAANDH"},
    {0, 52, "PEECHHE DHER SAARA PAANI"}, {0, 52, "PIPE SE TEZ GIRTA PAANI"}, {0, 54, "TURBINE GHOOM GAYA!"},
    {0, 52, "TURBINE GHUMAAYE GENERATOR"}, {0, 52, "CHUMBAK + TAANBA = BIJLI!"}, {0, 54, "TAARON SE GHAR TAK!"},
    {0, 50, "SABSE ZYAADA BIJLI KAUN KHAATA?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "PAANI SE BIJLI?"}, {0, 40, "BAANDH"}, {0, 34, "PAANI KA KHAZAANA"},
    {0, 40, "PENSTOCK"}, {0, 34, "MOTA PAANI KA PIPE"}, {0, 40, "TURBINE"}, {0, 34, "PANKHON WAALA PAHIYA"},
    {0, 40, "CHUMBAK"}, {0, 34, "GHOOMTA HAI"}, {0, 40, "TAANBE KE TAAR"}, {0, 34, "BIJLI BANAATE"},
    {0, 40, "AC"}, {0, 40, "FRIDGE"}, {0, 40, "GEYSER"},
    {0, 120, "?"}, {0, 32, "BAANDH"}, {0, 32, "PIPE"}, {0, 32, "TURBINE"}, {0, 30, "N"}, {0, 30, "S"}, {0, 32, "AAPKA GHAR"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][2], K3}, {SC[2], K4}, {SC[3], K5}, {SC[4], K6},
                         {PH[4][2], K7}, {SC[5], K8}, {PH[5][2], K9}, {PH[5][4], K10}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, PH[1][1]}, {2, 2, C2a, C2b, 0, V[2] + 0.5},
                           {3, 2, C3a, C3b, 1, V[3] + 0.6}, {4, 0, C4a, C4b, 0, V[4] + 0.4}, {4, 1, C4c, C4d, 1, PH[4][2]}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][2] + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {PH[4][2] + 0.2};
constexpr double RUMBLES[] = {0};
}
