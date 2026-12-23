// s22 "Bijli pehle, awaaz baad mein kyun?" - text, banners, captions, cards (times from timeline22.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out22"; constexpr int KEY = -2;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C1c, C1d, C2a, C2b, C2c, C2d, C3a, C3b, C4a, C4b, N1, N2, N3, QM, T_LIGHT, T_SOUND, T_GAD, T_RULE, NT };
constexpr TDef TX[NT] = {
    {0, 36, "BIJLI KA RAAZ"}, {0, 36, "BAADAL KE ANDAR"}, {0, 36, "ROSHNI KI RAFTAAR"}, {0, 36, "AAWAZ KI RAFTAAR"},
    {0, 36, "RACE: ROSHNI VS AAWAZ"}, {0, 36, "BIJLI KITNI DOOR?"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "PEHLE CHAMAK, BAAD MEIN AAWAZ?"}, {0, 54, "BARF KE KAN TAKRAAYE"},
    {0, 54, "AUR BIJLI BANI!"}, {0, 52, "ROSHNI: 3 LAAKH KM/SEC!"}, {0, 52, "AAWAZ: SIRF 343 M/SEC"}, {0, 52, "ROSHNI 9 LAAKH GUNA TEZ!"},
    {0, 54, "ISLIYE CHAMAK PEHLE!"}, {0, 50, "SECOND GINO, 3 SE BHAAG DO"}, {0, 52, "UTNE KM DOOR HAI BIJLI!"},
    {0, 52, "BIJLI SE DAR LAGTA HAI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "PEHLE CHAMAK KYUN?"}, {0, 40, "BARF KE KAN"}, {0, 34, "TAKRAAYE"}, {0, 40, "BIJLI"}, {0, 34, "BANI!"},
    {0, 40, "ROSHNI"}, {0, 34, "3,00,000 KM/SEC"}, {0, 40, "1 SECOND MEIN"}, {0, 34, "7.5 DHARTI CHAKKAR!"},
    {0, 40, "AAWAZ"}, {0, 34, "343 METER/SEC"}, {0, 40, "ROSHNI"}, {0, 34, "9 LAAKH GUNA TEZ!"},
    {0, 40, "1 SEC"}, {0, 40, "2 SEC"}, {0, 40, "3 SEC"}, {0, 120, "?"}, {0, 34, "ROSHNI"}, {0, 34, "AAWAZ"}, {0, 40, "GAD GAD!"},
    {0, 40, "3 SECOND = 1 KM"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][1], K3}, {SC[2], K4}, {SC[3], K5}, {SC[4], K6},
                         {PH[4][1], K7}, {SC[5], K8}, {PH[5][1], K9}, {PH[5][3], K10}, {PH[5][4], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][2] + 0.2}, {1, 0, C1a, C1b, 0, V[1] + 0.4}, {1, 1, C1c, C1d, 1, PH[1][1]},
                           {2, 0, C2a, C2b, 0, V[2] + 0.4}, {2, 1, C2c, C2d, 1, PH[2][1] + 0.6}, {3, 2, C3a, C3b, 0, V[3] + 0.5},
                           {4, 2, C4a, C4b, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{5, 3, N1, SC[5] + 0.5, 0.7}};
constexpr double EXTRA_POPS[] = {PH[0][1], PH[1][1]};
constexpr double RUMBLES[] = {PH[0][2] - 0.1, PH[1][1] + 0.5, V[3] + 0.6, PH[4][1] + 0.6};
}
