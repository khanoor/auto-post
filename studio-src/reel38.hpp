// s38 "Mobile phone par awaaz kaise pahunchti hai?" - text, banners, captions, cards (times from timeline38.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out38"; constexpr int KEY = 5;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_HELLO, T_MIC, T_TOWER, T_SPK, NT };
constexpr TDef TX[NT] = {
    {0, 36, "PHONE KA RAAZ"}, {0, 36, "MIC"}, {0, 36, "RADIO TARANG"}, {0, 36, "MOBILE TOWER"}, {0, 36, "TOWER SE TOWER"}, {0, 36, "SPEAKER"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "AWAAZ KAISE PAHUNCHTI?"}, {0, 52, "MIC: AWAAZ SE SIGNAL"}, {0, 50, "SIGNAL BANE RADIO TARANG"},
    {0, 54, "HAWA MEIN UDI!"}, {0, 54, "TOWER NE PAKDA!"}, {0, 54, "AUR AAGE BHEJA"}, {0, 54, "TOWER SE TOWER"},
    {0, 54, "DOOSRE PHONE TAK!"}, {0, 52, "SPEAKER: PHIR SE AWAAZ"}, {0, 54, "SAB EK PAL MEIN!"}, {0, 52, "KISE PHONE KARTE HO?"},
    {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "AWAAZ KAISE JAATI?"}, {0, 40, "MIC"}, {0, 34, "AWAAZ SE BIJLI"}, {0, 40, "TARANG"}, {0, 34, "DIKHTI NAHI!"},
    {0, 40, "TOWER"}, {0, 34, "PAKDE AUR BHEJE"}, {0, 40, "RAFTAAR"}, {0, 34, "ROSHNI JITNI TEZ!"},
    {0, 40, "MUMMY"}, {0, 40, "PAPA"}, {0, 40, "DOST"},
    {0, 120, "?"}, {0, 36, "HELLO!"}, {0, 32, "MIC"}, {0, 32, "TOWER"}, {0, 32, "SPEAKER"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {PH[2][1], K4}, {SC[3], K5}, {PH[3][1], K6},
                         {SC[4], K7}, {PH[4][1], K8}, {SC[5], K9}, {PH[5][1], K10}, {PH[5][2], K11}, {PH[5][3], K12}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.8}, {2, 2, C2a, C2b, 0, V[2] + 0.6},
                           {3, 2, C3a, C3b, 1, V[3] + 0.5}, {4, 2, C4a, C4b, 0, V[4] + 0.6}};
constexpr PillE PILLS[] = {{5, 3, P1, PH[5][2] + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {PH[4][1]};
constexpr double RUMBLES[] = {0};
}
