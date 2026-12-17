// shared edit clock: picture and sound read the same beat times
#pragma once
namespace tl {
constexpr double FLY_IN0 = 0.0, FLY_IN1 = 2.2;
constexpr double TRY1 = 2.6, TRY2 = 3.4, TRY3 = 4.2;  // failed glow attempts
constexpr double SAD0 = 5.0, SAD1 = 6.0;              // drifts down to the leaf
constexpr double FIRST = 6.6;                          // a distant firefly blinks
constexpr double EMERGE0 = 6.9, EMERGE1 = 9.4;         // the others rise from the grass
constexpr double ORBIT0 = 10.0, ORBIT1 = 12.2;
constexpr double IGNITE = 12.2;                        // Jugnu lights up
constexpr double RISE0 = 12.9, RISE1 = 14.4;           // Jugnu flies to the heart centre
constexpr double HEART0 = 13.0, HEART1 = 16.2;         // heart forms
constexpr double PULSE = 16.5, BIGPULSE = 18.6, END = 20.0;
}
