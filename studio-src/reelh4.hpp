// h4 "Aakhri Bus" - text, captions, sound cues (times from timelineh4.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outh4"; constexpr int KEY = -1;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, T_BUS, T_NO, T_HA, T_20, T_TK1, T_TK2, T_TK3, NT };
constexpr TDef TX[NT] = {{0, 50, "AAKHRI BUS"},
    {0, 54, "RAAT KI AAKHRI BUS..."}, {0, 54, "USMEIN SIRF AARAV THA"}, {0, 54, "CONDUCTOR NE TICKET DIYA"}, {0, 54, "\"PEECHE MAT DEKHNA!\""}, {0, 54, "SUNSAAN SADAK..."}, {0, 54, "PEECHE KI SEAT SE..."}, {0, 54, "KISI KE HASNE KI AWAAZ!"},
    {0, 54, "AARAV NE PEECHE DEKHA"}, {0, 54, "SAARI SEATEIN KHAALI!"}, {0, 54, "CONDUCTOR BHI NAHI THA"}, {0, 54, "DRIVER BHI NAHI!"}, {0, 54, "AARAV BHAAGKAR UTRA"}, {0, 50, "WO BUS 20 SAAL PEHLE BAND THI!"}, {0, 52, "TICKET AB BHI HAATH MEIN THA"}, {0, 54, "AAP PEECHE DEKHTE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 30, "AAKHRI BUS"}, {0, 40, "PEECHE MAT DEKHNA"}, {0, 50, "HA HA HA..."}, {0, 40, "20 SAAL PEHLE BAND!"}, {0, 60, "AAKHRI BUS"}, {0, 44, "SEAT NO. 13"}, {0, 56, "25 DEC 2006"}};
constexpr double INS = PH[0][1] - 0.2, WARN = PH[1][2], LAUGH = PH[3][2], TURN = V[4] + 0.9, EMPTY = PH[4][2], NOCON = PH[5][1], NODRV = PH[5][2], OLD = PH[6][1], TWENTY = PH[6][3], ASK = PH[7][2];
constexpr CapE CAPS[] = {{0, K0}, {INS, K1}, {SC[1], K2}, {WARN, K3}, {SC[2], K4}, {SC[3], K5}, {LAUGH, K6}, {SC[4], K7}, {EMPTY, K8}, {NOCON, K9}, {NODRV, K10}, {SC[6], K11}, {TWENTY, K12}, {SC[7], K13}, {ASK, K14}, {PH[7][3], K15}};
constexpr CueE CUES[] = {{0.3, OWL, 0.8}, {INS, CREAK, 0.5}, {WARN, CHIME, 0.8}, {SC[2] + 0.4, THUNDER, 0.9}, {SC[3] + 0.4, BEAT, 0.9}, {SC[3] + 1.3, BEAT, 1}, {LAUGH + 1.0, GIGGLE, 1.3}, {SC[4] + 0.2, BEAT, 1}, {TURN, CREAK, 0.7}, {EMPTY + 0.8, STING, 0.8},
    {NOCON, WHISPER, 0.9}, {NODRV + 0.7, STING, 1}, {SC[6] + 0.2, STEP, 1.4}, {SC[6] + 0.5, STEP, 1.4}, {SC[6] + 0.8, STEP, 1.4}, {SC[6] + 1.1, STEP, 1.2}, {TWENTY + 0.6, SHIMMER, 1}, {TWENTY + 0.6, CHIME, 0.9}, {SC[7] + 0.5, BEAT, 1}, {SC[7] + 1.4, BEAT, 1}, {ASK + 1.5, GIGGLE, 0.9}};
}
