// s28 "Patang kaise udti hai? Makar Sankranti special" - text, banners, captions, cards (times from timeline28.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out28"; constexpr int KEY = 7;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10,
       C0a, C0b, C1a, C1b, C2a, C2b, C2c, C2d, C3a, C3b, C4a, C4b, QM, T_WIND, T_PULL, T_PUSH, T_KAI, NT };
constexpr TDef TX[NT] = {
    {0, 36, "PATANG KA RAAZ"}, {0, 36, "MAKAR SANKRANTI!"}, {0, 36, "TIRCHHI PATANG"}, {0, 36, "DHAAGE KA KAAM"},
    {0, 36, "DONO MILKAR"}, {0, 36, "HAPPY SANKRANTI!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "PATANG KAISE UDTI HAI?"}, {0, 52, "AAJ MAKAR SANKRANTI HAI!"},
    {0, 50, "AASMAAN RANG-BIRANGI PATANGON SE"}, {0, 52, "PATANG THODI TIRCHHI RAHTI"}, {0, 52, "HAWA NEECHE SE UPAR DHAKELE"},
    {0, 52, "DHAAGA PATANG KO PAKDE RAKHE"}, {0, 52, "DHAKKA + KHINCHAAV = UDAAN!"},
    {0, 52, "SANKRANTI KI SHUBHKAAMNAAYEIN!"}, {0, 52, "AAPKI PATANG KA RANG?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KAISE UDTI?"}, {0, 40, "14 JANUARY"}, {0, 34, "PATANG KA TYOHAAR"},
    {0, 40, "TIRCHHI"}, {0, 34, "PATANG"}, {0, 40, "HAWA"}, {0, 34, "NEECHE SE DHAKKA"},
    {0, 40, "DHAAGA"}, {0, 34, "KHEENCHKAR RAKHE"}, {0, 40, "DHAKKA + KHINCHAAV"}, {0, 34, "= UNCHI UDAAN!"},
    {0, 120, "?"}, {0, 34, "HAWA"}, {0, 34, "KHINCHAAV"}, {0, 34, "DHAKKA"}, {0, 60, "KAI PO CHE!"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][1], K3}, {SC[2], K4}, {PH[2][2], K5}, {SC[3], K6},
                         {SC[4], K7}, {SC[5], K8}, {PH[5][1], K9}, {PH[5][2], K10}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 1, V[1] + 0.4}, {2, 0, C2a, C2b, 0, V[2] + 0.4},
                           {2, 1, C2c, C2d, 1, PH[2][2]}, {3, 2, C3a, C3b, 0, V[3] + 0.4}, {4, 2, C4a, C4b, 1, PH[4][1]}};
constexpr PillE PILLS[] = {{-1, 0, 0, 0, 0}};
constexpr double EXTRA_POPS[] = {0};
constexpr double RUMBLES[] = {0};
}
