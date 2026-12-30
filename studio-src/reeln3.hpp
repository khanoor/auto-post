#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outn3"; constexpr int KEY = 1;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_4, T_5, T_KAUN, T_P1, T_P2, T_P3, T_MADAD, T_MAA, NT };
constexpr TDef TX[] = {{0, 50, "PHOTO MEIN PAANCHVA"}, {0, 54, "4 DOSTON NE SELFIE LI"}, {0, 54, "PHOTO MEIN 5 LOG THE!"}, {0, 54, "\"YE PEECHE KAUN HAI?\""}, {0, 54, "UNHONE PEECHE DEKHA..."}, {0, 54, "WAHAN KOI NAHI THA!"}, {0, 54, "DOOSRI PHOTO LI..."}, {0, 54, "WO AUR PAAS THA!"}, {0, 54, "TEESRI PHOTO MEIN..."}, {0, 54, "THEEK UNKE PEECHE!"},
    {0, 54, "SABNE MUDKAR DEKHA..."}, {0, 54, "EK BACHCHA RO RAHA THA"}, {0, 54, "WO MELE MEIN KHO GAYA THA"}, {0, 54, "USE MADAD CHAHIYE THI"}, {0, 54, "WO MAA SE MIL GAYA!"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 40, "4 DOST"}, {0, 40, "5 LOG?!"}, {0, 42, "YE KAUN HAI?"}, {0, 36, "PHOTO 1"}, {0, 36, "PHOTO 2"}, {0, 36, "PHOTO 3"}, {0, 42, "MADAD KARO!"}, {0, 42, "MAA!"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double SNAP = PS[0][0] + 1.5, SHOW = PS[0][1] - 0.2, KAUN = PS[1][1], NONE = PS[2][1], SNAP2 = PS[3][0] + 0.7, NEAR = PS[3][1], SNAP3 = PS[4][0] + 0.2, BEH = PS[4][1], CRY = PS[5][1] - 0.1, FOL = PS[6][1] - 0.1, ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {SHOW, K1}, {SC[1], K2}, {SC[2], K3}, {NONE, K4}, {SC[3], K5}, {NEAR, K6}, {SC[4], K7}, {BEH, K8}, {SC[5], K9}, {CRY, K10}, {SC[6], K11}, {FOL, K12}, {SC[7], K13}, {PS[7][2], K14}};
constexpr CueE CUES[] = {{SNAP, LOCK, 0.9}, {SHOW + 1.0, STING, 0.7}, {KAUN, BEAT, 1}, {KAUN + 0.8, BEAT, 1}, {SC[2] + 0.5, CLOTH, 1}, {NONE, WHISPER, 0.9}, {SNAP2, LOCK, 0.9}, {NEAR + 0.2, STING, 0.7}, {NEAR + 1, BEAT, 1.1}, {SNAP3, LOCK, 0.9}, {BEH, STING, 0.8}, {BEH + 0.8, BEAT, 1.2}, {BEH + 1.5, BEAT, 1.2}, {SC[5] + 0.6, CLOTH, 1}, {CRY + 0.2, WHINE, 0.7}, {SC[6] + 0.3, CHIME, 0.4}, {SC[7] + 0.4, SHIMMER, 1.2}, {PS[7][2], PING, 0.8}};
}
