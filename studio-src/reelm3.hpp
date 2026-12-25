// m3 "Laal Suitcase" - text, captions, sound cues (times from timelinem3.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outm3"; constexpr int KEY = 0;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, T_ST, T_NO, T_TR, T_DEDO, T_NAHI, T_MAST, T_L1, T_L2, T_L3, T_OK, T_DADA, NT };
constexpr TDef TX[] = {{0, 50, "LAAL SUITCASE"},
    {0, 52, "EK AADMI NE SUITCASE DIYA..."}, {0, 54, "\"ISE KHOLNA MAT!\""}, {0, 54, "EK GHANTA BEET GAYA..."}, {0, 54, "WO WAPAS NAHI AAYA"}, {0, 54, "SUITCASE KE ANDAR SE..."}, {0, 54, "PHONE BAJNE LAGA!"}, {0, 54, "\"YE MUJHE DE DO!\""}, {0, 52, "\"NAHI, YE AMANAT HAI!\""}, {0, 52, "STATION MASTER KO DE DIYA"},
    {0, 52, "ANDAR AARAV KI PHOTO THI!"}, {0, 54, "AUR EK CHITTHI..."}, {0, 54, "\"TUM PASS HO GAYE!\""}, {0, 54, "WO AARAV KE DADAJI THE!"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "STATION"}, {0, 42, "KHOLNA MAT!"}, {0, 46, "TRING TRING!"}, {0, 42, "MUJHE DE DO"}, {0, 46, "NAHI!"}, {0, 34, "STATION MASTER"}, {0, 44, "PYARE AARAV,"}, {0, 44, "IMAANDARI KI"}, {0, 44, "PARIKSHA MEIN TUM"}, {0, 84, "PASS!"}, {0, 42, "DADAJI!"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double MAT = PS[0][1], GONE = PS[1][1], RNG = PS[2][1], NAHI = PS[3][1], OFFICE = PS[4][1] - 0.2, OPEN = PS[5][0] + 0.5, FOTO = PS[5][1], CHIT = PS[5][1] + 2.1, PASS = PS[6][1] + 1.6, HATT = PS[7][1] + 0.3, ASK = PS[7][2];
constexpr CapE CAPS[] = {{0, K0}, {MAT, K1}, {SC[1], K2}, {GONE, K3}, {SC[2], K4}, {RNG, K5}, {SC[3], K6}, {NAHI, K7}, {SC[4], K8}, {FOTO, K9}, {CHIT, K10}, {PASS - 0.6, K11}, {HATT, K12}, {ASK + 1.6, K13}};
constexpr CueE CUES[] = {{0.3, HUM, 0.6}, {MAT, CHIME, 0.7}, {SC[1] + 0.3, TICK, 1.2}, {SC[1] + 0.8, TICK, 1.2}, {SC[1] + 1.3, TICK, 1.2}, {GONE + 0.3, WHISPER, 0.7}, {SC[2] + 0.4, BEAT, 1}, {RNG, RING, 1.2}, {RNG + 1.3, RING, 1}, {SC[3] + 0.2, STING, 0.6}, {NAHI, BEAT, 1.1}, {SC[4] + 0.3, OWL, 0.9}, {OFFICE + 0.5, STEP, 1.3}, {OFFICE + 0.9, STEP, 1.3},
    {OPEN - 0.3, LOCK, 1}, {OPEN, CREAK, 0.5}, {OPEN + 0.3, SHIMMER, 1.1}, {PASS, SLAM, 0.35}, {PASS + 0.1, SHIMMER, 1.2}, {HATT, SHIMMER, 1}, {HATT + 0.1, CHIME, 0.5}, {ASK + 1.6, PING, 0.8}};
}
