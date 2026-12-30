#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outn4"; constexpr int KEY = -1;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, T_3, T_Q, T_DEKH, T_UTHO, T_KJ, T_KJ2, T_SETH, T_SHUK, KX0, NT };
constexpr TDef TX[] = {{0, 50, "RAAT KA DOODHWALA"}, {0, 54, "RAAT 3 BAJE, HAR GHAR..."}, {0, 54, "KOI DOODH RAKH JAATA THA"}, {0, 54, "NA NAAM, NA PAISA!"}, {0, 54, "BAS EK BOTTLE DOODH"}, {0, 52, "\"AAJ MAIN DEKHKAR RAHUNGI\""}, {0, 54, "RAAT KO KHIDKI SE..."}, {0, 54, "EK PARCHHAI AA RAHI THI!"}, {0, 54, "USNE BOTTLE RAKHI..."}, {0, 54, "AUR GAAYAB HO GAYI!"},
    {0, 54, "DONO USKE PEECHE GAYE"}, {0, 54, "WO KANJOOS SETH THA!"}, {0, 54, "SAB USE KANJOOS KEHTE THE"}, {0, 54, "WO SABKI MADAD KARTA THA"}, {0, 52, "SETH KE LIYE EK TOHFA"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 40, "3:00 AM"}, {0, 80, "?"}, {0, 40, "AAJ DEKHKAR RAHUNGI!"}, {0, 42, "DADAJI, UTHO!"}, {0, 42, "KANJOOS!"}, {0, 42, "MAHA KANJOOS!"}, {0, 38, "SETH JI"}, {0, 46, "SHUKRIYA!"}, {0, 52, "MEERA NE DADAJI KO JAGAYA"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double KEEP = PS[0][1] - 0.2, BOT = PS[1][1], DEKH = PS[2][1], SHD = PS[3][1] - 0.2, GO = PS[4][1], FOLL = PS[5][1] - 0.1, KJ = PS[6][1] - 0.1, HELP = PS[6][2] - 0.1, ASK = PS[7][1];
constexpr CapE CAPS[] = {{0, K0}, {KEEP, K1}, {SC[1], K2}, {BOT, K3}, {SC[2], K4}, {SC[3], K5}, {SHD, K6}, {SC[4], K7}, {GO, K8}, {SC[5], KX0}, {FOLL, K9}, {SC[6], K10}, {KJ, K11}, {HELP, K12}, {SC[7], K13}, {PS[7][2], K14}};
constexpr CueE CUES[] = {{0.3, OWL, 0.9}, {KEEP + 0.7, DING, 0.35}, {SC[1] + 0.3, CHIME, 0.6}, {BOT + 0.2, WHISPER, 0.7}, {DEKH, BEAT, 0.9}, {SC[3] + 0.2, CREAK, 0.6}, {SHD, STING, 0.5}, {SHD + 0.6, STEP, 1.3}, {SHD + 1.2, STEP, 1.3}, {SHD + 1.8, STEP, 1.3}, {SC[4] + 0.9, DING, 0.35}, {GO, WHISPER, 0.8}, {GO + 0.8, BEAT, 1.1}, {FOLL + 0.3, STEP, 1.2}, {FOLL + 0.8, STEP, 1.2}, {FOLL + 1.3, STEP, 1.2}, {SC[6] + 0.4, STING, 0.6}, {HELP, SHIMMER, 1.2}, {SC[7] + 1, CREAK, 0.4}, {SC[7] + 1.8, SHIMMER, 1}, {PS[7][2], PING, 0.8}};
}
