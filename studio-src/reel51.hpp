// s51 "Chamgaadar ulta kyun latakta hai?" - story: Chamku ki neend. Text, banners, captions, cards (times from timeline51.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out51"; constexpr int KEY = -2;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18, K19, K20, K21,
       C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_DHAD, T_ULTE, T_THIN, T_WT, T_ZERO, T_1, T_2, T_3, T_Z, T_LOCK, T_HARD, NT };
constexpr TDef TX[NT] = {
    {0, 36, "CHAMKU KI NEEND"}, {0, 36, "PHIR KOSHISH"}, {0, 36, "MUMMY SE SAWAAL"}, {0, 36, "PATLE PAIR"}, {0, 36, "PANJON KA JAADU"}, {0, 36, "UDNE KA TAREEKA"}, {0, 36, "PEHLI ULTI NEEND"}, {0, 36, "SEEDHA YA ULTA?"},
    {0, 52, "CHHOTA CHAMGAADAR CHAMKU"}, {0, 52, "SEEDHA SONA CHAAHTA THA"}, {0, 54, "DAAL PAR BAITHA..."}, {0, 54, "DHADAAM!"}, {0, 54, "PHIR KOSHISH KI..."}, {0, 54, "PHIR GIR GAYA!"}, {0, 54, "CHIDIYA HANSI..."}, {0, 52, "TUM TOH ULTE SOTE HO NA?"},
    {0, 54, "MUMMY SE POOCHHA..."}, {0, 52, "HUM ULTE KYUN LATAKTE HAIN?"}, {0, 52, "PAIR PATLE AUR HALKE"}, {0, 54, "KHADE REHNA MUSHKIL"}, {0, 54, "JAB HUM LATAKTE HAIN..."}, {0, 50, "WAZAN SE PANJE KHUD BAND!"}, {0, 54, "TAAKAT NAHI LAGTI!"},
    {0, 54, "JAB UDNA HO..."}, {0, 50, "CHHODO, GIRO, PANKH KHOLO!"}, {0, 54, "PEHLI BAAR ULTA LATKA"}, {0, 54, "SABSE MEETHI NEEND!"}, {0, 50, "CHIDIYA SEEDHI, CHAMKU ULTA"}, {0, 54, "AAP KAISE SOTE HO?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "PAIR"}, {0, 34, "PATLE, HALKE"}, {0, 40, "PANJE"}, {0, 34, "APNE AAP BAND"},
    {0, 38, "SEEDHE"}, {0, 38, "KARWAT LEKAR"}, {0, 38, "ULTE!"},
    {0, 120, "?"}, {0, 84, "DHADAAM!"}, {0, 38, "ULTE SOTE HO NA?"}, {0, 34, "PATLE PAIR"}, {0, 36, "WAZAN"}, {0, 42, "TAAKAT: ZERO!"}, {0, 40, "1. PANJE CHHODO"}, {0, 40, "2. NEECHE GIRO"}, {0, 40, "3. PANKH KHOLO!"}, {0, 54, "Z"}, {0, 36, "PANJE BAND!"}, {0, 40, "MUSHKIL!"},
};
constexpr double LIKE = PH[0][1], SIT = PH[0][3], FALL = 6.81, AGAIN = PH[1][1], LAUGH = PH[1][2], ASKB = PH[1][3], WHY = PH[2][1], THIN = PH[3][1], HARD = PH[3][2], LOCK = PH[4][1], ZERO = PH[4][2];
constexpr double LET = PH[5][1], DROP = PH[5][2], OPEN = PH[5][3], SLEEP = PH[6][1], HOWU = PH[7][2], CMT = PH[7][4];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {LIKE, K1}, {SIT, K2}, {FALL, K3}, {SC[1], K4}, {AGAIN, K5}, {LAUGH, K6}, {ASKB, K7}, {SC[2], K8}, {WHY, K9}, {SC[3], K10}, {HARD, K11}, {SC[4], K12}, {LOCK, K13}, {ZERO, K14},
                         {SC[5], K15}, {LET, K16}, {SC[6], K17}, {SLEEP, K18}, {SC[7], K19}, {HOWU, K20}, {CMT, K21}};
constexpr CardE CARDS[] = {{3, 2, C3a, C3b, 0, THIN + 0.4}, {4, 2, C4a, C4b, 1, LOCK + 0.9}};
constexpr PillE PILLS[] = {{7, 3, P1, HOWU + 1.3, 0.45}};
constexpr double EXTRA_POPS[] = {FALL + 0.1, FALL + 0.35, AGAIN + 0.75, ASKB, WHY, HARD, LOCK + 1.1, ZERO, LET + 0.2, DROP, OPEN + 0.1};
constexpr double RUMBLES[] = {0};
}
