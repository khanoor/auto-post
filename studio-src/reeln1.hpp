#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outn1"; constexpr int KEY = 0;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_20, T_P1, T_P2, T_P3, T_P4, T_DOST, T_CHI, KX0, NT };
constexpr TDef TX[] = {{0, 50, "20 RUPAYE KA NOTE"}, {0, 52, "DUKAAN SE 20 KA NOTE MILA"}, {0, 54, "SAATH MEIN EK PARCHI!"}, {0, 54, "PARCHI PAR LIKHA THA..."}, {0, 52, "\"PEECHE MUDKAR DEKHO\""}, {0, 54, "AARAV MUDA..."}, {0, 54, "PEECHE KOI NAHI THA!"}, {0, 54, "AGLE DIN PHIR EK PARCHI"}, {0, 54, "\"KAL PARK MEIN AANA\""}, {0, 52, "AARAV RAJU KO SAATH LE GAYA"},
    {0, 54, "PARK EKDUM KHAALI THA"}, {0, 54, "PED KE PEECHE PAIR DIKHE!"}, {0, 52, "WO CHIKU THA, NAYA LADKA"}, {0, 54, "BAS EK DOST CHAHIYE THA"}, {0, 52, "AAPKA BEST FRIEND KAUN HAI?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 60, "20"}, {0, 70, "PEECHE"}, {0, 70, "MUDKAR DEKHO"}, {0, 70, "KAL PARK"}, {0, 70, "MEIN AANA"}, {0, 42, "DOST BANOGE?"}, {0, 40, "CHIKU"}, {0, 52, "AB TEENO ROZ KHELTE HAIN"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double P1 = PS[0][1] - 0.1, W1 = PS[1][1], TN = PS[2][0] + 0.5, W2 = PS[3][1], LEG = PS[5][1], CH = PS[6][0] + 1.2, DOST = PS[6][2], ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {P1, K1}, {SC[1], K2}, {W1, K3}, {SC[2], K4}, {PS[2][1], K5}, {SC[3], K6}, {W2, K7}, {SC[4], K8}, {PS[4][1], K9}, {SC[5], K10}, {SC[6], K11}, {DOST, K12}, {SC[7], KX0}, {ASK, K13}, {PS[7][2], K14}};
constexpr CueE CUES[] = {{0.5, PING, 0.6}, {P1 + 0.2, CLOTH, 0.8}, {P1 + 0.5, CHIME, 0.7}, {W1, BEAT, 1}, {W1 + 0.9, BEAT, 1}, {TN, CLOTH, 1}, {PS[2][1], STING, 0.6}, {PS[2][1] + 0.9, WHISPER, 0.8}, {SC[3] + 0.3, CLOTH, 0.8}, {W2, CHIME, 0.7}, {SC[4] + 0.4, STEP, 1.2}, {SC[4] + 0.8, STEP, 1.2}, {SC[4] + 1.2, STEP, 1.2}, {PS[4][1], CREAK, 0.7}, {PS[4][1] + 1.4, BEAT, 1}, {LEG, STING, 0.7}, {LEG + 0.8, BEAT, 1.1}, {CH - 0.4, STEP, 1}, {CH, SHIMMER, 1}, {DOST + 0.3, PING, 0.8}, {SC[7] + 0.2, SHIMMER, 0.8}, {PS[7][2], PING, 0.8}};
}
