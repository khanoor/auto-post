// s39 "Bhookamp kyun aata hai?" - text, banners, captions, cards (times from timeline39.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out39"; constexpr int KEY = -1;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_PLATES, T_BOOM, T_INDIA, T_ASIA, T_HIM, T_PRESS, NT };
constexpr TDef TX[NT] = {
    {0, 36, "BHOOKAMP KA RAAZ"}, {0, 36, "PLATES"}, {0, 36, "DHAKKA-MUKKI"}, {0, 36, "DABAAV"}, {0, 36, "HIMALAYA"}, {0, 36, "BACHAAV"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 54, "BHOOKAMP KYUN AATA?"}, {0, 52, "DHARTI KI PARAT = TUKDE"}, {0, 54, "INHE KEHTE PLATES"},
    {0, 52, "PLATES DHEERE KHISAKTI"}, {0, 54, "DABAAV BADHTA GAYA..."}, {0, 54, "DHADAM! ZAMEEN HILI!"}, {0, 54, "YAHI HAI BHOOKAMP!"},
    {0, 48, "PLATES TAKRAAYIN = HIMALAYA"}, {0, 50, "BHOOKAMP MEIN KYA KAREIN?"}, {0, 52, "AAPNE MEHSOOS KIYA?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "BHOOKAMP KYUN?"}, {0, 40, "PLATES"}, {0, 34, "DHARTI KE TUKDE"}, {0, 40, "RAFTAAR"}, {0, 34, "NAAKHOON JITNI DHEERE"},
    {0, 40, "DABAAV"}, {0, 34, "ACHAANAK KHISKA"}, {0, 40, "HIMALAYA"}, {0, 34, "PLATES KI TAKKAR"},
    {0, 40, "CHHIPO"}, {0, 40, "DHAKO"}, {0, 40, "PAKDO"},
    {0, 120, "?"}, {0, 32, "PLATES"}, {0, 64, "DHADAM!"}, {0, 32, "INDIA"}, {0, 32, "ASIA"}, {0, 32, "HIMALAYA"}, {0, 30, "DABAAV"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][2], K3}, {SC[2], K4}, {SC[3], K5}, {PH[3][1], K6},
                         {SC[4], K7}, {PH[4][1], K8}, {SC[5], K9}, {PH[5][3], K10}, {PH[5][4], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, PH[1][2]}, {2, 2, C2a, C2b, 0, V[2] + 0.8},
                           {3, 2, C3a, C3b, 0, PH[3][1] + 0.2}, {4, 2, C4a, C4b, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][0] + 1.05, 1.2}};
constexpr double EXTRA_POPS[] = {PH[4][1]};
constexpr double RUMBLES[] = {PH[3][1] - 0.05, PH[3][1] + 0.8};
}
