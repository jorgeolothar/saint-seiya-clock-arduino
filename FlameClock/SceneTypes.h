// =====================================================================
//  SCENES: THE BUILDING BLOCKS
// =====================================================================
//
//  This file describes what a "group" and a "scene" are, so that
//  Scenes.h can list your groups. A group is a few LEDs that light up
//  together, like a temple, part of a throne or a street lamp.
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab. You do not need to change anything here.
//
// =====================================================================

#pragma once
#include "LookTypes.h"
#include "Power.h"

// ---- As a group's hour: on all the time, or for half the scene's cycle ----
const uint8_t ALWAYS = 0;
const uint8_t FIRST_HALF_OF_CYCLE = 254;
const uint8_t SECOND_HALF_OF_CYCLE = 255;

// ---- Which groups are on ----
enum Lighting : uint8_t {
  SPOTLIGHT,      // Only the groups of the current hour (and ALWAYS groups)
  FILL,           // Every group from its hour until the end of the scene's cycle
  FILL_AND_EMPTY  // The cycle is twice the highest hour, and every group stays
                  // on for half of it from its hour: they light up one by one,
                  // then go out one by one in the same order
};

// ---- What a group's look does once it has played one cycle ----
enum Repeat : uint8_t {
  REPEAT,         // Plays again, and again
  ONCE_HOLD,      // Stays on the look's last color
  ONCE_OFF        // Turns to the group's off look
};

// ---- A group's repeat, with a pause between cycles ----
// pauseThenRepeat(6000) plays the look, waits 6 seconds on its end
// color, then plays it again. REPEAT, ONCE_HOLD and ONCE_OFF work here
// too, with no pause.
struct Again {
  Repeat repeat;
  uint16_t pauseMs;
  constexpr Again(Repeat again, uint16_t pause = 0) : repeat(again), pauseMs(pause) {}
};
constexpr Again pauseThenRepeat(uint16_t pauseMs) { return Again(REPEAT, pauseMs); }

// ---- As a group's amount: the on look's own amount ----
const uint8_t LOOK_AMOUNT = 255;

// ---- A group: a few LEDs in a row on the scene's chain ----
struct Group {
  uint8_t hour;           // Which hour of the scene's cycle it is on (1 = the first), or ALWAYS
  uint8_t ledCount;       // How many LEDs
  const Look *on;         // The look while it is on
  const Look *off;        // The look while it is off
  uint16_t cycleMs;       // One cycle of the on look, in thousandths of a second (0 = holds its last color)
  Repeat repeat;          // REPEAT, ONCE_HOLD or ONCE_OFF
  uint16_t pauseMs;       // With REPEAT: the wait between cycles, in thousandths of a second
  uint8_t amount;         // The on look's amount for this group, or LOOK_AMOUNT for its own
  uint8_t brightness;     // Its share of the scene's brightness: 255 = all of it (see dimmed())
  uint16_t delayMs;       // How long after it turns on its first cycle starts (see delayed())
  bool reversed;          // Plays from its last LED to its first (see reversed())

  constexpr Group(uint8_t onHour, uint8_t leds, const Look &onLook, const Look &offLook,
                  uint16_t cycle, Again again, uint8_t amt = LOOK_AMOUNT)
    : hour(onHour), ledCount(leds), on(&onLook), off(&offLook), cycleMs(cycle),
      repeat(again.repeat), pauseMs(again.pauseMs), amount(amt), brightness(255), delayMs(0), reversed(false) {}
  constexpr Group(const Group &g, uint8_t bright, uint16_t delay, bool reverse)   // The same group, changed
    : hour(g.hour), ledCount(g.ledCount), on(g.on), off(g.off), cycleMs(g.cycleMs),
      repeat(g.repeat), pauseMs(g.pauseMs), amount(g.amount), brightness(bright), delayMs(delay),
      reversed(reverse) {}
  Group() = default;      // An empty group, to copy one out of program space into
};

// ---- A group at a % of its scene's brightness, to balance it against
// its neighbors: dimmed(70, { 11, 2, AURORA_CLASH, OFF, 4000, REPEAT }).
// Keep it to a modest cut: to dim a whole scene, lower its
// brightnessPercent instead, which keeps fades smoother. ----
int DIMMED_GOES_FROM_1_TO_100();   // Never defined: a dimmed() outside 1 to 100 stops the build here
constexpr Group dimmed(int percent, const Group &group) {
  return (percent < 1 || percent > 100) ? Group(group, (uint8_t)DIMMED_GOES_FROM_1_TO_100(), group.delayMs, group.reversed)
                                        : Group(group, (uint8_t)(percent * 255 / 100), group.delayMs, group.reversed);
}

// ---- A group that starts its cycles a little after its neighbors, so
// groups that turn on together can take turns: delayed(2000, { 2, 4,
// PEGASUS_METEORS, OFF, 1500, pauseThenRepeat(5000) }) answers 2 seconds
// after the others. Until then it shows its off look. Give the groups
// that take turns the same cycle + pause, so they stay in step. ----
long DELAYED_GOES_FROM_0_TO_65535_MS();   // Never defined: a delayed() outside 0 to 65535 stops the build here
constexpr Group delayed(long ms, const Group &group) {
  return (ms < 0 || ms > 65535) ? Group(group, group.brightness, (uint16_t)DELAYED_GOES_FROM_0_TO_65535_MS(), group.reversed)
                                : Group(group, group.brightness, (uint16_t)ms, group.reversed);
}

// ---- A group played from its last LED to its first: reversed({ 3, 6,
// NEBULA_STREAM, OFF, 2500, REPEAT }) flows the other way along the
// chain. For a look that travels or spreads along a group: a FLOW, a
// lightning sky's clouds, or rainbow colors. ----
constexpr Group reversed(const Group &group) {
  return Group(group, group.brightness, group.delayMs, true);
}

// ---- Something kept in program space (flash) instead of memory ----
// The Uno has 32 KB of program space but only 2 KB of memory, and
// keeps even fixed tables in memory unless they are marked PROGMEM.
// What is in program space has to be copied out to be read: get() does
// that. The value itself is private, so it can't be read by mistake
// without get(), which would give garbage on the Arduino.
template <typename T> class InFlash {
  T stored;
 public:
  constexpr InFlash(const T &value) : stored(value) {}
  T get() const {
    T copy;
    memcpy_P(&copy, &stored, sizeof(T));
    return copy;
  }
};

// ---- A program-space copy of a list of groups, made when the sketch
// is compiled. The list in Scenes.h is then only read by the compiler,
// so it takes no memory. ----
template <size_t... I> struct Indexes {};
template <size_t N, size_t... I> struct CountTo : CountTo<N - 1, N - 1, I...> {};
template <size_t... I> struct CountTo<0, I...> { typedef Indexes<I...> List; };

template <size_t N, const Group (&LIST)[N], typename = typename CountTo<N>::List>
struct StoredGroups;
template <size_t N, const Group (&LIST)[N], size_t... I>
struct StoredGroups<N, LIST, Indexes<I...>> {
  static constexpr InFlash<Group> groups[N] PROGMEM = { LIST[I]... };
};
template <size_t N, const Group (&LIST)[N], size_t... I>
constexpr InFlash<Group> StoredGroups<N, LIST, Indexes<I...>>::groups[N];

// A list of groups as a Scene takes it: the list itself, for counting
// its groups, LEDs and hours, and its program-space copy, for drawing
#define SCENE_GROUPS(list) list, StoredGroups<sizeof(list) / sizeof(Group), list>::groups

// ---- Counting a list of groups (worked out when the sketch is compiled) ----
constexpr uint16_t ledsFrom(const Group *groups, size_t count) {
  return count == 0 ? 0 : groups->ledCount + ledsFrom(groups + 1, count - 1);
}
template <size_t N> constexpr uint16_t ledsIn(const Group (&groups)[N]) {
  return ledsFrom(groups, N);
}
constexpr uint8_t lastHourFrom(const Group *groups, size_t count, uint8_t highest) {
  return count == 0 ? highest
                    : lastHourFrom(groups + 1, count - 1,
                                   groups->hour > highest && groups->hour < FIRST_HALF_OF_CYCLE ? groups->hour : highest);
}
// Hours in one cycle: the highest group hour, twice that for FILL_AND_EMPTY
constexpr uint8_t cycleHours(uint8_t highest, Lighting light) {
  return light == FILL_AND_EMPTY ? highest * 2 : highest;
}
// Does the cycle fit in a day? Hours after the 24th would never come.
template <size_t N> constexpr bool cycleFitsADay(const Group (&list)[N], Lighting light) {
  return cycleHours(lastHourFrom(list, N, 1), light) <= 24;
}

// ---- A scene's settings, written in Scenes.h with their names:
//   constexpr SceneSettings SANCTUARY = {
//     .lighting          = FILL_AND_EMPTY,
//     .start             = clockTime(0, 0, 0),
//     .power             = { 2000, 20 },
//     .brightnessPercent = 50,
//   };
// Keep them in this order, and write all four. ----
struct SceneSettings {
  Lighting lighting;           // SPOTLIGHT, FILL or FILL_AND_EMPTY
  uint32_t start;              // When hour 1 starts, in milliseconds since midnight
  PowerLimit power;            // The scene's power supply
  uint8_t brightnessPercent;   // The scene's brightness, 1 to 100
};

// ---- A scene: a chain of groups on one data pin ----
struct Scene {
  const InFlash<Group> *groups;   // The groups, in the order they are wired, in program space
  uint8_t groupCount;
  uint8_t hours;            // Hours in one cycle: the highest group hour (twice that for FILL_AND_EMPTY)
  Lighting lighting;        // SPOTLIGHT, FILL or FILL_AND_EMPTY
  uint32_t startMs;         // When hour 1 starts, in milliseconds since midnight
  CRGB *leds;               // The scene's LEDs
  uint16_t ledCount;
  PowerLimit power;         // The scene's power supply
  uint8_t brightness;       // The scene's brightness: 255 = full
  uint16_t flickerSpot;     // Where the scene's LEDs start in the flicker pattern

  // Written as Scene(SCENE_GROUPS(list), leds, settings, flicker spot)
  template <size_t N>
  constexpr Scene(const Group (&list)[N], const InFlash<Group> (&stored)[N], CRGB *sceneLeds,
                  const SceneSettings &settings, uint16_t spot)
    : groups(stored), groupCount(N), hours(cycleHours(lastHourFrom(list, N, 1), settings.lighting)),
      lighting(settings.lighting), startMs(settings.start), leds(sceneLeds), ledCount(ledsFrom(list, N)),
      power(settings.power), brightness((uint8_t)(settings.brightnessPercent * 255 / 100)), flickerSpot(spot) {
    static_assert(N <= 255, "A scene can hold up to 255 groups");
  }
};
