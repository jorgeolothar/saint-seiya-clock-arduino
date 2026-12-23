// =====================================================================
//  SCENES
// =====================================================================
//
//  Each scene is a chain of LEDs on its own data pin, split into
//  groups: a few LEDs that light up together, like a temple, part of a
//  throne or a street lamp. A group lights up in its hour of the
//  scene's cycle, and plays its look. All the scenes are switched off as
//  the sketch comes: see SCENES.md, next to the README. To see every
//  effect first, switch on the DEMO.
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab called Scenes.h.
//
//  HOW A SCENE IS WRITTEN
//
//    One line per group, in the order the LEDs are wired: the group
//    whose LEDs come first on the chain goes first. To give a group an
//    extra LED, change its LEDs number. Nothing else moves. Groups can
//    share an hour: a throne can be several groups, each with its own
//    look, and street lamps that fail on their own are one group each.
//
//    { hour, LEDs, on look, off look, cycle ms, repeat },
//    { hour, LEDs, on look, off look, cycle ms, repeat, amount },
//
//    hour ....... which hour of the scene's cycle the group is on, from
//                 1. ALWAYS = on all the time. FIRST_HALF_OF_CYCLE and
//                 SECOND_HALF_OF_CYCLE = on for that half of the cycle.
//                 The cycle is as long as the highest hour (twice that
//                 with FILL_AND_EMPTY), and starts again after it.
//    LEDs ....... how many LEDs the group has
//    on look .... the look while it is on: any look from SceneLooks.h
//                 or Flames.h
//    off look ... the look while it is off. OFF = dark. It shows its
//                 last color, with its flicker.
//    cycle ms ... one cycle of the on look, in thousandths of a second
//                 (2000 = 2 seconds, up to 65000). 0 = no cycle: the
//                 look just fades in and holds its last color.
//    repeat ..... after one cycle of the on look:
//                   REPEAT ..... play it again, and again
//                   pauseThenRepeat(6000) .. wait 6 seconds on its
//                                end color, then play it again
//                   ONCE_HOLD .. stay on its last color
//                   ONCE_OFF ... turn to the off look
//    amount ..... optional: the on look's amount for this group only,
//                 so groups can share a look but flicker, fail or
//                 strike more or less (see SCENES.md). Leave it out to
//                 use the look's own amount.
//
//    When a group turns on, its look fades in from the off look.
//
//    A group that looks brighter than its neighbors, in a small or white
//    diorama for example, can take a share of the scene's brightness:
//
//    dimmed(70, { hour, LEDs, on look, off look, cycle ms, repeat }),
//
//    70 = 70% of the scene's brightness. Keep it to a modest cut: to dim
//    the whole scene, lower its brightnessPercent instead, which keeps
//    fades smoother. 70% of the light looks only a little dimmer; for a
//    group that looks clearly dimmer, try 30% or less.
//
//    Groups that turn on together start their cycles together. To make
//    one answer the others, start it later, in thousandths of a second:
//
//    delayed(2000, { hour, LEDs, on look, off look, cycle ms, repeat }),
//
//    Until then it shows its off look. Give the groups that take turns
//    the same cycle ms + pause, so they stay in step. A group can be
//    both: dimmed(70, delayed(2000, { ... })).
//
//    A look that travels or spreads along a group (a FLOW, a lightning
//    sky's clouds, rainbow colors) goes from its first LED to its last.
//    To send it the other way:
//
//    reversed({ hour, LEDs, on look, off look, cycle ms, repeat }),
//
//  THE SETTINGS OF EACH SCENE
//
//    USE_... ....... remove the two slashes to switch the scene on
//    ..._PIN ....... the Arduino pin the chain's DIN is wired to
//                    (A0 to A3 work as well as D2 to D13), written as
//                    NANO_OR_ESP32(Nano pin, ESP32 pin)
//    ..._CHIP ...... the LED chip: WS2812B, or for 5mm LEDs often
//                    PL9823 or APA106
//    ..._ORDER ..... RGB for 5mm LEDs, GRB for LED strips and rings.
//                    If red and green look swapped, change it
//
//    Then the rest, by name, in this order (write all four):
//
//    .lighting ............ SPOTLIGHT = only the current hour's groups
//                           are on
//                           FILL = each group stays on from its hour
//                           until the end of the cycle
//                           FILL_AND_EMPTY = like the hours ring: each
//                           group stays on for half the cycle from its
//                           hour, so they light up one by one, then go
//                           out one by one. The cycle is twice the
//                           highest hour: 12 temples light up from
//                           midnight to noon, and go out from noon to
//                           midnight
//    .start ............... when hour 1 starts, as clockTime(hour,
//                           minute, 0)
//    .power ............... the scene's power supply: { most milliamps,
//                           milliamps per color }, as for RING_POWER in
//                           PART 3 of FlameClock.ino
//    .brightnessPercent ... the scene's brightness, 1 to 100. Every color
//                           is dimmed by it, and by NIGHT_PERCENT at night.
//                           It's a share of the light: 50% looks about
//                           three quarters as bright, and 10% about a
//                           third, because eyes see brightness on a curve
//
//  The cycle should fit a day evenly (8 or 12 hours, for example), or
//  it starts again at .start every day.
//
// =====================================================================

#pragma once
#include "SceneTypes.h"   // The building blocks. Do not change these lines.
#include "ClockTypes.h"
#include "Flames.h"
#include "SceneLooks.h"

// ---------------------------------------------------------------------
//  DEMO: one LED for each effect, a second FIRE dimmed to 10% next to
//  the first, and 3 for FLOW, always on: 12 LEDs.
//  Wire a 12-LED ring or strip to A3 and switch it on to see them all.
// ---------------------------------------------------------------------
// #define USE_DEMO
#define DEMO_PIN   NANO_OR_ESP32(A3, 0)
#define DEMO_CHIP  WS2812B
#define DEMO_ORDER GRB      // GRB for a ring or strip, RGB for 5mm LEDs
constexpr SceneSettings DEMO = {
  .lighting          = SPOTLIGHT,
  .start             = clockTime(0, 0, 0),
  .power             = { 300, 20 },
  .brightnessPercent = 50,
};

constexpr Group DEMO_GROUPS[] = {
//  hour    LEDs  on look       off look  cycle ms  repeat                   amount
  { ALWAYS, 1,    SEA,          OFF,      5000,     REPEAT },                       // GRADIENT
  { ALWAYS, 1,    FIRE,         OFF,      2000,     REPEAT },                       // FLAME
  dimmed(10, { ALWAYS, 1, FIRE, OFF,      2000,     REPEAT }),                      // The same, at 10%
  { ALWAYS, 1,    HEART,        OFF,      1000,     pauseThenRepeat(2000) },        // HEARTBEAT, every 3 s
  { ALWAYS, 1,    BEACON,       OFF,      3000,     REPEAT },                       // PULSES
  { ALWAYS, 1,    FAULTY_LIGHT, OFF,      0,        REPEAT },                       // FAILING
  { ALWAYS, 1,    STORM_SKY,    OFF,      0,        REPEAT,                  60 },  // LIGHTNING, more often
  { ALWAYS, 1,    FREEZE_RAY,   OFF,      4000,     pauseThenRepeat(3000) },        // BUILDUP, every 7 s
  { ALWAYS, 1,    FIREBALL,     OFF,      3000,     pauseThenRepeat(3000) },        // EXPLOSION, every 6 s
  { ALWAYS, 3,    MOVING_RAINBOW, OFF,    3000,     REPEAT },                       // FLOW, along 3 LEDs
};

// ---------------------------------------------------------------------
//  SANCTUARY: the 12 zodiac temples, lit like the hours ring. In the
//  morning they light up one per hour, from Aries at midnight to Pisces
//  at 11; in the afternoon they go out in the same order, so each temple
//  burns for 12 hours. Athena's temple burns from noon to midnight, as
//  the temples go out.
//
//  Wired from Athena's temple (closest to the Arduino) to Pisces, then
//  down to Aries. Each temple has an LED strip on its ceiling, wired
//  left to right as seen from the front (Cancer's is two strips at an
//  angle, wired as one), split into groups over its fighters, each with
//  a look of its own (SceneLooks.h). The groups are sized for 12 LEDs a
//  temple for now. The lines with slashes are LEDs for later, like a
//  temple's roof: remove the slashes once they are wired in, in their
//  place on the chain.
// ---------------------------------------------------------------------
// #define USE_SANCTUARY
#define SANCTUARY_PIN   NANO_OR_ESP32(10, 1)
#define SANCTUARY_CHIP  WS2812B
#define SANCTUARY_ORDER RGB
constexpr SceneSettings SANCTUARY = {
  .lighting          = FILL_AND_EMPTY,
  .start             = clockTime(0, 0, 0),
  .power             = { 2000, 20 },   // 2 A of a 5V 10A supply: the strips are dimmed if they would draw more
  .brightnessPercent = 50,
};

constexpr Group SANCTUARY_GROUPS[] = {
//  hour                  LEDs  on look             off look  cycle ms  repeat                   amount
  // Athena's temple: for later, no diorama yet
//{ SECOND_HALF_OF_CYCLE, 2,    GOLD_GLOW,          OFF,      4000,     REPEAT },                        // The whole temple

  // Pisces: Aphrodite's roses against Shun's Nebula Storm, unleashed
  { 12,                   6,    BLOODY_ROSES,       OFF,      2400,     REPEAT },                        // Left: Aphrodite's roses, flying toward Shun
  { 12,                   1,    OFF,                OFF,      0,        REPEAT },                        // Center: dark, to set the two apart
  // Shun's Nebula Storm, in the cloud over him: one LED per group, so the lightning pops
  // here and there. Each is delayed a sixth of the cycle more, so the sky still drifts.
  { 12,                   1,    NEBULA_STORM,       OFF,      8000,     REPEAT },                        // Right: Shun's Nebula Storm
  delayed(1333, { 12,     1,    NEBULA_STORM,       OFF,      8000,     REPEAT }),                       // Right: Shun's Nebula Storm
  delayed(2667, { 12,     1,    NEBULA_STORM,       OFF,      8000,     REPEAT }),                       // Right: Shun's Nebula Storm
  delayed(4000, { 12,     1,    NEBULA_STORM,       OFF,      8000,     REPEAT }),                       // Right: Shun's Nebula Storm
  delayed(5333, { 12,     1,    NEBULA_STORM,       OFF,      8000,     REPEAT }),                       // Right: Shun's Nebula Storm
  delayed(6667, { 12,     1,    NEBULA_STORM,       OFF,      8000,     REPEAT }),                       // Right: Shun's Nebula Storm

  // Aquarius: Camus's and Hyoga's Aurora Executions colliding
  { 11,                   4,    CAMUS_EXECUTION,    OFF,      1500,     REPEAT },                        // Left: Camus's Aurora Execution
  { 11,                   1,    AURORAS_COLLIDING,  OFF,      0,        REPEAT },                        // Center: the two colliding, flashing at random
  { 11,                   1,    AURORAS_COLLIDING,  OFF,      0,        REPEAT },                        // Center: the two colliding, flashing at random
  { 11,                   1,    AURORAS_COLLIDING,  OFF,      0,        REPEAT },                        // Center: the two colliding, flashing at random
  { 11,                   1,    AURORAS_COLLIDING,  OFF,      0,        REPEAT },                        // Center: the two colliding, flashing at random
  { 11,                   1,    AURORAS_COLLIDING,  OFF,      0,        REPEAT },                        // Center: the two colliding, flashing at random
  { 11,                   4,    HYOGA_EXECUTION,    OFF,      1500,     REPEAT },                        // Right: Hyoga's Aurora Execution

  // Capricorn: Shiryu fighting back against Shura's Excalibur
  delayed(1500, { 10,     5,    DRAGON_COSMOS,      OFF,      2500,     pauseThenRepeat(3500) }),        // Left: Shiryu, his cosmos rising to answer
  delayed(1250, { 10,     2,    EXCALIBUR_CLASH,    OFF,      2000,     pauseThenRepeat(4000) }),        // Center: Excalibur meeting Shiryu's cosmos
  // Shura's Excalibur cuts from his side toward the middle, slowly, unstoppable: each LED
  // starts a quarter second later, from the right end. Keep cycle + pause at 6 s, like Shiryu's.
  delayed(1000, { 10,     1,    EXCALIBUR,          OFF,      2000,     pauseThenRepeat(4000) }),        // Right: Shura
  delayed(750, { 10,      1,    EXCALIBUR,          OFF,      2000,     pauseThenRepeat(4000) }),        // Right: Shura
  delayed(500, { 10,      1,    EXCALIBUR,          OFF,      2000,     pauseThenRepeat(4000) }),        // Right: Shura
  delayed(250, { 10,      1,    EXCALIBUR,          OFF,      2000,     pauseThenRepeat(4000) }),        // Right: Shura
  { 10,                   1,    EXCALIBUR,          OFF,      2000,     pauseThenRepeat(4000) },         // Right: Shura
//{ 10,                   4,    LAST_DRAGON,        OFF,      5000,     pauseThenRepeat(7000) },         // Roof: under the Last Dragon

  // Sagittarius: Aiolos's arrow, and the message he left
  { 9,                    6,    GOLD_GLOW,          OFF,      4000,     REPEAT },                        // Left: Aiolos's cloth and its wings
  // The message is revealed under a spotlight: its edges glow dimmer than its middle
  dimmed(40, { 9,         1,    MESSAGE_REVEALED,   OFF,      12000,    pauseThenRepeat(6000) }),        // Right: the message's left edge
  { 9,                    3,    MESSAGE_REVEALED,   OFF,      12000,    pauseThenRepeat(6000) },         // Right: the message
  dimmed(40, { 9,         2,    MESSAGE_REVEALED,   OFF,      12000,    pauseThenRepeat(6000) }),        // Right: the message's right edge
//{ 9,                    1,    BABY_HEARTBEAT,     OFF,      600,      REPEAT },                        // Roof: Aiolos saving baby Athena

  // Scorpio: Hyoga's Diamond Dust against Milo's Scarlet Needle
  { 8,                    6,    DIAMOND_DUST,       OFF,      5000,     pauseThenRepeat(5000) },         // Left: Hyoga, preparing his Diamond Dust
  delayed(5000, { 8,      6,    ANTARES,            OFF,      4000,     pauseThenRepeat(6000),   100 }), // Right: Milo, answering with the Scarlet Needle

  // Libra: Shiryu cutting Hyoga out of the Freezing Coffin
  { 7,                    5,    LIBRA_SWORD,        OFF,      4000,     pauseThenRepeat(2000) },         // Left: Shiryu, striking with the Libra sword
  // The Freezing Coffin cracks under the blow, the crack spreading from the sword's side:
  // each LED starts a little later. Keep cycle + pause at 6 s, like the sword's.
  delayed(300, { 7,       1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin
  delayed(420, { 7,       1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin
  delayed(540, { 7,       1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin
  delayed(660, { 7,       1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin
  delayed(780, { 7,       1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin
  delayed(900, { 7,       1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin
  delayed(1020, { 7,      1,    COFFIN_CRACK,       OFF,      3000,     pauseThenRepeat(3000) }),        // Right: the Freezing Coffin

  // Virgo: Ikki's Phoenix flames against Shaka's meditation
  dimmed(40, { 6,         2,    SHAKA_SERENITY,     OFF,      8000,     REPEAT }),                       // Left: a Buddha statue
  // Ikki's fire reaches toward Shaka: each LED starts later and burns shorter than the
  // one before, so the fire is pushed back, the farthest first. Keep cycle + pause at 4 s.
  { 6,                    1,    PHOENIX_PUSH,       OFF,      2000,     pauseThenRepeat(2000) },         // Center left: the phoenix
  delayed(250, { 6,       1,    PHOENIX_PUSH,       OFF,      1500,     pauseThenRepeat(2500) }),        // Center left: the phoenix
  delayed(500, { 6,       1,    PHOENIX_PUSH,       OFF,      1000,     pauseThenRepeat(3000) }),        // Center left: Ikki
  delayed(750, { 6,       1,    PHOENIX_PUSH,       OFF,      500,      pauseThenRepeat(3500) }),        // Center left: Ikki
  { 6,                    4,    SHAKA_SERENITY,     OFF,      8000,     REPEAT },                        // Center right: Shaka, meditating
  dimmed(40, { 6,         2,    SHAKA_SERENITY,     OFF,      8000,     REPEAT }),                       // Right: a Buddha statue

  // Leo: Aioria's Lightning Plasma striking Cassios, with Shaina
  { 5,                    1,    LIGHTNING_PLASMA,   OFF,      0,        REPEAT },                        // Far left: Aioria's lightning, beyond the temple (one LED per group,
  { 5,                    1,    LIGHTNING_PLASMA,   OFF,      0,        REPEAT },                        //   so each LED strikes on its own, like a storm)
  { 5,                    1,    LIGHTNING_PLASMA,   OFF,      0,        REPEAT },                        // Left: Aioria
  { 5,                    1,    LIGHTNING_PLASMA,   OFF,      0,        REPEAT },                        // Left: Aioria
  { 5,                    4,    BLOODY_PUNCH,       OFF,      2000,     pauseThenRepeat(3000) },         // Center right: Cassios, defiant, taking Aioria's punch
  { 5,                    4,    GENMA_HEART,        OFF,      1500,     REPEAT },                        // Right: Shaina

  // Cancer: Deathmask pushing Shiryu into the realm of the dead
  reversed({ 4,           6,    YOMOTSU_HIRASAKA,   OFF,      3000,     REPEAT }),                       // Left arm: from the center out to the left
  { 4,                    6,    YOMOTSU_HIRASAKA,   OFF,      3000,     REPEAT },                        // Right arm: from the center out to the right

  // Gemini: the Galaxian Explosion against Shun
  { 3,                    2,    GALAXIAN_BACKDROP,  OFF,      4000,     pauseThenRepeat(6000) },         // Left column: the cosmos behind
  { 3,                    4,    GALAXIAN_EXPLOSION, OFF,      4000,     pauseThenRepeat(6000) },         // Center left: Gemini
  reversed({ 3,           6,    NEBULA_STREAM,      OFF,      2500,     REPEAT }),                       // Right: Shun's Nebula Stream, from the column behind him toward Gemini

  // Taurus: Aldebaran's Great Horn against Seiya
  { 2,                    4,    GREAT_HORN,         OFF,      2500,     pauseThenRepeat(4000) },         // Left: Aldebaran's Great Horn
  delayed(250, { 2,       2,    GREAT_HORN,         OFF,      2500,     pauseThenRepeat(4000) }),        // Center left: the Great Horn reaching the middle
  dimmed(40, delayed(2250, { 2, 2, PEGASUS_METEORS, OFF,      1500,     pauseThenRepeat(5000) })),       // Center right: the meteors reaching the middle
  dimmed(40, delayed(2000, { 2, 4, PEGASUS_METEORS, OFF,      1500,     pauseThenRepeat(5000) })),       // Right: Seiya's meteors, answering

  // Aries: Mu using his forge for Bronze Saint cloth revival
  { 1,                    4,    FIRE,               OFF,      2000,     REPEAT },                        // Left: the furnace
  { 1,                    4,    MU_HAMMER,          OFF,      3000,     REPEAT },                        // Center: Mu repairing Seiya's breastplate
  dimmed(30, { 1,         4,    WORK_LIGHT,         OFF,      2000,     REPEAT }),                       // Right: the workbench, a dim work light
};

// ---------------------------------------------------------------------
//  ASGARD: 7 temples, one per hour, then Odin's throne in hour 8, once
//  all the temples are done. 8 hours a cycle, 3 cycles a day.
// ---------------------------------------------------------------------
// #define USE_ASGARD
#define ASGARD_PIN   NANO_OR_ESP32(11, 3)
#define ASGARD_CHIP  WS2812B
#define ASGARD_ORDER RGB
constexpr SceneSettings ASGARD = {
  .lighting          = SPOTLIGHT,
  .start             = clockTime(0, 0, 0),
  .power             = { 300, 20 },
  .brightnessPercent = 50,
};

constexpr Group ASGARD_GROUPS[] = {
//  hour  LEDs  on look  off look  cycle ms  repeat
  { 1,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 1
  { 2,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 2
  { 3,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 3
  { 4,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 4
  { 5,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 5
  { 6,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 6
  { 7,    2,    FROST,   OFF,      3000,     REPEAT },   // Temple 7
  { 8,    2,    COOL,    OFF,      3000,     REPEAT },   // Odin's throne
};

// ---------------------------------------------------------------------
//  POSEIDON: 7 temples, one per hour, then Poseidon's throne in hour 8,
//  once all the temples are done. 8 hours a cycle, 3 cycles a day.
// ---------------------------------------------------------------------
// #define USE_POSEIDON
#define POSEIDON_PIN   NANO_OR_ESP32(12, 4)
#define POSEIDON_CHIP  WS2812B
#define POSEIDON_ORDER RGB
constexpr SceneSettings POSEIDON = {
  .lighting          = SPOTLIGHT,
  .start             = clockTime(0, 0, 0),
  .power             = { 300, 20 },
  .brightnessPercent = 50,
};

constexpr Group POSEIDON_GROUPS[] = {
//  hour  LEDs  on look  off look  cycle ms  repeat
  { 1,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 1
  { 2,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 2
  { 3,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 3
  { 4,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 4
  { 5,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 5
  { 6,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 6
  { 7,    2,    SEA,     OFF,      5000,     REPEAT },   // Temple 7
  { 8,    2,    GOLD_GLOW, OFF,    5000,     REPEAT },   // Poseidon's throne
};

// ---------------------------------------------------------------------
//  HADES: 7 temples, one per hour, then Hades' throne in hour 8, once
//  all the temples are done. 8 hours a cycle, 3 cycles a day.
// ---------------------------------------------------------------------
// #define USE_HADES
#define HADES_PIN   NANO_OR_ESP32(A0, 5)
#define HADES_CHIP  WS2812B
#define HADES_ORDER RGB
constexpr SceneSettings HADES = {
  .lighting          = SPOTLIGHT,
  .start             = clockTime(0, 0, 0),
  .power             = { 300, 20 },
  .brightnessPercent = 50,
};

constexpr Group HADES_GROUPS[] = {
//  hour  LEDs  on look     off look  cycle ms  repeat
  { 1,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 1
  { 2,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 2
  { 3,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 3
  { 4,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 4
  { 5,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 5
  { 6,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 6
  { 7,    2,    UNDERWORLD, OFF,      3000,     REPEAT },   // Temple 7
  { 8,    2,    FROST,      OFF,      3000,     REPEAT },   // Hades' throne
};
