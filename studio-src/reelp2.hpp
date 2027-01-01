#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outp2"; constexpr int KEY = 0;
enum { TITLE, K00, K01, K10, K11, K20, K21, K30, K31, K40, K41, K50, K51, K60, K61, K62, K70, K71, KC, T_REH, T_SCH, T_AB2, T_KAKA, T_TEN, T_MTH, T_SHH, T_BRD, T_SHB, T_QM, NT };
constexpr TDef TX[] = {{0, 50, "BAND KAMRE KI ROSHNI"}, {0, 50, "EK KAMRA SAALON SE BAND THA"}, {0, 54, "PHIR BHI BATTI JALTI THI!"}, {0, 54, "BACHCHE KEHTE THE..."}, {0, 54, "\"WAHAN KOI REHTA HAI\""}, {0, 54, "EK SHAAM AARAV AUR RIYA..."}, {0, 54, "CHUPKE SE WAHAN PAHUNCHE"}, {0, 54, "ANDAR SE AAWAZ AAYI!"}, {0, 54, "KOI KUCHH BOL RAHA THA..."}, {0, 54, "AARAV NE DARWAZA CHHUA"}, {0, 54, "APNE AAP KHUL GAYA!"}, {0, 54, "CHOWKIDAR KAKA THE!"}, {0, 50, "SAAMNE KITAABEIN KHULI THIN"}, {0, 50, "BACHPAN MEIN PADH NAHI PAAYE"}, {0, 54, "ISLIYE RAAT KO CHHUPKAR..."}, {0, 50, "10VI KI TAIYAARI KAR RAHE THE"}, {0, 50, "AB BACHCHE UNHE PADHATE HAIN"}, {0, 54, "AAPKA FAVOURITE SUBJECT?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 42, "WAHAN KOI REHTA HAI!"}, {0, 38, "SCHOOL"}, {0, 40, "A + B ... A + B ..."}, {0, 40, "CHOWKIDAR KAKA"}, {0, 64, "CLASS 10"}, {0, 46, "GANIT"}, {0, 42, "SHHH!"}, {0, 54, "5 x 5 = 25"}, {0, 44, "SHABASH KAKA!"}, {0, 80, "?"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double A(int s, int k) { return PS[s][k] - 0.1; }  // start of phrase k in scene s
constexpr CapE CAPS[] = {{SC[0], K00}, {A(0,1), K01}, {SC[1], K10}, {A(1,1), K11}, {SC[2], K20}, {A(2,1), K21}, {SC[3], K30}, {A(3,1), K31}, {SC[4], K40}, {A(4,1), K41}, {SC[5], K50}, {A(5,1), K51}, {SC[6], K60}, {A(6,1), K61}, {A(6,2), K62}, {SC[7], K70}, {A(7,1), K71}, {A(7,2), KC}};
constexpr CueE CUES[] = {{0.4, OWL, 0.9}, {A(0,1), LOCK, 0.6}, {A(0,1) + 0.2, STING, 0.5}, {A(1,1), WHISPER, 0.8}, {SC[2] + 0.4, STEP, 1.1}, {SC[2] + 1.0, STEP, 1.1}, {SC[2] + 1.6, STEP, 1.1}, {A(2,1) + 0.8, STEP, 1.1}, {SC[3] + 0.3, WHISPER, 1}, {A(3,1), WHISPER, 1}, {A(3,1) + 1, BEAT, 1.1}, {SC[4] + 0.9, BEAT, 1.1}, {A(4,1), CREAK, 1.1}, {A(4,1) + 1.2, STING, 0.6}, {SC[5] + 0.3, CHIME, 0.7}, {A(5,1), SHIMMER, 1}, {A(6,1), CHIME, 0.5}, {A(6,2), SHIMMER, 0.9}, {SC[7] + 0.4, SHIMMER, 0.9}, {A(7,2), PING, 0.8}};
}
