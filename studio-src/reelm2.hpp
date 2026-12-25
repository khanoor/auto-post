// m2 "Anjaan Number" - text, captions, sound cues (times from timelinem2.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outm2"; constexpr int KEY = -2;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, T_ANJ, T_NEW, T_M1, T_M2, T_Q, T_A, T_CALL, T_NUM, T_MERA, T_BUS, T_AAJ, T_KAL, T_TRING, T_TYPE, NT };
constexpr TDef TX[] = {{0, 50, "ANJAAN NUMBER"},
    {0, 54, "HAR RAAT, THEEK 9 BAJE..."}, {0, 52, "ANJAAN NUMBER SE MESSAGE!"}, {0, 54, "\"KAL CHHATA LE JAANA\""}, {0, 54, "SACH MEIN BAARISH HO GAYI!"}, {0, 54, "\"KAL BUS MAT PAKADNA\""}, {0, 54, "WO BUS KHARAB HO GAYI!"}, {0, 54, "\"TUM KAUN HO?\""}, {0, 54, "\"TUM MUJHE JAANTI HO\""},
    {0, 54, "RIYA NE CALL KAR DIYA..."}, {0, 52, "GHANTI USI KE PHONE MEIN BAJI!"}, {0, 52, "WO USKA APNA NUMBER THA!"}, {0, 54, "BHEJNE WALI: KAL KI RIYA!"}, {0, 52, "KAL KE KHUD SE KYA POOCHTE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "ANJAAN NUMBER"}, {0, 42, "NAYA MESSAGE"}, {0, 42, "KAL CHHATA LE JAANA"}, {0, 42, "KAL BUS MAT PAKADNA"}, {0, 42, "TUM KAUN HO?"}, {0, 42, "TUM MUJHE JAANTI HO"}, {0, 40, "INCOMING CALL"}, {0, 58, "98XXX XX021"}, {0, 38, "MERA NUMBER"}, {0, 32, "CITY BUS"}, {0, 42, "AAJ KI RIYA"}, {0, 42, "KAL KI RIYA"}, {0, 44, "TRING TRING"}, {0, 36, "9:00 PM"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double PH1 = PS[0][1] - 0.2, RAIN = PS[1][2] - 0.1, M1 = PS[1][1], M2 = PS[2][1], BUSB = PS[2][2] - 0.1, Q = PS[3][0] + 0.9, A = PS[3][1] + 0.7, CALLT = V[4] + 0.9, RNG = V[5] + 0.2, LOOKN = PS[5][1] - 0.1, MATCH = PS[6][0] + 0.9, FUT = PS[6][1] - 0.1, ASK = PS[7][0];
constexpr CapE CAPS[] = {{0, K0}, {PH1, K1}, {M1, K2}, {RAIN, K3}, {M2, K4}, {BUSB + 1.4, K5}, {Q, K6}, {A, K7}, {SC[4], K8}, {SC[5], K9}, {MATCH, K10}, {FUT, K11}, {ASK, K12}, {PS[7][1], K13}};
constexpr CueE CUES[] = {{0.3, CHIME, 0.8}, {PH1 + 0.3, PING, 1.1}, {M1, PING, 1.1}, {RAIN + 0.1, THUNDER, 0.8}, {M2, PING, 1.1}, {BUSB + 1.5, SLAM, 0.5}, {Q, PING, 0.7}, {A, PING, 1.1}, {A + 0.3, BEAT, 1}, {A + 1.1, BEAT, 1}, {CALLT + 0.2, BEAT, 1.1}, {CALLT + 1, BEAT, 1.2}, {RNG, RING, 1.2}, {RNG + 0.5, STING, 0.6}, {RNG + 1.4, RING, 1}, {LOOKN + 0.8, BEAT, 1},
    {MATCH, STING, 0.8}, {FUT + 0.2, SHIMMER, 1.2}, {FUT + 0.2, CHIME, 0.8}, {ASK + 0.3, WHISPER, 0.7}, {PS[7][1] + 0.4, PING, 1.1}};
}
