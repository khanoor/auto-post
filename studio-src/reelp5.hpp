#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outp5"; constexpr int KEY = -2;
enum { TITLE, K00, K01, K10, K11, K20, K21, K30, K31, K40, K41, K50, K51, K52, K60, K61, K62, K70, K71, KC, T_MAST, T_MON, T_TUE, T_AAJ, T_H1, T_H2, T_H3, T_BUS, T_RUKO, T_H4, T_QM, NT };
constexpr TDef TX[] = {{0, 50, "KAL KA AKHBAAR"}, {0, 54, "AARAV KO EK AKHBAAR MILA"}, {0, 54, "USPAR KAL KI TAREEKH THI!"}, {0, 54, "USMEIN LIKHA THA..."}, {0, 54, "\"AAJ SHAAM TEZ BAARISH\""}, {0, 54, "AASMAAN EKDUM SAAF THA"}, {0, 54, "ACHANAK BAARISH SHURU!"}, {0, 54, "AGLI KHABAR PADHI..."}, {0, 54, "\"PURANA PUL TOOT GAYA!\""}, {0, 54, "AARAV KA DIL DHADKA!"}, {0, 50, "USI PUL SE SCHOOL BUS AANI THI"}, {0, 50, "AARAV POORI TAAKAT SE BHAAGA"}, {0, 54, "LAAL KAPDA HILAYA"}, {0, 54, "AUR BUS RUK GAYI!"}, {0, 54, "AAKHRI KHABAR BADAL GAYI!"}, {0, 54, "AB LIKHA THA..."}, {0, 54, "\"AARAV NE SABKO BACHAYA!\""}, {0, 50, "KAL KA AKHBAAR AAP LIKHTE HO"}, {0, 54, "AAPKI HEADLINE KYA HOGI?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 72, "SAMACHAR"}, {0, 52, "SOMWAR"}, {0, 40, "MANGALWAR"}, {0, 36, "AAJ"}, {0, 48, "SHAAM KO TEZ BAARISH"}, {0, 50, "PURANA PUL TOOTA!"}, {0, 48, "AARAV NE SABKO BACHAYA"}, {0, 40, "SCHOOL"}, {0, 48, "RUKO!"}, {0, 54, "AAPKI HEADLINE?"}, {0, 80, "?"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double A(int s, int k) { return PS[s][k] - 0.1; }  // start of phrase k in scene s
constexpr CapE CAPS[] = {{SC[0], K00}, {A(0,1), K01}, {SC[1], K10}, {A(1,1), K11}, {SC[2], K20}, {A(2,1), K21}, {SC[3], K30}, {A(3,1), K31}, {SC[4], K40}, {A(4,1), K41}, {SC[5], K50}, {A(5,1), K51}, {A(5,2), K52}, {SC[6], K60}, {A(6,1), K61}, {A(6,2), K62}, {SC[7], K70}, {A(7,1), K71}, {A(7,2), KC}};
constexpr CueE CUES[] = {{0.5, CLOTH, 0.9}, {A(0,1) + 0.5, STING, 0.6}, {SC[1] + 0.2, CLOTH, 0.7}, {A(1,1), CHIME, 0.6}, {SC[2] + 0.4, PING, 0.5}, {A(2,1), THUNDER, 1}, {A(2,1) + 0.3, STING, 0.5}, {SC[3] + 0.2, CLOTH, 0.8}, {A(3,1), SLAM, 0.6}, {A(3,1) + 0.8, BEAT, 1.1}, {SC[4] + 0.4, BEAT, 1.2}, {SC[4] + 1.2, BEAT, 1.2}, {A(4,1), HUM, 0.9}, {A(4,1) + 1.5, BEAT, 1.2}, {SC[5] + 0.2, STEP, 1.5}, {SC[5] + 0.5, STEP, 1.5}, {SC[5] + 0.8, STEP, 1.5}, {SC[5] + 1.1, STEP, 1.5}, {SC[5] + 1.4, STEP, 1.5}, {SC[5] + 1.7, STEP, 1.5}, {A(5,1), CLOTH, 1.2}, {A(5,1) + 0.8, CLOTH, 1.2}, {A(5,2), SLAM, 0.5}, {SC[6] + 0.3, SHIMMER, 0.8}, {A(6,2), SHIMMER, 1.2}, {SC[7] + 0.4, SHIMMER, 0.8}, {A(7,2), PING, 0.8}};
}
