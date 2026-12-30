#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outn2"; constexpr int KEY = -2;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_13, T_ROLL, T_DOT, T_KOI, T_WO, T_PRES, T_HOSP, T_WEL, T_AB, KX0, KX1, NT };
constexpr TDef TX[] = {{0, 50, "KHAALI KURSI"}, {0, 52, "EK KURSI HAMESHA KHAALI THI"}, {0, 54, "PHIR BHI ROZ HAAZIRI!"}, {0, 54, "\"ROLL NUMBER 13?\""}, {0, 54, "HAR ROZ BAS KHAMOSHI"}, {0, 54, "MEERA NE POOCHHA..."}, {0, 52, "\"WAHAN KOI NAHI BAITHTA!\""}, {0, 54, "\"WO ZAROOR AAYEGA\""}, {0, 54, "PHIR EK SUBAH..."}, {0, 54, "\"ROLL NUMBER 13?\""},
    {0, 54, "PEECHE SE AAWAZ AAYI!"}, {0, 54, "DARWAZE PAR KABIR THA!"}, {0, 52, "EK SAAL SE HOSPITAL MEIN THA"}, {0, 54, "AAJ THEEK HOKAR LAUTA"}, {0, 52, "AAP KISKA INTEZAAR KAR RAHE HO?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 60, "13"}, {0, 42, "ROLL NO. 13?"}, {0, 60, ". . ."}, {0, 40, "WAHAN KOI NAHI HAI!"}, {0, 42, "WO AAYEGA"}, {0, 46, "PRESENT MA'AM!"}, {0, 38, "HOSPITAL"}, {0, 54, "WELCOME KABIR!"}, {0, 60, "2 + 3 = 5"}, {0, 52, "TEACHER BOLIN..."}, {0, 52, "POORI CLASS NE TAALI BAJAYI"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double ROLL = PS[0][1] - 0.1, SIL = PS[1][1], KOI = PS[2][1], WO = PS[3][1], CALL2 = PS[4][1], PRES = PS[5][1], HOSP = PS[6][1] - 0.1, BACK = PS[6][2] - 0.1, ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {ROLL, K1}, {SC[1], K2}, {SIL, K3}, {SC[2], K4}, {KOI, K5}, {SC[3], KX0}, {WO, K6}, {SC[4], K7}, {CALL2, K8}, {SC[5], K9}, {SC[6], K10}, {HOSP, K11}, {BACK, K12}, {SC[7], KX1}, {ASK, K13}, {PS[7][2], K14}};
constexpr CueE CUES[] = {{0.4, CHIME, 0.7}, {ROLL + 0.8, TICK, 1}, {SC[1] + 0.2, TICK, 1.2}, {SIL, TICK, 1.3}, {SIL + 0.5, TICK, 1.3}, {SIL + 1.0, TICK, 1.3}, {SIL + 1.2, WHISPER, 0.6}, {KOI, BEAT, 0.9}, {WO, CHIME, 0.5}, {CALL2, BEAT, 1}, {CALL2 + 0.9, BEAT, 1.1}, {SC[5] + 0.3, CREAK, 0.9}, {PRES - 0.1, STING, 0.35}, {PRES + 0.3, SHIMMER, 1.2}, {BACK, SHIMMER, 1}, {SC[7] + 0.2, SHIMMER, 1}, {SC[7] + 1, PING, 0.7}, {PS[7][2], PING, 0.8}};
}
