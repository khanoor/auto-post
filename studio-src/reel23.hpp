// s23 "Chaand roz shakal kyun badalta hai?" - text, banners, captions, cards (times from timeline23.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out23"; constexpr int KEY = -3;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C1c, C1d, C2a, C2b, C2c, C2d, C3a, C3b, C4a, C4b, C5a, C5b, QM, T_SUN, T_EARTH, T_AMA, T_POOR, T_SEE, NT };
constexpr TDef TX[NT] = {
    {0, 36, "CHAAND KA RAAZ"}, {0, 36, "ROSHNI KAHAAN SE?"}, {0, 36, "DHARTI KA CHAKKAR"}, {0, 36, "HUMEIN KITNA DIKHTA?"},
    {0, 36, "CHAAND KE 8 ROOP"}, {0, 36, "POORNIMA!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "CHAAND SHAKAL KYUN BADALTA?"}, {0, 54, "CHAAND KI APNI ROSHNI NAHI"},
    {0, 54, "SURAJ KI ROSHNI SE CHAMKE!"}, {0, 50, "CHAAND DHARTI KA CHAKKAR LAGATA"}, {0, 52, "AADHA HISSA HAMESHA ROSHAN"},
    {0, 54, "KABHI KAM DIKHTA..."}, {0, 54, "...KABHI ZYADA!"}, {0, 54, "AMAVASYA SE POORNIMA"}, {0, 54, "29.5 DIN KA CHAKKAR!"},
    {0, 54, "POORA YA AADHA CHAAND?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "SHAKAL KYUN BADLE?"}, {0, 40, "APNI ROSHNI"}, {0, 34, "NAHI HAI"}, {0, 40, "SURAJ KI ROSHNI"}, {0, 34, "SE CHAMKE"},
    {0, 40, "CHAKKAR"}, {0, 34, "DHARTI KE CHAARON OR"}, {0, 40, "AADHA HISSA"}, {0, 34, "HAMESHA ROSHAN"},
    {0, 40, "KABHI KAM"}, {0, 34, "KABHI ZYADA"}, {0, 40, "29.5 DIN"}, {0, 34, "POORA CHAKKAR"}, {0, 40, "POORNIMA"}, {0, 34, "FULL MOON"},
    {0, 120, "?"}, {0, 34, "SURAJ"}, {0, 34, "DHARTI"}, {0, 32, "AMAVASYA"}, {0, 32, "POORNIMA"}, {0, 32, "HUMEIN YE DIKHTA"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][1], K3}, {SC[2], K4}, {PH[2][1], K5}, {SC[3], K6},
                         {PH[3][1], K7}, {SC[4], K8}, {PH[4][2], K9}, {SC[5], K10}, {PH[5][2], K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 0, C1a, C1b, 0, V[1] + 0.4}, {1, 1, C1c, C1d, 1, PH[1][1]},
                           {2, 0, C2a, C2b, 0, V[2] + 0.4}, {2, 1, C2c, C2d, 1, PH[2][1]}, {3, 2, C3a, C3b, 0, V[3] + 0.4},
                           {4, 2, C4a, C4b, 1, PH[4][2]}, {5, 2, C5a, C5b, 1, SC[5] + 0.2}};
constexpr PillE PILLS[] = {{-1, 0, 0, 0, 0}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
