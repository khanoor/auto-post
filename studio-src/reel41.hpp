// s41 "Hum chheenkte kyun hain?" - text, banners, captions, cards (times from timeline41.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr double at(int l, int k, double fb) { return PH[l][k] < 90 ? PH[l][k] : fb; }
constexpr const char* OUT = "out41"; constexpr int KEY = 0;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_DUST, T_POLL, T_PEP, T_HAIR, T_BRAIN, T_OUT, T_ACHOO, T_ELBOW, NT };
constexpr TDef TX[NT] = {
    {0, 36, "CHHEENK KA RAAZ"}, {0, 36, "NAAK MEIN GHUSPAITH"}, {0, 36, "KHABAR DIMAAG TAK"}, {0, 36, "TAIYAARI"}, {0, 36, "AAKCHHOO!"}, {0, 36, "SAAVDHAANI"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "HUM CHHEENKTE KYUN HAIN?"}, {0, 52, "DHOOL, PARAAG, MIRCH..."}, {0, 52, "NANHE BAAL NE PAKDA"},
    {0, 52, "DIMAAG KO KHABAR!"}, {0, 52, "DIMAAG: BAHAR NIKAALO!"}, {0, 54, "FEFDE BHARE HAWA"}, {0, 54, "AAKCHHOO!"},
    {0, 52, "DHOOL BAHAR, NAAK SAAF!"}, {0, 50, "KOHNI SE MUNH DHAKO!"}, {0, 50, "AAPKO KISSE CHHEENK AATI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "CHHEENK KYUN?"}, {0, 40, "GHUSPAITHIYE"}, {0, 34, "DHOOL, PARAAG, MIRCH"}, {0, 40, "NASEIN"}, {0, 34, "DIMAAG KO SIGNAL"},
    {0, 40, "FEFDE"}, {0, 34, "HAWA BHARI"}, {0, 40, "RAFTAAR"}, {0, 34, "BAHUT TEZ HAWA"},
    {0, 40, "DHOOL"}, {0, 40, "MIRCH"}, {0, 40, "PHOOL"},
    {0, 120, "?"}, {0, 32, "DHOOL"}, {0, 32, "PARAAG"}, {0, 32, "KAALI MIRCH"}, {0, 30, "NANHE BAAL"}, {0, 30, "DIMAAG"}, {0, 40, "BAHAR NIKAALO!"},
    {0, 110, "AAKCHHOO!"}, {0, 30, "KOHNI SE DHAKO"},
};
constexpr double HAIRS = at(2, 1, V[2] + 2.6), LUNGS = at(3, 2, V[3] + 2.4), ACHOO = at(4, 1, V[4] + 0.9), QQ = at(5, 2, V[5] + 4.0), CMT = at(5, 3, QQ + 2.0);
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {HAIRS, K4}, {SC[3], K5}, {LUNGS, K6},
                         {SC[4], K7}, {ACHOO + 1.2, K8}, {SC[5], K9}, {QQ, K10}, {CMT, K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.6}, {2, 2, C2a, C2b, 0, HAIRS},
                           {3, 2, C3a, C3b, 1, LUNGS}, {4, 2, C4a, C4b, 0, ACHOO + 0.8}};
constexpr PillE PILLS[] = {{5, 3, P1, QQ + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {ACHOO};
constexpr double RUMBLES[] = {0};
}
