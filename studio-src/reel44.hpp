// s44 "Cheentiyaan line mein kyun chalti hain?" - text, banners, captions, cards (times from timeline44.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr double at(int l, int k, double fb) { return PH[l][k] < 90 ? PH[l][k] : fb; }
constexpr const char* OUT = "out44"; constexpr int KEY = 1;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_FOOD, T_HOME, T_SMELL, T_PHERO, T_ANT, T_STRONG, NT };
constexpr TDef TX[NT] = {
    {0, 36, "CHEENTI KA RAAZ"}, {0, 36, "KHUSHBOO KA RAASTA"}, {0, 36, "FEROMON"}, {0, 36, "PEECHHE-PEECHHE"}, {0, 36, "LAMBI LINE"}, {0, 36, "YAAD RAKHNA!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "CHEENTIYAAN LINE MEIN KYUN?"}, {0, 52, "KHAANA MILA!"}, {0, 52, "RAASTE PAR KHUSHBOO"},
    {0, 52, "ISE KEHTE FEROMON"}, {0, 52, "SIRF CHEENTI SOONGHE"}, {0, 52, "ANTENNA SE SOONGHA"}, {0, 52, "USI RAASTE PAR CHALO!"},
    {0, 50, "ZYAADA CHEENTI, PAKKI KHUSHBOO"}, {0, 52, "KHUSHBOO WALA RAASTA"}, {0, 50, "SABSE LAMBI LINE KAHAN?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "LINE KYUN?"}, {0, 40, "PEHLI CHEENTI"}, {0, 34, "KHUSHBOO CHHODE"}, {0, 40, "FEROMON"}, {0, 34, "KHAAS KHUSHBOO"},
    {0, 40, "ANTENNA"}, {0, 34, "NAAK KA KAAM"}, {0, 40, "LAMBI LINE"}, {0, 34, "KHUSHBOO PAKKI"},
    {0, 40, "GHAR"}, {0, 40, "PARK"}, {0, 40, "SCHOOL"},
    {0, 120, "?"}, {0, 32, "KHAANA"}, {0, 32, "GHAR"}, {0, 32, "KHUSHBOO KA RAASTA"}, {0, 32, "FEROMON"}, {0, 32, "SOONGHO AUR CHALO"}, {0, 32, "PAKKI KHUSHBOO"},
};
constexpr double SMELL = at(1, 2, V[1] + 3.0), FOLLOW = at(3, 1, V[3] + 2.2), LINE = at(4, 1, V[4] + 3.5), QQ = at(5, 2, V[5] + 4.0), CMT = at(5, 3, QQ + 2.0);
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SMELL, K3}, {SC[2], K4}, {at(2, 1, V[2] + 2.6), K5}, {SC[3], K6},
                         {FOLLOW, K7}, {SC[4], K8}, {SC[5], K9}, {QQ, K10}, {CMT, K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, SMELL}, {2, 2, C2a, C2b, 0, V[2] + 0.5},
                           {3, 2, C3a, C3b, 0, V[3] + 0.6}, {4, 2, C4a, C4b, 1, LINE}};
constexpr PillE PILLS[] = {{5, 3, P1, QQ + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {V[1] + 0.3};
constexpr double RUMBLES[] = {0};
}
