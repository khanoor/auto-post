// h3 "Peepal Ke Neeche Wali Dadi" - text, captions, sound cues (times from timelineh3.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outh3"; constexpr int KEY = 2;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_Q, T_12, T_50, T_TIK, T_MY, NT };
constexpr TDef TX[NT] = {{0, 50, "PEEPAL WALI DADI"},
    {0, 54, "EK PEEPAL KA PED THA..."}, {0, 52, "NEECHE EK BOODHI DADI THI"}, {0, 54, "BAS EK HI SAWAAL..."}, {0, 54, "\"BETA, TIME KYA HUA?\""}, {0, 54, "LOG DARKAR BHAAG JAATE"}, {0, 54, "EK RAAT RAJU RUK GAYA"}, {0, 54, "\"DADI, 12 BAJE HAIN\""},
    {0, 54, "DADI KI PURANI GHADI"}, {0, 52, "50 SAAL SE BAND THI!"}, {0, 54, "GHADI APNE AAP CHAL PADI!"}, {0, 54, "\"AB MERA TIME HO GAYA\""}, {0, 54, "RAJU NE PALAK JHAPKAAYI..."}, {0, 54, "SIRF GHADI PADI THI!"}, {0, 54, "RUKTE YA BHAAGTE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "TIME KYA HUA?"}, {0, 40, "12 BAJE HAIN"}, {0, 40, "50 SAAL SE BAND"}, {0, 60, "TIK"}, {0, 40, "MERA TIME HO GAYA"}};
constexpr double GRAN = PH[0][1], ASKT = PH[1][2], TELL = PH[3][2], STOP = PH[4][2], RUNS = PH[5][0] + 0.9, TIKS = PH[5][1], MINE = PH[6][2], BLINK = PH[7][0] + 0.8, GONE = PH[7][1], CMT = PH[8][3];
constexpr CapE CAPS[] = {{0, K0}, {GRAN, K1}, {SC[1], K2}, {ASKT, K3}, {SC[2], K4}, {SC[3], K5}, {TELL, K6}, {SC[4], K7}, {STOP, K8}, {SC[5], K9}, {MINE, K10}, {SC[7], K11}, {GONE, K12}, {SC[8], K13}, {CMT, K14}};
constexpr CueE CUES[] = {{0.2, OWL, 1}, {GRAN + 1.2, WHISPER, 0.8}, {ASKT, CHIME, 0.7}, {SC[2] + 0.2, STEP, 1.4}, {SC[2] + 0.45, STEP, 1.4}, {SC[2] + 0.7, STEP, 1.4}, {SC[2] + 0.95, STEP, 1.4}, {SC[2] + 1.2, STEP, 1.4}, {SC[2] + 1.45, STEP, 1.2}, {SC[2] + 1.7, STEP, 1},
    {SC[3] + 1.8, BEAT, 0.9}, {TELL - 0.3, BEAT, 1}, {STOP + 1.4, THUNDER, 0.7}, {RUNS, SHIMMER, 1}, {RUNS + 0.5, TICK, 1}, {RUNS + 1.0, TICK, 1}, {TIKS, TICK, 1.3}, {TIKS + 0.5, TICK, 1.3}, {TIKS + 1.0, TICK, 1.3}, {SC[6] + 0.3, TICK, 0.7}, {SC[6] + 1.3, TICK, 0.7}, {MINE + 0.3, SHIMMER, 1.2}, {MINE, CHIME, 0.9},
    {BLINK + 0.25, STING, 0.8}, {SC[8] + 0.3, TICK, 1}, {SC[8] + 0.8, TICK, 1}, {SC[8] + 1.3, TICK, 1}, {SC[8] + 1.8, TICK, 1}, {SC[8] + 2.3, TICK, 1}, {SC[8] + 2.8, TICK, 1}, {CMT + 1.1, GIGGLE, 0.7}};
}
