// s42 "Taare tim-timaate kyun hain?" - text, banners, captions, cards (times from timeline42.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr double at(int l, int k, double fb) { return PH[l][k] < 90 ? PH[l][k] : fb; }
constexpr const char* OUT = "out42"; constexpr int KEY = 5;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_SUN, T_FAR, T_KM, T_AIR, T_TIM, T_STEADY, NT };
constexpr TDef TX[NT] = {
    {0, 36, "TAARON KA RAAZ"}, {0, 36, "TAARE = SURAJ"}, {0, 36, "LAMBA SAFAR"}, {0, 36, "HAWA KI PARATEIN"}, {0, 36, "TIM-TIM!"}, {0, 36, "ANTARIKSH"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "TAARE TIM-TIMAATE KYUN?"}, {0, 52, "TAARE BHI SURAJ HAIN!"}, {0, 54, "BAHUT, BAHUT DOOR"},
    {0, 52, "KHARBON KM KA SAFAR"}, {0, 52, "HAWA KI HILTI PARATEIN"}, {0, 52, "ROSHNI IDHAR-UDHAR MUDI"}, {0, 54, "ISLIYE TIM-TIM!"},
    {0, 50, "ANTARIKSH MEIN HAWA NAHI"}, {0, 54, "WAHAN TIM-TIM NAHI!"}, {0, 50, "AAPKO KITNE DIKHTE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "TIM-TIM KYUN?"}, {0, 40, "TAARE"}, {0, 34, "DOOR KE SURAJ"}, {0, 40, "DOORI"}, {0, 34, "KHARBON KM"},
    {0, 40, "HAWA"}, {0, 34, "HAMESHA HILTI"}, {0, 40, "MUDI ROSHNI"}, {0, 34, "TIM-TIM DIKHE"},
    {0, 40, "10"}, {0, 40, "100"}, {0, 40, "1000+"},
    {0, 120, "?"}, {0, 32, "SURAJ JAISA"}, {0, 32, "BAHUT DOOR"}, {0, 32, "KHARBON KM"}, {0, 32, "HILTI HAWA"}, {0, 80, "TIM-TIM!"}, {0, 32, "KOI TIM-TIM NAHI"},
};
constexpr double BEND = at(4, 1, V[4] + 2.0), QQ = at(5, 2, V[5] + 4.0), CMT = at(5, 3, QQ + 2.0);
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {V[1] + 2.0, K3}, {SC[2], K4}, {SC[3], K5}, {SC[4], K6},
                         {BEND, K7}, {SC[5], K8}, {at(5, 1, V[5] + 1.6), K9}, {QQ, K10}, {CMT, K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.6}, {2, 2, C2a, C2b, 0, V[2] + 0.5},
                           {3, 2, C3a, C3b, 1, V[3] + 0.6}, {4, 2, C4a, C4b, 0, BEND}};
constexpr PillE PILLS[] = {{5, 3, P1, QQ + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {V[4] + 0.8};
constexpr double RUMBLES[] = {0};
}
