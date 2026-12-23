// s19 "Aasmaan neela kyun hai?" - text, banners, captions, cards (times from timeline19.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out19"; constexpr int KEY = 0;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10,
       C0a, C0b, C2a, C2b, C2c, C2d, C3a, C3b, C3c, C3d, C4a, C4b, C4c, C4d, C5a, C5b,
       PV, PI_, PB, PG, PY, PO, PR, QM, T_AIR, T_LONG, NT };
constexpr TDef TX[NT] = {
    {0, 36, "AASMAAN KA RANG"}, {0, 36, "SAFED ROSHNI = 7 RANG"}, {0, 36, "HAWA SE TAKKAR"}, {0, 36, "NEELA SABSE ZYADA BIKHRE"},
    {0, 36, "SHAAM KA AASMAAN"}, {0, 36, "SUNSET LAAL KYUN?"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 54, "AASMAAN NEELA KYUN HAI?"}, {0, 54, "SAFED ROSHNI MEIN 7 RANG!"},
    {0, 52, "HAWA SE TAKRAAKAR RANG BIKHRE"}, {0, 54, "NEELA SABSE ZYADA BIKHRA!"}, {0, 54, "ISLIYE AASMAAN NEELA!"},
    {0, 54, "SHAAM KO LAMBA RAASTA"}, {0, 54, "LAAL-NARANGI BACHTE HAIN"}, {0, 54, "ISILIYE SUNSET LAAL!"},
    {0, 52, "AAPKO KAUN SA RANG PASAND?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "NEELA HI KYUN?"}, {0, 40, "HAWA KE KAN"}, {0, 34, "BAHUT CHHOTE"}, {0, 40, "ROSHNI"}, {0, 34, "BIKHAR GAYI"},
    {0, 40, "NEELA RANG"}, {0, 34, "SABSE ZYADA"}, {0, 40, "AASMAAN"}, {0, 34, "NEELA DIKHE"},
    {0, 40, "SHAAM"}, {0, 34, "LAMBA RAASTA"}, {0, 40, "LAAL + NARANGI"}, {0, 34, "BACH GAYE"}, {0, 40, "SUNSET"}, {0, 34, "LAAL-NARANGI!"},
    {0, 40, "V"}, {0, 40, "I"}, {0, 40, "B"}, {0, 40, "G"}, {0, 40, "Y"}, {0, 40, "O"}, {0, 40, "R"},
    {0, 120, "?"}, {0, 34, "HAWA"}, {0, 34, "LAMBA RAASTA"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {SC[2], K3}, {SC[3], K4}, {PH[3][1], K5},
                         {SC[4], K6}, {PH[4][2], K7}, {SC[5], K8}, {PH[5][1], K9}, {PH[5][2], K10}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {2, 0, C2a, C2b, 0, V[2] + 0.3}, {2, 1, C2c, C2d, 0, PH[2][1]},
                           {3, 0, C3a, C3b, 0, V[3] + 0.4}, {3, 1, C3c, C3d, 1, PH[3][1]}, {4, 0, C4a, C4b, 0, V[4] + 0.3},
                           {4, 1, C4c, C4d, 1, PH[4][2]}, {5, 2, C5a, C5b, 1, SC[5] + 0.2}};
constexpr PillE PILLS[] = {{1, 7, PV, V[1] + 0.9, 0.28}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
