// s37 "Samundar ka paani khaara kyun hai?" - text, banners, captions, cards (times from timeline37.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out37"; constexpr int KEY = -2;
constexpr double QT = PH[5][1] + 1.4;  // "aapne kabhi samundar ka paani chakha hai?"
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C3c, C3d, C4a, C4b, P1, P2, P3,
       QM, T_SALT, T_RIVER, T_SEA, T_VAPOR, T_YEARS, T_GUJ, NT };
constexpr TDef TX[NT] = {
    {0, 36, "SAMUNDAR KA RAAZ"}, {0, 36, "BAARISH"}, {0, 36, "NADI"}, {0, 36, "SOORAJ"}, {0, 36, "LAAKHON SAAL"}, {0, 36, "NAMAK KE KHET"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "SAMUNDAR KHAARA KYUN?"}, {0, 52, "BAARISH GHOLE NAMAK"}, {0, 50, "NADI LE JAAYE SAMUNDAR TAK"},
    {0, 52, "SOORAJ SE BANI BHAAP"}, {0, 52, "PAANI UDA, NAMAK RAHA!"}, {0, 52, "LAAKHON SAAL SE JAMA!"}, {0, 54, "GUJARAT KA NAMAK!"},
    {0, 52, "AAPNE CHAKHA HAI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KHAARA KYUN?"}, {0, 40, "CHATTAAN"}, {0, 34, "NAMAK DE DETI"}, {0, 40, "NADI"}, {0, 34, "NAMAK KI GAADI"},
    {0, 40, "PAANI"}, {0, 34, "BHAAP BANKE UDA"}, {0, 40, "NAMAK"}, {0, 34, "WAHIN RAHA"}, {0, 40, "1 LITRE MEIN"}, {0, 34, "~35 GRAM NAMAK"},
    {0, 40, "HAAN!"}, {0, 40, "NAHI"}, {0, 40, "BAHUT KHAARA!"},
    {0, 120, "?"}, {0, 32, "NAMAK"}, {0, 32, "NADI"}, {0, 32, "SAMUNDAR"}, {0, 32, "BHAAP"}, {0, 32, "LAAKHON SAAL"}, {0, 32, "GUJARAT"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {SC[3], K4}, {PH[3][1], K5}, {SC[4], K6},
                         {SC[5], K7}, {QT, K8}, {PH[5][2], K9}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.9}, {2, 2, C2a, C2b, 1, V[2] + 0.6},
                           {3, 0, C3a, C3b, 1, V[3] + 0.6}, {3, 1, C3c, C3d, 0, PH[3][1]}, {4, 2, C4a, C4b, 0, V[4] + 0.6}};
constexpr PillE PILLS[] = {{5, 3, P1, QT + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {PH[3][1] + 0.1};
constexpr double RUMBLES[] = {0};
}
