// s43 "Barf paani par tairti kyun hai?" - text, banners, captions, cards (times from timeline43.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr double at(int l, int k, double fb) { return PH[l][k] < 90 ? PH[l][k] : fb; }
constexpr const char* OUT = "out43"; constexpr int KEY = 3;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_HEAVY, T_ULTA, T_JAALI, T_GAPS, T_LIGHT, T_BERG, T_LAKE, NT };
constexpr TDef TX[NT] = {
    {0, 36, "BARF KA RAAZ"}, {0, 36, "PAANI ULTA HAI!"}, {0, 36, "JAALI"}, {0, 36, "KHAALI JAGAH"}, {0, 36, "HIMKHAND"}, {0, 36, "JHEEL"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "BARF KYUN TAIRTI HAI?"}, {0, 52, "JAMKAR CHEEZEIN SIKUDTI"}, {0, 54, "PAR PAANI ULTA!"},
    {0, 52, "KAN DOOR-DOOR HUE"}, {0, 52, "BEECH MEIN KHAALI JAGAH"}, {0, 54, "BARF HUI HALKI!"}, {0, 54, "HALKI CHEEZ TAIRE!"},
    {0, 52, "HIMKHAND BHI TAIRTE"}, {0, 50, "JHEEL UPAR SE JAMTI"}, {0, 50, "KAUN SI THANDI CHEEZ?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "BARF KYUN TAIRE?"}, {0, 40, "AKSAR"}, {0, 34, "JAMKAR BHAARI"}, {0, 40, "PAANI KE KAN"}, {0, 34, "JAALI BANAATE"},
    {0, 40, "BARF"}, {0, 34, "PAANI SE HALKI"}, {0, 40, "HIMKHAND"}, {0, 34, "ZYAADATAR PAANI KE NEECHE"},
    {0, 40, "ICE CREAM"}, {0, 40, "KULFI"}, {0, 40, "BARF GOLA"},
    {0, 120, "?"}, {0, 32, "SIKUDKAR BHAARI"}, {0, 32, "ULTA!"}, {0, 32, "BARF KI JAALI"}, {0, 32, "KHAALI JAGAH"}, {0, 32, "HALKI!"},
    {0, 32, "HIMKHAND"}, {0, 32, "NEECHE GARAM PAANI"},
};
constexpr double ULTA = at(1, 1, V[1] + 2.6), GAPS = at(3, 1, V[3] + 2.0), BERG = at(4, 1, V[4] + 1.8), QQ = at(5, 2, V[5] + 4.0), CMT = at(5, 3, QQ + 2.0);
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {ULTA, K3}, {SC[2], K4}, {SC[3], K5}, {GAPS, K6},
                         {SC[4], K7}, {BERG, K8}, {SC[5], K9}, {QQ, K10}, {CMT, K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 0, V[1] + 0.6}, {2, 2, C2a, C2b, 1, V[2] + 0.5},
                           {3, 2, C3a, C3b, 1, GAPS}, {4, 2, C4a, C4b, 0, BERG}};
constexpr PillE PILLS[] = {{5, 3, P1, QQ + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {ULTA};
constexpr double RUMBLES[] = {0};
}
