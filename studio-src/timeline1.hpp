// shared edit clock: picture and sound read the same beat times
#pragma once
namespace tl {
// all times in seconds; sound1.cpp uses the same numbers
constexpr double POP_HILL = 0.20, POP_W3 = 0.45, POP_W2 = 0.65, POP_W1 = 0.85, POP_W0 = 1.05, POP_CL1 = 0.30, POP_CL2 = 0.55;
constexpr double BOAT_IN0 = 1.8, BOAT_IN1 = 4.2;
constexpr double BLINK1 = 3.6, STORM0 = 4.8, STORM1 = 5.6, THUNDER1 = 5.35, THUNDER2 = 7.15;
constexpr double RAIN0 = 5.6, RAIN1 = 12.0, FISH0 = 6.6, FISH1 = 7.7;
constexpr double RISE0 = 8.2, RISE1 = 9.2, LAND = 10.3, STORMOUT0 = 12.0, STORMOUT1 = 12.8;
constexpr double SUN_POP = 12.8, RAINBOW0 = 13.4, RAINBOW1 = 15.6, BLINK2 = 15.3;
constexpr double SAIL0 = 16.0, SAIL1 = 18.0, FLAG_POP = 17.3, BLINK3 = 19.0, END = 20.0;
}
