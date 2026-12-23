// s25 "Dil din mein kitni baar dhadakta hai?" - text, banners, captions, cards (times from timeline25.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out25"; constexpr int KEY = 0;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C3c, C3d, C4a, C4b, C4c, C4d, P1, P2, P3, QM, T_BPM, T_DAY, T_RUN, T_SLEEP, T_FIST, NT };
constexpr TDef TX[NT] = {
    {0, 36, "DIL KI DHADKAN"}, {0, 36, "KITNA BADA?"}, {0, 36, "KHOON KA PUMP"}, {0, 36, "GINTI KAREIN!"},
    {0, 36, "TEZ YA DHEERE?"}, {0, 36, "DIL KO KHUSH RAKHO"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "DIL DIN MEIN KITNI BAAR?"}, {0, 52, "MUTTHI JITNA BADA DIL!"},
    {0, 52, "PUMP JAISE KHOON BHEJTA"}, {0, 54, "1 MINUTE: 70 BAAR"}, {0, 52, "1 DIN: 1 LAAKH BAAR!"},
    {0, 54, "DAUDNE PAR TEZ..."}, {0, 54, "SOTE SAMAY DHEERE"}, {0, 54, "ROZ KHELO, SABZI KHAO!"}, {0, 52, "DIL KO KHUSH RAKHO!"},
    {0, 50, "AAPKA FAVOURITE KHEL?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KITNI DHADKAN?"}, {0, 40, "DIL KA SIZE"}, {0, 34, "MUTTHI JITNA"}, {0, 40, "PUMP"}, {0, 34, "POORE SHAREER MEIN"},
    {0, 40, "70"}, {0, 34, "HAR MINUTE"}, {0, 40, "1,00,000"}, {0, 34, "HAR DIN!"},
    {0, 40, "DAUDNA"}, {0, 34, "120+ / MIN"}, {0, 40, "SONA"}, {0, 34, "~60 / MIN"},
    {0, 40, "KHELO"}, {0, 40, "SABZI"}, {0, 40, "KHUSH RAHO"}, {0, 120, "?"}, {0, 34, "BPM"}, {0, 34, "1 DIN"}, {0, 34, "DAUD!"}, {0, 34, "ZZZ"}, {0, 34, "MUTTHI"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {SC[3], K4}, {PH[3][1], K5}, {SC[4], K6},
                         {PH[4][1], K7}, {SC[5], K8}, {PH[5][2], K9}, {PH[5][3], K10}, {PH[5][5], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, PH[1][1]}, {2, 2, C2a, C2b, 0, V[2] + 0.5},
                           {3, 0, C3a, C3b, 0, V[3] + 0.4}, {3, 1, C3c, C3d, 1, PH[3][1]}, {4, 0, C4a, C4b, 0, V[4] + 0.4},
                           {4, 1, C4c, C4d, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{5, 3, P1, SC[5] + 0.2, 0.9}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
#define RL_HEARTBEAT
constexpr double HEARTS[][3] = {{0.3, 4.4, 70}, {SC[3] + 0.2, SC[4] - 0.2, 70}, {SC[4] + 0.2, PH[4][1] - 0.2, 130}, {PH[4][1], SC[5] - 0.1, 58}};
}
