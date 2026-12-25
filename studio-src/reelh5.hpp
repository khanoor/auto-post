// h5 "Aaine Wala Kamra" - text, captions, sound cues (times from timelineh5.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outh5"; constexpr int KEY = 1;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_NO, NT };
constexpr TDef TX[NT] = {{0, 50, "AAINE WALA KAMRA"},
    {0, 54, "EK PURANI HAVELI THI..."}, {0, 52, "AAINA KAPDE SE DHAKA THA"}, {0, 54, "NAANI KEHTI THIN..."}, {0, 52, "\"KAPDA KABHI MAT HATANA!\""}, {0, 52, "EK RAAT, RIYA ANDAR GAYI"}, {0, 54, "USNE KAPDA HATA DIYA"}, {0, 54, "AAINE MEIN BAS RIYA THI"},
    {0, 54, "RIYA NE HAATH HILAYA"}, {0, 54, "AAINE WALI NE BHI!"}, {0, 54, "RIYA WAAPAS MUDI..."}, {0, 52, "AAINE WALI RIYA NAHI MUDI!"}, {0, 54, "WO AB BHI DEKH RAHI THI"}, {0, 54, "AUR MUSKURA RAHI THI..."}, {0, 54, "AAJ RAAT AAINA DEKHOGE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "MAT HATANA!"}};
constexpr double MIR = PH[0][2] - 0.2, WARN = PH[1][2], PULL = PH[3][1], SEE = PH[3][2], WAVE = PH[4][1], WAVE2 = PH[4][2], TURN = V[5] + 1.1, STAY = PH[5][1], NOTT = PH[5][2], GRIN = PH[6][3], CMT = PH[7][2];
constexpr CapE CAPS[] = {{0, K0}, {MIR, K1}, {SC[1], K2}, {WARN, K3}, {SC[2], K4}, {SC[3], K5}, {SEE, K6}, {SC[4], K7}, {WAVE2, K8}, {SC[5], K9}, {STAY + 0.9, K10}, {SC[6], K11}, {GRIN, K12}, {SC[7], K13}, {CMT, K14}};
constexpr CueE CUES[] = {{0.3, OWL, 1}, {MIR, WHISPER, 0.8}, {WARN, THUNDER, 0.6}, {SC[2] + 0.2, CREAK, 1}, {SC[2] + 1.2, STEP, 1}, {SC[2] + 1.9, STEP, 1}, {SC[2] + 2.6, STEP, 1}, {SC[3] + 0.5, BEAT, 1}, {PULL, CLOTH, 1.4}, {PULL + 0.7, SHIMMER, 1}, {WAVE2, CHIME, 0.6}, {TURN + 0.4, STEP, 1}, {TURN + 1.0, STEP, 1},
    {NOTT + 0.4, STING, 1}, {SC[6] + 0.3, BEAT, 1}, {SC[6] + 1.1, BEAT, 1.1}, {SC[6] + 1.9, BEAT, 1.2}, {GRIN + 0.7, GIGGLE, 1.2}, {SC[7] + 0.4, WHISPER, 0.8}, {CMT + 0.5, SLAM, 0.5}};
}
