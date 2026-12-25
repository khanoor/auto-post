// m4 "Gaon Ka Chor" - text, captions, sound cues (times from timelinem4.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outm4"; constexpr int KEY = 2;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, T_SAR, T_MAS, T_DAD, T_PAK, T_Q, T_KAM, NT };
constexpr TDef TX[] = {{0, 50, "GAON KA CHOR"},
    {0, 54, "HAR RAAT CHORI HOTI THI..."}, {0, 54, "SIRF EK JOOTA!"}, {0, 52, "SARPANCH KA, MASTERJI KA..."}, {0, 54, "DADI KI CHAPPAL BHI!"}, {0, 52, "\"MAIN CHOR KO PAKDUNGA!\""}, {0, 54, "AADHI RAAT, EK PARCHHAI..."}, {0, 54, "JOOTA LEKAR BHAAG GAYI!"}, {0, 52, "PAIRON KE NISHAAN MILE"}, {0, 54, "EK PURANA GODOWN..."},
    {0, 54, "DO AANKHEIN CHAMKI!"}, {0, 54, "CHOR EK KUTTA THA!"}, {0, 52, "JOOTON MEIN USKE BACHCHE!"}, {0, 52, "GAON WALON NE KAMBAL DIYA"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 38, "SARPANCH"}, {0, 38, "MASTERJI"}, {0, 38, "DADI"}, {0, 40, "MAIN PAKDUNGA!"}, {0, 80, "?"}, {0, 40, "AB THAND NAHI!"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double ONE = PS[0][1] - 0.1, S1 = PS[1][0] + 0.7, S2 = PS[1][0] + 1.8, S3 = PS[1][1] + 1.0, PAK = PS[2][1], SHAD = PS[3][0] + 1.0, RUN = PS[3][1], EYE = PS[5][1] - 0.2, TORCH = PS[6][0] + 0.7, DOG = PS[6][1], PUP = PS[6][2], ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {ONE, K1}, {SC[1], K2}, {PS[1][1], K3}, {SC[2], K4}, {SC[3], K5}, {RUN, K6}, {SC[4], K7}, {SC[5], K8}, {EYE, K9}, {DOG, K10}, {PUP, K11}, {SC[7], K12}, {ASK + 1.8, K13}};
constexpr CueE CUES[] = {{0.3, OWL, 0.9}, {ONE + 0.9, STING, 0.5}, {S1, CLOTH, 0.8}, {S2, CLOTH, 0.8}, {S3, CLOTH, 0.8}, {S3 + 0.2, CHIME, 0.6}, {PAK, BEAT, 0.9}, {SC[3] + 0.2, OWL, 0.8}, {SHAD, BEAT, 1}, {SHAD + 0.8, BEAT, 1.1}, {RUN, STING, 0.6}, {RUN + 0.3, STEP, 1.3}, {RUN + 0.5, STEP, 1.3}, {RUN + 0.7, STEP, 1.2}, {RUN + 0.9, STEP, 1}, {SC[4] + 0.4, STEP, 1}, {SC[4] + 0.9, STEP, 1}, {SC[4] + 1.4, STEP, 1},
    {SC[5] + 0.6, CREAK, 0.9}, {EYE + 0.4, STING, 0.8}, {EYE + 1.2, BEAT, 1.1}, {TORCH, TICK, 1.4}, {DOG + 0.2, WHINE, 1.1}, {PUP + 0.6, SHIMMER, 1.1}, {PUP + 1.4, WHINE, 0.7}, {SC[7] + 0.4, SHIMMER, 0.8}, {ASK + 1.8, PING, 0.8}};
}
