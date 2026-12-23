// s27 "Hawaai jahaaz kaise udta hai?" - text, banners, captions, cards (times from timeline27.hpp)
#pragma once
#include "flatdefs.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "out27"; constexpr int KEY = 2;
enum { B0, B1, B2, B3, B4, B5, K0, K1, K2, K3, K4, K5, K6, K7, K8, K9, K10,
       C0a, C0b, C1a, C1b, C2a, C2b, C3a, C3b, C3c, C3d, C4a, C4b, QM, T_LIFT, T_DOWN, T_UP, T_FLAT, T_KMH, NT };
constexpr TDef TX[NT] = {
    {0, 36, "UDAAN KA RAAZ"}, {0, 36, "PANKH KA AAKAAR"}, {0, 36, "HAWA KA BAHAAV"}, {0, 36, "LIFT!"},
    {0, 36, "TAKE-OFF SPEED"}, {0, 36, "BON VOYAGE!"},
    {0, 54, "KYA AAP JAANTE HAIN?"}, {0, 52, "ITNA BHAARI, PHIR BHI UDTA?"}, {0, 52, "RAAZ HAI PANKH KA AAKAAR"},
    {0, 52, "UPAR GOL, NEECHE SEEDHA"}, {0, 52, "HAWA UPAR-NEECHE SE GUZRI"}, {0, 52, "PANKH HAWA KO NEECHE DHAKELE"},
    {0, 52, "HAWA JAHAAZ KO UPAR UTHAAYE"}, {0, 54, "ISE KEHTE HAIN LIFT!"}, {0, 52, "~250 KM/H PAR TAKE-OFF!"},
    {0, 52, "PEHLI UDAAN KAHAAN JAAOGE?"}, {0, 54, "COMMENT KARKE BATAO!"},
    {0, 40, "SAWAAL"}, {0, 34, "KAISE UDTA HAI?"}, {0, 40, "PANKH"}, {0, 34, "KHAAS AAKAAR"}, {0, 40, "TEZ HAWA"}, {0, 34, "UPAR + NEECHE"},
    {0, 40, "PANKH"}, {0, 34, "HAWA NEECHE"}, {0, 40, "HAWA"}, {0, 34, "JAHAAZ UPAR"}, {0, 40, "~250 KM/H"}, {0, 34, "TAKE-OFF SPEED"},
    {0, 120, "?"}, {0, 44, "LIFT"}, {0, 32, "HAWA NEECHE"}, {0, 32, "UPAR GOL"}, {0, 32, "NEECHE SEEDHA"}, {0, 40, "KM/H"},
};
constexpr int BAN[NL] = {B0, B1, B2, B3, B4, B5};
constexpr CapE CAPS[] = {{0, K0}, {PH[0][1], K1}, {SC[1], K2}, {PH[1][1], K3}, {SC[2], K4}, {SC[3], K5}, {PH[3][1], K6},
                         {PH[3][2] + 0.6, K7}, {SC[4], K8}, {SC[5], K9}, {PH[5][1], K10}};
constexpr CardE CARDS[] = {{0, 2, C0a, C0b, 0, PH[0][1] + 0.1}, {1, 2, C1a, C1b, 0, V[1] + 0.4}, {2, 2, C2a, C2b, 1, V[2] + 0.5},
                           {3, 0, C3a, C3b, 0, V[3] + 0.4}, {3, 1, C3c, C3d, 1, PH[3][1]}, {4, 2, C4a, C4b, 1, V[4] + 0.5}};
constexpr PillE PILLS[] = {{-1, 0, 0, 0, 0}};
constexpr double EXTRA_POPS[] = {PH[3][2] + 0.6};
constexpr double RUMBLES[] = {SC[4] + 0.2};
}
