#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outn5"; constexpr int KEY = 0;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_RIYA, T_KK, T_A1, T_A2, T_A3, T_B1, T_B2, T_LIB, T_C1, T_C2, T_C3, T_BAG, KX0, KX1, NT };
constexpr TDef TX[] = {{0, 50, "AAKHRI PANNA"}, {0, 54, "EK PURANI KITAAB MILI..."}, {0, 52, "USPAR RIYA KA HI NAAM THA!"}, {0, 54, "PEHLE PANNE PAR..."}, {0, 52, "RIYA KE AAJ KE KAPDE!"}, {0, 54, "AGLA PANNA PALTA..."}, {0, 54, "\"AB BATTI JAAYEGI\""}, {0, 54, "AUR USI PAL..."}, {0, 54, "BATTI CHALI GAYI!"}, {0, 54, "AAKHRI PANNA KHOLA..."},
    {0, 54, "WO PHATA HUA THA!"}, {0, 54, "PANNA USKE BAG MEIN THA!"}, {0, 54, "PANNA BILKUL KHAALI THA"}, {0, 52, "\"AAGE KI KAHANI TUM LIKHO\""}, {0, 52, "AAPKI KAHANI KA NAAM KYA HOGA?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 90, "RIYA"}, {0, 44, "KI KAHANI"}, {0, 40, "AAJ RIYA NE"}, {0, 40, "BAINGANI KAPDE"}, {0, 40, "PEHNE HAIN"}, {0, 52, "AB BATTI"}, {0, 52, "JAAYEGI"}, {0, 40, "LIBRARY"}, {0, 56, "AAGE KI KAHANI,"}, {0, 72, "TUM LIKHO"}, {0, 40, "THE END?"}, {0, 38, "RIYA KA BAG"}, {0, 52, "RIYA NE TORCH JALAYI"}, {0, 52, "RIYA NE PEN UTHAYA"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double NAME = PS[0][1] - 0.2, READ = PS[1][1], FLIP = PS[2][0] + 0.6, BAT = PS[2][1] + 0.7, OFF = PS[3][1] + 0.9, TOR = PS[4][0] + 0.5, LAST = PS[4][1], TORN = PS[5][0] + 0.9, BAGT = PS[5][1] - 0.2, WRT = PS[6][2], ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {NAME, K1}, {SC[1], K2}, {READ, K3}, {SC[2], K4}, {BAT, K5}, {SC[3], K6}, {OFF, K7}, {SC[4], KX0}, {LAST, K8}, {TORN, K9}, {BAGT, K10}, {SC[6], K11}, {WRT, K12}, {SC[7], KX1}, {ASK, K13}, {PS[7][2], K14}};
constexpr CueE CUES[] = {{0.5, CREAK, 0.5}, {NAME + 0.4, CHIME, 0.8}, {NAME + 0.8, BEAT, 0.9}, {READ + 0.2, WHISPER, 0.8}, {READ + 1.4, BEAT, 1}, {FLIP, CLOTH, 1.2}, {BAT + 0.2, STING, 0.5}, {OFF, LOCK, 1.3}, {OFF + 0.1, STING, 0.6}, {OFF + 0.9, BEAT, 1.1}, {TOR, TICK, 1.5}, {LAST, CLOTH, 1}, {TORN, STING, 0.6}, {BAGT + 0.3, SHIMMER, 0.7}, {SC[6] + 0.3, CLOTH, 0.8}, {WRT, SHIMMER, 1.2}, {SC[7] + 0.3, LOCK, 0.5}, {SC[7] + 0.6, SHIMMER, 0.9}, {PS[7][2], PING, 0.8}};
}
