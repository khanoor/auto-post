// s35 "Titli kaise banti hai?" - text, banners, captions, cards (times from timeline35.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out35"; constexpr int KEY = 4;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3, QM, T_EGG, T_PUPA, NT };
constexpr TDef TX[NT] = {
    {0, 36, "TITLI KA RAAZ"}, {0, 36, "PEHLA KADAM: ANDA"}, {0, 36, "ILLI"}, {0, 36, "PUPA"}, {0, 36, "BADLAAV"}, {0, 36, "TITLI!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "TITLI KAISE BANTI HAI?"}, {0, 52, "PEHLE EK CHHOTA ANDA"}, {0, 52, "ANDE SE NIKLI ILLI!"},
    {0, 54, "KHAA KHAA KE MOTI!"}, {0, 52, "ILLI NE BANAAYA KHOL"}, {0, 52, "ISE KEHTE HAIN PUPA"}, {0, 52, "ANDAR SAB BADAL RAHA!"},
    {0, 54, "RANG-BIRANGI TITLI!"}, {0, 52, "KAUN SA RANG PASAND?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "TITLI KAISE BANTI?"}, {0, 40, "ANDA"}, {0, 34, "PATTE PAR CHIPKA"}, {0, 40, "ILLI"}, {0, 34, "DIN-RAAT KHAANA"},
    {0, 40, "PUPA"}, {0, 34, "SURAKSHIT KHOL"}, {0, 40, "ANDAR"}, {0, 34, "NAYA SHAREER BANE"},
    {0, 40, "LAAL"}, {0, 40, "PEELA"}, {0, 40, "NEELA"},
    {0, 120, "?"}, {0, 32, "ANDA"}, {0, 32, "PUPA"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {PH[2][3], K4}, {SC[3], K5}, {PH[3][2], K6},
                         {SC[4], K7}, {SC[5], K8}, {PH[5][3], K9}, {PH[5][4], K10}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.6}, {2, 2, C2a, C2b, 0, V[2] + 0.5},
                           {3, 2, C3a, C3b, 1, PH[3][2]}, {4, 2, C4a, C4b, 0, V[4] + 0.4}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][3] + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {V[5] + 0.2};
constexpr double RUMBLES[] = {0};
}
