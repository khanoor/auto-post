// s49 "Din aur raat kaise hote hain?" - story: Riya aur Mama. Text, banners, captions, cards (times from timeline49.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out49"; constexpr int KEY = 1;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18, K19,
       C4a, C4b, C4c, C4d, C6a, C6b, P1, P2,
       QM, T_IND, T_USA, T_MERA, T_SUN, T_EARTH, T_DAY, T_NIGHT, T_SPIN, T_STILL, T_GM, T_24, T_TOUR, NT };
constexpr TDef TX[NT] = {
    {0, 36, "SUBAH KA VIDEO CALL"}, {0, 36, "MAMA KA JAWAAB"}, {0, 36, "RIYA KI SOCH"}, {0, 36, "GEND AUR TORCH"}, {0, 36, "ROSHNI KA KHEL"}, {0, 36, "GEND GHOOMI!"}, {0, 36, "ASLI RAAZ"}, {0, 36, "GOOD MORNING MAMA!"},
    {0, 54, "SUBAH KE AATH BAJE..."}, {0, 52, "AMERICA MEIN MAMA KO CALL"}, {0, 54, "PAR WAHAN TOH RAAT THI!"}, {0, 52, "MAMA, SURAJ KAHAN GAYA?"},
    {0, 54, "MAMA HANSNE LAGE..."}, {0, 52, "MERA SURAJ TUMHARE PAAS HAI!"}, {0, 52, "KYA SURAJ GHOOMNE JAATA HAI?"},
    {0, 52, "EK GEND AUR EK TORCH LAAO"}, {0, 54, "TORCH HAI SURAJ"}, {0, 54, "GEND HAI HAMARI DHARTI"},
    {0, 52, "GEND PAR ROSHNI DAALI"}, {0, 52, "IDHAR UJAALA, UDHAR ANDHERA"}, {0, 54, "PHIR GEND GHUMAAYI!"}, {0, 52, "BHARAT ANDHERE MEIN GAYA"}, {0, 52, "AMERICA MEIN SUBAH HO GAYI!"},
    {0, 54, "SURAJ NAHI, DHARTI GHOOMTI HAI"}, {0, 52, "EK CHAKKAR = 24 GHANTE"}, {0, 52, "AAPKE YAHAN DIN YA RAAT?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 52, "RAAT KO RIYA KA CALL"},
    {0, 40, "SURAJ KI TARAF"}, {0, 34, "DIN"}, {0, 40, "DOOSRI TARAF"}, {0, 34, "RAAT"}, {0, 40, "EK CHAKKAR"}, {0, 34, "LAGBHAG 24 GHANTE"},
    {0, 38, "DIN"}, {0, 38, "RAAT"},
    {0, 120, "?"}, {0, 34, "BHARAT"}, {0, 34, "AMERICA"}, {0, 36, "WOH TOH TUMHARE PAAS HAI!"}, {0, 36, "SURAJ"}, {0, 36, "DHARTI"}, {0, 36, "DIN"}, {0, 36, "RAAT"}, {0, 34, "DHARTI GHOOMTI HAI"}, {0, 34, "SURAJ WAHIN HAI"}, {0, 40, "GOOD MORNING!"}, {0, 46, "24"}, {0, 34, "CHALO AMERICA!"},
};
constexpr double CALL = PH[0][1], RAATH = PH[0][2], KAHAN = PH[0][3], MERA = PH[1][1], TOUR = PH[2][1], BALL = V[3] + 1.0, TORCH = PH[3][1], ISSUN = PH[3][2], ISEARTH = PH[3][3];
constexpr double SHINE = V[4] + 1.0, UJ = PH[4][1], AN = PH[4][3], GHUM = V[5] + 0.3, INDN = PH[5][1], USAD = PH[5][2], ONE = PH[6][1], GM = PH[7][1], NOW = PH[7][2], DINR = PH[7][3], CMT = PH[7][4];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {CALL, K1}, {RAATH, K2}, {KAHAN, K3}, {SC[1], K4}, {MERA, K5}, {SC[2], K6}, {SC[3], K7}, {ISSUN, K8}, {ISEARTH, K9}, {SC[4], K10}, {UJ, K11},
                         {SC[5], K12}, {INDN, K13}, {USAD, K14}, {SC[6], K15}, {ONE, K16}, {SC[7], K19}, {NOW, K17}, {CMT, K18}};
constexpr CardE CARDS[] = {{4, 0, C4a, C4b, 1, UJ}, {4, 1, C4c, C4d, 0, AN}, {6, 2, C6a, C6b, 1, ONE}};
constexpr PillE PILLS[] = {{7, 2, P1, DINR, 0.6}};
constexpr double EXTRA_POPS[] = {RAATH, KAHAN + 0.5, MERA, BALL, TORCH, ISSUN, ISEARTH, SHINE, GM};
constexpr double RUMBLES[] = {0};
}
