// s26 "Machhar kuch logon ko zyaada kyun kaat-te hain?" - text, banners, captions, cards (times from timeline26.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out26"; constexpr int KEY = -1;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10,
       C0a, C0b, C1a, C1b, C1c, C1d, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3, QM, T_F, T_M, T_CO2, T_HOT, T_COOL, T_SNIFF, NT };
constexpr TDef TX[NT] = {
    {0, 36, "MACHHAR KA RAAZ"}, {0, 36, "KAUN KAATTA HAI?"}, {0, 36, "SAANS KI KHUSHBOO"}, {0, 36, "GARMI + PASEENA"},
    {0, 36, "ISLIYE ZYAADA!"}, {0, 36, "BACHAAV KAREIN"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "KUCH LOGON KO ZYAADA KYUN?"}, {0, 52, "SIRF MAADA MACHHAR KAATTI"},
    {0, 52, "ANDON KE LIYE KHOON CHAHIYE"}, {0, 52, "SAANS KI CO2 DOOR SE SOONGHE"}, {0, 52, "GARMI AUR PASEENA BULAATE"},
    {0, 52, "GARAM-PASEENE WAALE = TARGET"}, {0, 52, "MACHHARDAANI LAGAO!"}, {0, 52, "PAANI JAMA MAT HONE DO"},
    {0, 52, "AAPKO ZYAADA KAATTE HAIN?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KISKO ZYAADA?"}, {0, 40, "MAADA"}, {0, 34, "KAATTI HAI"}, {0, 40, "NAR"}, {0, 34, "RAS PEETA HAI"},
    {0, 40, "CO2"}, {0, 34, "50 METER DOOR SE!"}, {0, 40, "GARMI"}, {0, 34, "+ PASEENA"}, {0, 40, "GARAM SHAREER"}, {0, 34, "ZYAADA KAATE"},
    {0, 40, "MACHHARDAANI"}, {0, 40, "PAANI SAAF"}, {0, 40, "SAAF-SAFAI"}, {0, 120, "?"},
    {0, 34, "MAADA"}, {0, 34, "NAR"}, {0, 30, "CO2"}, {0, 34, "GARAM"}, {0, 34, "THANDA"}, {0, 34, "SNIFF SNIFF"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][2], K3}, {SC[2], K4}, {SC[3], K5}, {SC[4], K6},
                         {SC[5], K7}, {PH[5][1], K8}, {PH[5][2], K9}, {PH[5][3], K10}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 0, C1a, C1b, 0, V[1] + 0.4}, {1, 1, C1c, C1d, 1, PH[1][1] + 0.5},
                           {2, 2, C2a, C2b, 1, V[2] + 1.2}, {3, 2, C3a, C3b, 0, V[3] + 0.6}, {4, 2, C4a, C4b, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{5, 3, P1, SC[5] + 0.3, 1.0}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
