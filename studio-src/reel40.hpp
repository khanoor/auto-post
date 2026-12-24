// s40 "26 January ko Gantantra Diwas kyun?" - text, banners, captions, cards (times from timeline40.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr double at(int l, int k, double fb) { return PH[l][k] < 90 ? PH[l][k] : fb; }
constexpr const char* OUT = "out40"; constexpr int KEY = 2;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10, K11,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C4a, C4b, P1, P2, P3,
       QM, T_BOOK, T_1947, T_RULES, T_IC1, T_IC2, T_IC3, T_Y47, T_Y48, T_Y49, T_3YRS, T_1950, T_REP, NT };
constexpr TDef TX[NT] = {
    {0, 36, "GANTANTRA DIWAS"}, {0, 36, "AAZAADI 1947"}, {0, 36, "SAMVIDHAAN"}, {0, 36, "DR. AMBEDKAR KI TEAM"}, {0, 36, "26 JAN 1950"}, {0, 36, "PARADE!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 50, "26 JANUARY KYUN MANAATE?"}, {0, 54, "1947: BHARAT AAZAAD!"}, {0, 52, "PAR APNA SAMVIDHAAN NAHI"},
    {0, 52, "DESH KI SABSE BADI KITAAB"}, {0, 52, "DESH CHALAANE KE NIYAM"}, {0, 52, "LAGBHAG 3 SAAL KI MEHNAT"}, {0, 54, "26 JAN 1950: LAAGU!"},
    {0, 54, "BHARAT BANA GANTANTRA!"}, {0, 50, "KARTAVYA PATH PAR PARADE"}, {0, 50, "AAP KAISE MANAATE HO?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "26 JAN KYUN?"}, {0, 40, "15 AUG 1947"}, {0, 34, "AAZAADI MILI"}, {0, 40, "SAMVIDHAAN"}, {0, 34, "DESH KE NIYAM"},
    {0, 40, "DR. AMBEDKAR"}, {0, 34, "LAGBHAG 3 SAAL"}, {0, 40, "26 JAN 1950"}, {0, 34, "BHARAT GANTANTRA BANA"},
    {0, 40, "PARADE"}, {0, 40, "JHANDA"}, {0, 40, "MITHAAI"},
    {0, 120, "?"}, {0, 26, "SAMVIDHAAN"}, {0, 40, "AAZAAD!"}, {0, 30, "DESH KE NIYAM"}, {0, 44, "ADHIKAAR"}, {0, 44, "KARTAVYA"}, {0, 44, "NIYAM"},
    {0, 60, "1947"}, {0, 60, "1948"}, {0, 60, "1949"}, {0, 32, "LAGBHAG 3 SAAL"}, {0, 60, "1950"}, {0, 36, "GANTANTRA!"},
};
constexpr double NOBOOK = at(1, 2, V[1] + 3.5), RULES = at(2, 1, V[2] + 2.4), THREE = at(3, 1, V[3] + 2.0), REPUB = at(4, 2, V[4] + 3.0);
constexpr double QQ = at(5, 2, V[5] + 4.0), CMT = at(5, 3, QQ + 2.0);
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {NOBOOK, K3}, {SC[2], K4}, {RULES, K5}, {SC[3], K6},
                         {SC[4], K7}, {REPUB, K8}, {SC[5], K9}, {QQ, K10}, {CMT, K11}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.6}, {2, 2, C2a, C2b, 0, V[2] + 0.5},
                           {3, 2, C3a, C3b, 0, THREE}, {4, 2, C4a, C4b, 1, REPUB}};
constexpr PillE PILLS[] = {{5, 3, P1, QQ + 0.3, 0.5}};
constexpr double EXTRA_POPS[] = {REPUB, V[4] + 0.6};
constexpr double RUMBLES[] = {0};
}
