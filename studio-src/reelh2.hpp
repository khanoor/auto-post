// h2 "Kuen Ki Awaaz" - text, captions, sound cues (times from timelineh2.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outh2"; constexpr int KEY = -2;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, N1, N2, N3, N4, N5, T_NO, T_YES, NT };
constexpr TDef TX[NT] = {{0, 50, "KUEN KI AWAAZ"},
    {0, 54, "EK PURANA KUAN THA..."}, {0, 54, "HAR RAAT EK AWAAZ AATI"}, {0, 52, "WO BACHCHON KO PUKARTI THI"}, {0, 54, "DADI KEHTI THIN..."}, {0, 52, "\"KABHI JAWAB MAT DENA!\""},
    {0, 54, "EK RAAT, AWAAZ AAYI"}, {0, 54, "\"CHHOTU... O CHHOTU!\""}, {0, 54, "CHHOTU KUEN KE PAAS GAYA"}, {0, 54, "USNE JAWAB DE DIYA!"}, {0, 54, "SAB SHAANT HO GAYA..."}, {0, 54, "CHHOTU GHAR LAUT AAYA"},
    {0, 54, "AGLI RAAT, PHIR AWAAZ AAYI"}, {0, 52, "WO CHHOTU KI AWAAZ THI!"}, {0, 54, "TOH GHAR PAR KAUN THA?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 44, "MEERA..."}, {0, 44, "RAJU..."}, {0, 44, "RIYA..."}, {0, 56, "CHHOTU..."}, {0, 50, "MAIN YAHAN HOON!"}, {0, 40, "JAWAB MAT DENA!"}, {0, 40, "HAAN, MAIN YAHAN HOON!"}};
constexpr double VOICE = PH[0][1], WARN = PH[2][1], CALLT = PH[3][1], SAID = PH[4][1], YES = PH[4][2], HOME = PH[5][2], HIS = PH[6][3], ASK = PH[7][1];
constexpr CapE CAPS[] = {{0, K0}, {VOICE, K1}, {SC[1], K2}, {SC[2], K3}, {WARN, K4}, {SC[3], K5}, {CALLT, K6}, {SC[4], K7}, {SAID, K8}, {SC[5], K9}, {HOME, K10}, {SC[6], K11}, {HIS, K12}, {SC[7], K13}, {PH[7][2], K14}};
constexpr CueE CUES[] = {{0.3, OWL, 1}, {VOICE + 1.6, CALL, 1}, {SC[1] + 0.8, CALL, 1}, {SC[1] + 2.2, WHISPER, 0.8}, {WARN, THUNDER, 0.6}, {CALLT + 0.2, CALL, 1.2}, {SC[4] + 0.3, STEP, 1}, {SC[4] + 0.9, STEP, 1}, {SC[4] + 1.5, STEP, 1}, {SAID, BEAT, 1}, {SAID + 0.8, BEAT, 1},
    {YES + 1.1, STING, 0.5}, {HOME + 0.2, STEP, 1}, {HOME + 0.8, STEP, 1}, {HOME + 1.4, STEP, 1}, {SC[6] + 0.6, OWL, 0.8}, {PH[6][2], CALL, 1}, {HIS + 1.6, STING, 0.7}, {SC[7] + 0.2, BEAT, 1}, {SC[7] + 1.1, BEAT, 1.1}, {ASK + 1.1, GIGGLE, 1}};
}
