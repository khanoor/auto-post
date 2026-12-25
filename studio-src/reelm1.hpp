// m1 "Lift Ka 13th Floor" - text, captions, sound cues (times from timelinem1.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outm1"; constexpr int KEY = 0;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, N1, N2, N3, N4, N5, N6, N7, N8, N9, N10, N11, N12, N13, B10, B11, B12, B13, T_Q, T_YR, T_DEC, T_BLD, T_AAO, T_12, T_38, NT };
constexpr TDef TX[] = {{0, 50, "LIFT KA 13TH FLOOR"},
    {0, 54, "BUILDING MEIN SIRF 12 FLOOR THE"}, {0, 54, "EK RAAT, LIFT MEIN..."}, {0, 54, "13 NUMBER CHAMAKNE LAGA!"}, {0, 52, "YE BUTTON PEHLE NAHI THA!"}, {0, 54, "USNE BUTTON DABA DIYA"}, {0, 54, "LIFT UPAR GAYI..."}, {0, 54, "13TH FLOOR!"}, {0, 54, "DARWAZA KHULA..."},
    {0, 54, "SAB KUCH BADLA HUA THA"}, {0, 54, "SAAL 2039!"}, {0, 54, "\"AAO KABIR!\""}, {0, 52, "WO AADMI KHUD KABIR THA!"}, {0, 54, "AAP 13 DABAATE KYA?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 54, "TABHI EK AADMI MUDA..."},
    {0, 50, "1"}, {0, 50, "2"}, {0, 50, "3"}, {0, 50, "4"}, {0, 50, "5"}, {0, 50, "6"}, {0, 50, "7"}, {0, 50, "8"}, {0, 50, "9"}, {0, 50, "10"}, {0, 50, "11"}, {0, 50, "12"}, {0, 62, "13"},
    {0, 110, "10"}, {0, 110, "11"}, {0, 110, "12"}, {0, 110, "13"}, {0, 46, "13?!"}, {0, 120, "2039"}, {0, 50, "DECEMBER"}, {0, 34, "SHANTI TOWER"}, {0, 42, "AAO KABIR!"}, {0, 40, "KABIR, 12 SAAL"}, {0, 40, "KABIR, 25 SAAL"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double LIFT = PS[0][1] - 0.2, GLOW = PS[0][1] + 1.7, PRESS = PS[2][0] + 1.35, F10 = PS[3][1] + 0.05, F11 = PS[3][1] + 0.5, F12 = PS[3][1] + 0.9, F13 = PS[3][2] + 0.5, OPEN = PS[4][0] + 0.5, YEAR = PS[5][1], TURN = PS[6][0] + 0.9, AAO = PS[6][1], SAME = PS[7][0] + 0.7, ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {LIFT, K1}, {GLOW, K2}, {PS[1][1], K3}, {SC[2], K4}, {SC[3], K5}, {F13, K6}, {SC[4], K7}, {PS[4][1] + 1.6, K8}, {YEAR, K9}, {SC[6], K14}, {AAO, K10}, {SC[7], K11}, {ASK, K12}, {PS[7][2], K13}};
constexpr CueE CUES[] = {{0.2, CHIME, 0.6}, {GLOW, PING, 1}, {GLOW + 0.1, BEAT, 1}, {PS[1][1], BEAT, 1}, {PS[2][0] + 0.2, BEAT, 1.1}, {PRESS, LOCK, 0.8}, {PRESS + 0.1, PING, 1}, {SC[3], HUM, 1.2}, {F10, TICK, 1}, {F11, TICK, 1}, {F12, TICK, 1}, {F13, DING, 1.1}, {F13 + 0.1, STING, 0.6},
    {OPEN, CREAK, 0.4}, {OPEN + 0.2, WHISPER, 0.7}, {SC[5] + 0.2, STEP, 1.2}, {SC[5] + 0.6, STEP, 1.2}, {YEAR + 0.6, STING, 0.7}, {SC[6] + 0.3, BEAT, 1}, {TURN, CLOTH, 0.8}, {SAME, SHIMMER, 1.1}, {SAME, CHIME, 0.8}, {ASK, PING, 0.9}, {PS[7][2] + 0.3, DING, 0.8}};
}
