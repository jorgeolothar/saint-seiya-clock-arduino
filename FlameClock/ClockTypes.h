// =====================================================================
//  FLAME CLOCK: THE CLOCK'S BUILDING BLOCKS
// =====================================================================
//
//  This file describes what a "clock" (one LED ring) is, so that
//  FlameClock.ino can list your clocks right at the top.
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab. You do not need to change anything here.
//
// =====================================================================

#pragma once
#include "LookTypes.h"

// ---- How many boards run the clock (CLOCK_BOARDS, PART 1) ----
#define ONE_BOARD      1   // Everything on one board
#define RINGS_BOARD    2   // The rings. Takes the time and the button from the scenes board
#define SCENES_BOARD   3   // The scenes, the clock module and the button. Sends them to the rings board
#define NANO_AND_ESP32 4   // The rings on a Nano (or Uno), the scenes on an ESP32: each board picks its job

// ---- A pin that differs between boards: the Nano or Uno pin, then the ESP32 pin ----
#ifdef ARDUINO_ARCH_ESP32
  #define NANO_OR_ESP32(nano, esp32) (esp32)
#else
  #define NANO_OR_ESP32(nano, esp32) (nano)
#endif

// ---- What a ring shows ----
enum Unit {
  SHOW_HOURS,     // 1 LED per hour.      1st flame: midnight to noon.         2nd flame: noon to midnight.
  SHOW_MINUTES,   // 1 LED per 5 minutes. 1st flame: even hours (12, 2, 4...). 2nd flame: odd hours.
  SHOW_SECONDS    // 1 LED per 5 seconds. 1st flame: even minutes.             2nd flame: odd minutes.
};

// ---- A clock: one LED ring ----
struct Clock {
  Unit unit;                // SHOW_HOURS, SHOW_MINUTES or SHOW_SECONDS
  const Look *flame[2];     // 1st and 2nd flame
  uint8_t topLed;           // Which LED sits at 12 o'clock (1 to 12)

  Clock(Unit shows, const Look &first, const Look &second, uint8_t top)
    : unit(shows), flame{&first, &second}, topLed(top) {}
};

// ---- What the whole clock does (see PART 2 of FlameClock.ino) ----
enum Behavior {
  MODE_REGULAR,       // Shows the real time
  MODE_ACCELERATED,   // A fast pretend day
  MODE_COLOR_TEST,    // Holds still to check colors and the top LED
  MODE_FREEZE         // Holds still at one moment
};

// ---- What the button picks: a short press moves to the next one ----
enum Lights : uint8_t {
  LIGHTS_NORMAL,      // The clock, and the scenes in their hours
  LIGHTS_TOUR,        // A whole day, rings and scenes, in TOUR_SECONDS, then back to the lights before it
  LIGHTS_ALL_ON,      // Every group of every scene on
  LIGHTS_CLOCK_ONLY,  // The scenes off
  LIGHTS_ALL_OFF,     // Everything off
  LIGHTS_COUNT        // How many there are
};

// The one after 'now'. Without scenes, only normal and off.
inline Lights nextLights(Lights now, bool haveScenes) {
  if (!haveScenes) return now == LIGHTS_ALL_OFF ? LIGHTS_NORMAL : LIGHTS_ALL_OFF;
  return (Lights)((now + 1) % LIGHTS_COUNT);
}

// ---- Time of day ----
// The program counts time in milliseconds since midnight.
const uint32_t DAY_MS = 24UL * 60 * 60 * 1000;

// Turns a time into milliseconds since midnight, for example
// clockTime(15, 45, 0) for 3:45 in the afternoon. Seconds can have decimals.
constexpr uint32_t clockTime(int hour, int minute, float second) {
  return (hour * 3600UL + minute * 60UL) * 1000UL + (uint32_t)(second * 1000.0f);
}
