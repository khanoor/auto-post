// s40b: storytelling remake of s40 "26 January ka raaz" - text, banners, captions, cards (times from timeline40b.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out40b"; constexpr int KEY = 2;
enum { B0, B1, B2, B3, B4, B5, B6, B7, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11, K12, K13, K14, K15, K16, K17, K18, K19, K20,
       C2a, C2b, C3a, C3b, C4a, C4b, C6a, C6b, C6c, C6d, P1, P2, P3,
       QM, T_BOOK, T_AUG, T_15, T_JAN, T_26, T_Y47, T_Y48, T_Y49, T_NOV, T_DEC, T_JAN2, T_Q2, NT };
constexpr TDef TX[NT] = {
    {0, 36, "26 JANUARY KA RAAZ"}, {0, 36, "DADAJI KI KAHAANI"}, {0, 36, "SAAL 1930"}, {0, 36, "SAAL 1947"}, {0, 36, "SAMVIDHAAN KI TAIYAARI"}, {0, 36, "2 MAHINE KA INTEZAAR"}, {0, 36, "26 JAN 1950"}, {0, 36, "AAJ KI SUBAH"},
    {0, 52, "MEERA KA EK SAWAAL..."}, {0, 50, "AAZAADI TOH AUGUST MEIN MILI"}, {0, 54, "PHIR AAJ JHANDA KYUN?"},
    {0, 54, "DADAJI MUSKURAAYE..."}, {0, 50, "IS TAAREEKH KI EK KAHAANI HAI"},
    {0, 54, "SAAL 1930"}, {0, 54, "DESH GULAAM THA"}, {0, 52, "LAAKHON NE KASAM KHAAYI"}, {0, 50, "\"POORI AAZAADI LEKAR RAHENGE!\""},
    {0, 54, "17 SAAL BAAD..."}, {0, 54, "BHARAT AAZAAD HUA!"}, {0, 50, "PAR APNA SAMVIDHAAN BAAKI THA"},
    {0, 50, "DR. AMBEDKAR AUR UNKE SAATHI"}, {0, 52, "LAGBHAG 3 SAAL KI MEHNAT"}, {0, 50, "NOV 1949: SAMVIDHAAN TAIYAAR!"},
    {0, 52, "PHIR BHI 2 MAHINE INTEZAAR"}, {0, 54, "JAANTE HO KYUN?"},
    {0, 52, "SABKO WO KASAM YAAD THI!"}, {0, 54, "BHARAT BANA GANTANTRA!"},
    {0, 54, "MEERA KA SALAAM"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "26 JAN 1930"}, {0, 34, "AAZAADI KI KASAM"}, {0, 40, "15 AUG 1947"}, {0, 34, "AAZAADI MILI"}, {0, 40, "NOV 1949"}, {0, 34, "KITAAB TAIYAAR"},
    {0, 40, "26 JAN 1930"}, {0, 34, "KASAM"}, {0, 40, "26 JAN 1950"}, {0, 34, "GANTANTRA"},
    {0, 34, "1930 KASAM"}, {0, 34, "1949 TAIYAAR"}, {0, 34, "1950 GANTANTRA"},
    {0, 120, "?"}, {0, 26, "SAMVIDHAAN"}, {0, 34, "AUGUST"}, {0, 84, "15"}, {0, 34, "JANUARY"}, {0, 84, "26"},
    {0, 60, "1947"}, {0, 60, "1948"}, {0, 60, "1949"}, {0, 60, "NOV"}, {0, 60, "DEC"}, {0, 60, "JAN"}, {0, 190, "?"},
};
constexpr double AUG = PH[0][2], WHY = PH[0][3], TALE = PH[1][1], SLAVE = PH[2][1], OATH = PH[2][2], ROAR = PH[2][4];
constexpr double FREE = PH[3][1], NOBOOK = PH[3][2], THREE = PH[4][1], NOV = PH[4][2], READY = PH[4][3], WAITQ = PH[5][3];
constexpr double DATE = PH[6][1], REPUB = PH[6][3] + 1.4, LIKE = PH[7][1], CMT = PH[7][3];
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5, B6, B7};
constexpr CapE CAPS[] = {{0, K0}, {AUG, K1}, {WHY, K2}, {SC[1], K3}, {TALE, K4}, {SC[2], K5}, {SLAVE, K6}, {OATH, K7}, {ROAR, K8},
                         {SC[3], K9}, {FREE, K10}, {NOBOOK, K11}, {SC[4], K12}, {THREE, K13}, {NOV, K14}, {SC[5], K15}, {WAITQ, K16},
                         {SC[6], K17}, {REPUB, K18}, {SC[7], K19}, {CMT, K20}};
constexpr CardE CARDS[] = {{2, 2, C2a, C2b, 0, OATH + 0.2}, {3, 2, C3a, C3b, 1, FREE + 0.3}, {4, 2, C4a, C4b, 1, READY},
                           {6, 0, C6a, C6b, 0, V[6] + 0.4}, {6, 1, C6c, C6d, 1, DATE + 0.5}};
constexpr PillE PILLS[] = {{7, 3, P1, LIKE, 0.45}};
constexpr double EXTRA_POPS[] = {FREE, READY, REPUB, WAITQ};
constexpr double RUMBLES[] = {SLAVE};
}
