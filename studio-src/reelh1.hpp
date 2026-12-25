// h1 "Aakhri Ghar Ka Darwaza" - text, captions, sound cues (times from timelineh1.hpp)
#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outh1"; constexpr int KEY = 0;
enum { TITLE, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, T_NO, T_100, NT };
constexpr TDef TX[NT] = {{0, 50, "AAKHRI GHAR KA DARWAZA"},
    {0, 54, "EK GAON MEIN EK GHAR THA..."}, {0, 50, "HAR RAAT THEEK 12 BAJE"}, {0, 50, "DARWAZA APNE AAP KHULTA THA"},
    {0, 54, "GAON WAALE KEHTE THE"}, {0, 52, "\"ANDAR KABHI MAT JAANA!\""}, {0, 54, "EK RAAT, MEERA WAHAN GAYI"}, {0, 54, "GHADI MEIN 12 BAJE..."},
    {0, 50, "AUR DARWAZA KHUL GAYA!"}, {0, 54, "ANDAR KOI NAHI THA"}, {0, 52, "BAS EK PURANI TASVEER"}, {0, 52, "MEERA NE LALTEN UTHAYI..."},
    {0, 52, "TASVEER MEIN WO KHUD THI!"}, {0, 52, "\"SAU SAAL PEHLE\""}, {0, 54, "DARWAZA BAND HO GAYA!"}, {0, 54, "AAP US GHAR MEIN JAATE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "MAT JAANA!"}, {0, 30, "100 SAAL PEHLE"}};
constexpr double OPEN = PH[0][2] + 1.2, WARN = PH[1][1], BELL = V[3] + 0.5, OPEN2 = PH[3][1], PIC = PH[4][1], ME = PH[5][1], SHUT = PH[6][2], SLAMT = PH[6][3] + 0.75;
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {OPEN - 0.2, K2}, {SC[1], K3}, {WARN, K4}, {SC[2], K5}, {SC[3], K6}, {OPEN2 + 0.7, K7}, {SC[4], K8}, {PIC, K9}, {SC[5], K10}, {ME, K11}, {SC[6], K12}, {SLAMT, K13}, {SC[7], K14}, {PH[7][2], K15}};
constexpr CueE CUES[] = {{0.2, OWL, 1}, {OPEN, CREAK, 1}, {WARN, THUNDER, 0.6}, {SC[2] + 0.4, STEP, 1}, {SC[2] + 1.2, STEP, 1}, {SC[2] + 2.0, STEP, 1}, {SC[2] + 2.8, STEP, 1}, {SC[2] + 3.6, STEP, 1},
    {BELL, CHIME, 1}, {BELL + 1.1, CHIME, 0.8}, {OPEN2 + 0.6, CREAK, 1.3}, {SC[4] + 1.5, WHISPER, 0.8}, {SC[5] + 0.2, BEAT, 0.8}, {SC[5] + 1.1, BEAT, 1}, {SC[5] + 1.9, BEAT, 1.1}, {ME + 1.0, STING, 0.7},
    {SC[6] + 0.8, WHISPER, 0.7}, {SLAMT, SLAM, 0.5}, {SC[7] + 0.5, OWL, 0.8}, {SC[7] + 2.6, CREAK, 1}};
}
