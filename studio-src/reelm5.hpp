// m5 "Band Ghadi Ka Raaz" - text, captions, sound cues (times from timelinem5.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outm5"; constexpr int KEY = -1;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, T_510, T_KYU, T_TAG1, T_TAG2, T_L1, T_L2, T_L3, T_L4, NT };
constexpr TDef TX[] = {{0, 50, "BAND GHADI KA RAAZ"},
    {0, 52, "GHADI 5:10 PAR RUK JAATI THI"}, {0, 54, "KOI NAHI JAANTA THA KYUN"}, {0, 54, "DADAJI BAS MUSKURA DIYE"}, {0, 54, "MEERA NE GHADI KHOLI..."}, {0, 54, "ANDAR EK CHAABI THI!"}, {0, 54, "\"SEEDHIYON KE NEECHE\""}, {0, 54, "EK PURANA SANDOOK..."}, {0, 54, "SANDOOK KHUL GAYA!"}, {0, 52, "CHHOTI GHADI AUR EK CHITTHI"},
    {0, 52, "\"TUM 5:10 PAR PAIDA HUI THI\""}, {0, 52, "MERA WAQT WAHIN RUK GAYA"}, {0, 52, "AAPKA KHAAS WAQT KAUN SA?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 60, "5:10"}, {0, 44, "YE KYUN RUKTI HAI?"}, {0, 40, "SEEDHIYON"}, {0, 40, "KE NEECHE"}, {0, 48, "PYARI MEERA,"}, {0, 48, "TUM 5:10 PAR"}, {0, 48, "PAIDA HUI THI"}, {0, 38, "- TUMHARE DADAJI"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double KYUN = PS[0][1] - 0.1, SMILE = PS[1][1] + 0.5, OPEN = PS[2][0] + 1.1, KEYT = PS[2][1] - 0.1, TAG = PS[3][1], TURN = PS[4][1] + 0.7, LID = PS[5][0] + 0.4, INSIDE = PS[5][1], BORN = PS[6][1] + 0.9, HUG = PS[7][0] + 0.6, ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {KYUN, K1}, {SMILE, K2}, {SC[2], K3}, {KEYT, K4}, {TAG, K5}, {SC[4], K6}, {SC[5], K7}, {INSIDE, K8}, {BORN - 0.8, K9}, {SC[7], K10}, {ASK, K11}, {ASK + 2.5, K12}};
constexpr CueE CUES[] = {{0.5, TICK, 1.3}, {1.0, TICK, 1.3}, {1.5, TICK, 1.3}, {2.0, TICK, 1.2}, {2.7, CHIME, 0.9}, {KYUN + 0.4, WHISPER, 0.7}, {SMILE, SHIMMER, 0.5}, {OPEN, CREAK, 0.8}, {KEYT + 0.4, SHIMMER, 1}, {TAG, PING, 0.8}, {TAG + 0.4, BEAT, 0.9}, {SC[4] + 0.3, STEP, 1.2}, {SC[4] + 0.8, STEP, 1.2}, {SC[4] + 1.6, BEAT, 1}, {TURN, LOCK, 1.2},
    {LID, CREAK, 0.8}, {LID + 0.6, SHIMMER, 1.2}, {BORN, SHIMMER, 1.1}, {HUG, CHIME, 0.4}, {HUG + 0.8, TICK, 1.2}, {HUG + 1.3, TICK, 1.2}, {HUG + 1.8, TICK, 1.2}, {HUG + 2.3, TICK, 1.1}, {HUG + 2.8, TICK, 1.1}, {HUG + 3.3, TICK, 1}, {HUG + 3.8, TICK, 1}};
}
