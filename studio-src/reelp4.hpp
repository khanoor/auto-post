#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outp4"; constexpr int KEY = 1;
enum { TITLE, K00, K01, K10, K11, K20, K21, K30, K31, K40, K41, K50, K51, K60, K61, K62, K70, K71, KC, T_QM, T_NO, T_PATA, T_TAN, T_MERA, T_SAAL, T_GARMI, NT };
constexpr TDef TX[] = {{0, 50, "KHOYA HUA GAON"}, {0, 50, "KABIR KO PURANA NAKSHA MILA"}, {0, 50, "EK GAON JO KOI NAHI JAANTA!"}, {0, 54, "USNE SABSE POOCHHA..."}, {0, 54, "\"AISA KOI GAON NAHI HAI\""}, {0, 54, "KABIR NAKSHA LEKAR NIKLA"}, {0, 54, "WAHAN SIRF EK JHEEL THI!"}, {0, 50, "TABHI PAANI KE NEECHE SE..."}, {0, 54, "GHANTI KI AAWAZ AAYI!"}, {0, 54, "GARMIYON MEIN PHIR LAUTA"}, {0, 50, "JHEEL KA PAANI UTAR RAHA THA"}, {0, 54, "PAANI KE BEECH SE..."}, {0, 54, "EK MANDIR BAHAR AA GAYA!"}, {0, 50, "DADAJI KI AANKHEIN BHAR AAYIN"}, {0, 54, "\"YE MERA GAON HAI\""}, {0, 50, "BAANDH BANA, GAON DOOB GAYA"}, {0, 50, "DADAJI SAALON BAAD GHAR LAUTE"}, {0, 50, "AAPKE GAON KA NAAM KYA HAI?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 80, "?"}, {0, 40, "AISA KOI GAON NAHI!"}, {0, 40, "YE GAON KAHAN HAI?"}, {0, 54, "TAN! TAN!"}, {0, 42, "YE MERA GAON HAI"}, {0, 40, "BAHUT SAAL PEHLE"}, {0, 40, "GARMIYAN"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double A(int s, int k) { return PS[s][k] - 0.1; }  // start of phrase k in scene s
constexpr CapE CAPS[] = {{SC[0], K00}, {A(0,1), K01}, {SC[1], K10}, {A(1,1), K11}, {SC[2], K20}, {A(2,1), K21}, {SC[3], K30}, {A(3,1), K31}, {SC[4], K40}, {A(4,1), K41}, {SC[5], K50}, {A(5,1), K51}, {SC[6], K60}, {A(6,1), K61}, {A(6,2), K62}, {SC[7], K70}, {A(7,1), K71}, {A(7,2), KC}};
constexpr CueE CUES[] = {{0.5, CREAK, 0.6}, {A(0,1), CLOTH, 0.8}, {A(0,1) + 1.2, STING, 0.5}, {SC[1] + 0.4, PING, 0.6}, {A(1,1), BEAT, 0.9}, {SC[2] + 0.4, STEP, 1.2}, {SC[2] + 0.9, STEP, 1.2}, {SC[2] + 1.4, STEP, 1.2}, {A(2,1), STING, 0.5}, {SC[3] + 0.4, WHISPER, 0.9}, {A(3,1) - 0.3, DING, 1}, {A(3,1) + 0.7, DING, 1}, {A(3,1) + 0.9, BEAT, 1}, {SC[4] + 0.3, CHIME, 0.5}, {A(4,1), HUM, 0.5}, {SC[5] + 0.2, HUM, 0.9}, {A(5,1), STING, 0.5}, {A(5,1) + 0.5, DING, 1}, {SC[6] + 0.3, CHIME, 0.6}, {A(6,1), SHIMMER, 1.1}, {A(6,2), THUNDER, 0.6}, {SC[7] + 0.3, DING, 0.9}, {SC[7] + 0.8, SHIMMER, 0.9}, {A(7,2), PING, 0.8}};
}
