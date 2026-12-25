// s48 "Saanp jeebh kyun nikaalta hai?" - story: Sarpu aur Chinki. Text, banners, captions, cards (times from timeline48.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out48"; constexpr int KEY = 2;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18,
       C4a, C4b, C5a, C5b, P1, P2, P3,
       QM, T_RUDE, T_EAT, T_WHY, T_SMELL, T_PART, T_ORGAN, T_LESS, T_MORE, T_WAY, T_RUN, T_SAFE, T_HERO, T_NO, NT };
constexpr TDef TX[NT] = {
    {0, 36, "JUNGLE KA JHAGDA"}, {0, 36, "SABKI SHIKAAYAT"}, {0, 36, "CHINKI KA SAWAAL"}, {0, 36, "SARPU KA RAAZ"}, {0, 36, "JEEBH KA KAMAAL"}, {0, 36, "DO SIRE KYUN?"}, {0, 36, "KHATRA!"}, {0, 36, "SABKA HERO"},
    {0, 54, "SAB SARPU SE NAARAAZ!"}, {0, 52, "WOH JEEBH DIKHAATA HAI!"}, {0, 54, "KYA WOH CHIDHA RAHA HAI?"},
    {0, 54, "BANDAR: BADTAMEEZ!"}, {0, 54, "MENDHAK: KHA NA JAAYE!"}, {0, 52, "NANHI CHINKI NE POOCHA..."}, {0, 52, "JEEBH KYUN NIKAALTE HO?"},
    {0, 54, "MAIN CHIDHA NAHI RAHA"}, {0, 54, "MAIN TOH SOONGH RAHA HOON!"}, {0, 52, "HAWA SE GANDH KE KAN PAKDE"}, {0, 52, "MUNH MEIN KHAAS ANG"},
    {0, 54, "JEEBH KE DO SIRE KYUN?"}, {0, 52, "GANDH ZYAADA = SAHI RAASTA"}, {0, 54, "SARPU NE SOONGHA..."}, {0, 54, "DHUAAN! BHAAGO!"}, {0, 54, "SAB BACH GAYE!"},
    {0, 54, "SARPU BANA HERO!"}, {0, 52, "SAANP SE DARR LAGTA HAI?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "KHAAS ANG"}, {0, 34, "GANDH PEHCHAANE"}, {0, 40, "DO SIRE"}, {0, 34, "BATAAYEIN DISHA"},
    {0, 38, "HAAN!"}, {0, 38, "THODA SA"}, {0, 38, "BILKUL NAHI"},
    {0, 120, "?"}, {0, 38, "KITNA BADTAMEEZ!"}, {0, 38, "MUJHE KHA NA JAAYE!"}, {0, 38, "JEEBH KYUN?"}, {0, 40, "SOONGH RAHA HOON!"}, {0, 32, "GANDH KE KAN"}, {0, 32, "KHAAS ANG"}, {0, 32, "KAM GANDH"}, {0, 32, "ZYAADA GANDH"}, {0, 36, "IDHAR!"},
    {0, 60, "BHAAGO!"}, {0, 40, "BACH GAYE!"}, {0, 38, "HERO!"}, {0, 38, "CHIDHA NAHI RAHA"},
};
constexpr double TONG = PH[0][1], REALLY = PH[0][2], RUDE = PH[1][1], FROG = PH[1][2], EAT = PH[1][3], ASKS = PH[2][1], NOTT = PH[3][1], SMELL = PH[3][2];
constexpr double CATCH = PH[4][1], INSIDE = PH[4][2], KNOW = PH[4][3], SIDE = PH[5][1], WAY = PH[5][2], SHOUT = PH[6][1], SMOKE = PH[6][2], SAFE = PH[6][3], FEAR = PH[7][1], CMT = PH[7][2];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {TONG, K1}, {REALLY, K2}, {SC[1], K3}, {FROG, K4}, {SC[2], K5}, {ASKS, K6}, {SC[3], K7}, {SMELL, K8}, {SC[4], K9}, {INSIDE, K10},
                         {SC[5], K11}, {SIDE, K12}, {SC[6], K13}, {SHOUT, K14}, {SAFE, K15}, {SC[7], K16}, {FEAR, K17}, {CMT, K18}};
constexpr CardE CARDS[] = {{4, 2, C4a, C4b, 1, INSIDE + 0.2}, {5, 2, C5a, C5b, 1, SIDE}};
constexpr PillE PILLS[] = {{7, 3, P1, FEAR + 0.3, 0.4}};
constexpr double EXTRA_POPS[] = {REALLY, RUDE, EAT, ASKS, SMELL, KNOW, WAY, SHOUT};
constexpr double RUMBLES[] = {SMOKE - 0.8};
}
