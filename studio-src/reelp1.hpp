#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outp1"; constexpr int KEY = -1;
enum { TITLE, K00, K01, K10, K11, K20, K21, K30, K31, K40, K41, K50, K51, K60, K61, K62, K70, K71, KC, T_WAHAM, T_TARA, T_FRM, T_DIDI, T_TD2, T_OLD, T_QM, NT };
constexpr TDef TX[] = {{0, 50, "AAINE KA DOOSRA CHEHRA"}, {0, 54, "MEERA NE HAATH HILAYA"}, {0, 54, "PARCHHAI NE 1 SECOND BAAD!"}, {0, 54, "MEERA NE SOCHA..."}, {0, 54, "\"SHAYAD MERA WAHAM HAI\""}, {0, 54, "USNE JEEBH NIKAALI"}, {0, 54, "PARCHHAI BAS MUSKURAYI!"}, {0, 54, "MEERA NE AAINE KO CHHUA"}, {0, 54, "WAHAN KAANCH THA HI NAHI!"}, {0, 54, "WO AAINA NAHI THA"}, {0, 54, "BAS EK KHAALI FRAME THA"}, {0, 54, "AUR US PAAR..."}, {0, 54, "KOI SACH MEIN KHADA THA!"}, {0, 54, "WO JUDWA BEHEN TARA THI!"}, {0, 50, "BACHPAN MEIN BICHHAD GAYI THI"}, {0, 54, "AAJ GHAR LAUTI THI"}, {0, 54, "DONO BEHNEIN GALE LAGIN"}, {0, 54, "AAPKE BHAI-BEHEN KA NAAM?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 42, "SHAYAD WAHAM HAI"}, {0, 42, "TARA"}, {0, 40, "KHAALI FRAME"}, {0, 44, "MEERA!"}, {0, 44, "TARA!"}, {0, 36, "MEERA + TARA"}, {0, 80, "?"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double A(int s, int k) { return PS[s][k] - 0.1; }  // start of phrase k in scene s
constexpr CapE CAPS[] = {{SC[0], K00}, {A(0,1), K01}, {SC[1], K10}, {A(1,1), K11}, {SC[2], K20}, {A(2,1), K21}, {SC[3], K30}, {A(3,1), K31}, {SC[4], K40}, {A(4,1), K41}, {SC[5], K50}, {A(5,1), K51}, {SC[6], K60}, {A(6,1), K61}, {A(6,2), K62}, {SC[7], K70}, {A(7,1), K71}, {A(7,2), KC}};
constexpr CueE CUES[] = {{0.9, CLOTH, 0.7}, {A(0,1) + 0.3, STING, 0.6}, {A(0,1) + 1.2, BEAT, 1}, {A(1,1), TICK, 1}, {SC[2] + 0.6, PING, 0.6}, {A(2,1), WHISPER, 0.9}, {A(2,1) + 0.8, BEAT, 1.1}, {SC[3] + 0.5, CREAK, 0.6}, {SC[3] + 1.6, BEAT, 1}, {A(3,1), STING, 0.7}, {SC[4] + 0.3, CHIME, 0.6}, {A(4,1), WHISPER, 0.7}, {SC[5] + 0.3, STEP, 1.3}, {SC[5] + 0.9, STEP, 1.3}, {A(5,1), STING, 0.7}, {A(5,1) + 0.7, BEAT, 1.1}, {SC[6] + 0.3, SHIMMER, 1.2}, {A(6,1), CHIME, 0.5}, {A(6,2), SHIMMER, 0.9}, {SC[7] + 0.5, SHIMMER, 0.9}, {A(7,2), PING, 0.8}};
}
