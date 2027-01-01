#pragma once
#include "flatdefs.hpp"
#include "hcues.hpp"
namespace rl {
using namespace tl;
constexpr const char* OUT = "outp3"; constexpr int KEY = 2;
enum { TITLE, K00, K01, K10, K11, K20, K21, K30, K31, K40, K41, K50, K51, K60, K61, K62, K70, K71, KC, T_QM, T_ATA, T_CHR, T_DD, T_NAME, T_KHAT, NT };
constexpr TDef TX[] = {{0, 50, "KAUN KHA GAYA LADDOO?"}, {0, 54, "HAR RAAT BAND RASOI SE..."}, {0, 54, "EK LADDOO GAAYAB!"}, {0, 54, "DARWAZE PAR TAALA THA"}, {0, 54, "PHIR LADDOO KAUN LE GAYA?"}, {0, 54, "CHHOTU NE AATA BICHHA DIYA"}, {0, 54, "AB CHOR PAKDA JAAYEGA!"}, {0, 54, "SUBAH AATE PAR NISHAAN THE"}, {0, 54, "CHHOTE AJEEB SE PAIR!"}, {0, 54, "CHHOTU CHHUPKAR BAITH GAYA"}, {0, 54, "TAALA KHULNE KI AAWAZ!"}, {0, 54, "EK PARCHHAI ANDAR AAYI..."}, {0, 54, "USNE LADDOO UTHA LIYA!"}, {0, 54, "WO TOH DADI THIN!"}, {0, 54, "PEECHE EK BHOOKHA PILLA!"}, {0, 50, "DADI USE KHAANA KHILATI THIN"}, {0, 54, "AB PILLA GHAR KA HISSA HAI"}, {0, 54, "AAP USKA KYA NAAM RAKHOGE?"}, {0, 54, "COMMENT KARKE BATAO!"}, {0, 90, "?"}, {0, 44, "AATA"}, {0, 42, "AB PAKDUNGA!"}, {0, 42, "DADI?!"}, {0, 44, "NAAM: ?"}, {0, 46, "KHAT!"}};
static_assert(sizeof(TX) / sizeof(TX[0]) == NT);
constexpr double A(int s, int k) { return PS[s][k] - 0.1; }  // start of phrase k in scene s
constexpr CapE CAPS[] = {{SC[0], K00}, {A(0,1), K01}, {SC[1], K10}, {A(1,1), K11}, {SC[2], K20}, {A(2,1), K21}, {SC[3], K30}, {A(3,1), K31}, {SC[4], K40}, {A(4,1), K41}, {SC[5], K50}, {A(5,1), K51}, {SC[6], K60}, {A(6,1), K61}, {A(6,2), K62}, {SC[7], K70}, {A(7,1), K71}, {A(7,2), KC}};
constexpr CueE CUES[] = {{0.4, CHIME, 0.6}, {A(0,1) + 0.3, STING, 0.5}, {A(0,1) + 0.9, GIGGLE, 0.6}, {SC[1] + 0.3, LOCK, 0.9}, {A(1,1) + 0.3, BEAT, 0.9}, {SC[2] + 0.5, CLOTH, 1}, {SC[2] + 1.4, CLOTH, 1}, {A(2,1), PING, 0.6}, {SC[3] + 0.3, CHIME, 0.5}, {A(3,1), STING, 0.5}, {SC[4] + 0.6, TICK, 1.2}, {SC[4] + 1.5, TICK, 1.2}, {A(4,1) + 0.1, LOCK, 1.3}, {A(4,1) + 0.8, CREAK, 1}, {SC[5] + 0.3, STEP, 1.3}, {SC[5] + 0.9, STEP, 1.3}, {SC[5] + 1.5, STEP, 1.3}, {A(5,1), STING, 0.6}, {SC[6] + 0.1, LOCK, 0.7}, {SC[6] + 0.3, SHIMMER, 1.1}, {A(6,1) + 0.6, WHINE, 1}, {A(6,2), SHIMMER, 0.9}, {SC[7] + 0.5, WHINE, 0.8}, {A(7,2), PING, 0.8}};
}
