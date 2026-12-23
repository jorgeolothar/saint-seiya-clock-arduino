// =====================================================================
//  COLORS
// =====================================================================
//
//  Named colors, shared by every look: the clock's flames in Flames.h,
//  and the scenes' looks in SceneLooks.h. Changing a color here changes
//  every look that uses it.
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab called Colors.h.
//
// =====================================================================

#pragma once
#include "LookTypes.h"   // The building blocks. Do not change this line.

// Each color is CRGB(red, green, blue), with numbers from 0 to 255.
// Tip: search the web for "RGB color picker" to find the numbers you
// want. LEDs often look a bit different from a screen, so use
// MODE_COLOR_TEST (PART 2 of FlameClock.ino) to see your colors on the
// real LEDs.

const CRGB ORANGE      = CRGB(255, 110, 0);
const CRGB DEEP_ORANGE = CRGB(255, 90, 0);
const CRGB RED         = CRGB(255, 30, 0);     // a warm red
const CRGB AMBER       = CRGB(255, 140, 40);
const CRGB CANDLE_GLOW = CRGB(50, 15, 0);      // a very faint amber
const CRGB SPARK_WHITE = CRGB(255, 230, 150);  // a hot, slightly yellow white
const CRGB ICE_WHITE   = CRGB(200, 245, 255);
const CRGB ICE_BLUE    = CRGB(0, 191, 255);
const CRGB NEON_PINK   = CRGB(255, 0, 160);
const CRGB DIM_TEAL    = CRGB(0, 60, 80);
const CRGB CINDER      = CRGB(40, 6, 0);       // a dim, glowing red
const CRGB DARK_RED    = CRGB(45, 0, 2);       // a deep, dim red
const CRGB GOLD        = CRGB(255, 170, 20);
const CRGB SEA_BLUE    = CRGB(0, 40, 160);
const CRGB STORM_BLUE  = CRGB(0, 6, 30);       // a dim, stormy night blue
const CRGB CLOUD_GRAY  = CRGB(30, 34, 70);     // a dim, gray-blue cloud
const CRGB VIOLET      = CRGB(150, 40, 255);
const CRGB DEEP_PURPLE = CRGB(40, 0, 70);
const CRGB BLACK       = CRGB(0, 0, 0);        // off. As a last color: no trail

// For the Sanctuary's temples (SceneLooks.h)
const CRGB PALE_GOLD    = CRGB(200, 150, 50);
const CRGB DIM_GOLD     = CRGB(70, 42, 4);     // a dim, warm gold
const CRGB WARM_WHITE   = CRGB(255, 210, 140);
const CRGB DIM_ORANGE   = CRGB(80, 25, 0);
const CRGB SOFT_PINK    = CRGB(255, 80, 150);
const CRGB DIM_PINK     = CRGB(80, 0, 50);
const CRGB MID_PINK     = CRGB(130, 30, 75);   // between soft pink and dim pink
const CRGB MID_VIOLET   = CRGB(75, 20, 130);   // a violet at half strength
const CRGB ROSE_RED     = CRGB(255, 10, 50);
const CRGB ROSE_WHITE   = CRGB(255, 200, 180);  // a warm white, like a white rose's petals
const CRGB ROSE_VIOLET  = CRGB(200, 60, 160);
const CRGB CRIMSON      = CRGB(160, 0, 20);
const CRGB BLOOD_RED    = CRGB(150, 0, 5);
const CRGB GENMA_VIOLET = CRGB(50, 0, 40);     // a dim red-violet
const CRGB GHOST_GREEN  = CRGB(60, 255, 140);
const CRGB EMERALD      = CRGB(0, 200, 60);
const CRGB DARK_EMERALD = CRGB(0, 50, 15);
const CRGB FAINT_EMERALD = CRGB(0, 12, 4);    // a barely lit emerald
const CRGB MID_EMERALD  = CRGB(0, 80, 25);     // a dimmed emerald, between emerald and dark emerald
const CRGB JADE_GLOW    = CRGB(60, 255, 130);   // a bright, glowing jade
const CRGB JADE_SILVER  = CRGB(90, 200, 150);   // between emerald and silver
const CRGB DIM_JADE     = CRGB(15, 45, 35);     // a dim jade
const CRGB AURORA_GREEN = CRGB(0, 255, 80);
const CRGB TEAL         = CRGB(0, 160, 140);
const CRGB ICE_VIOLET   = CRGB(120, 100, 255);
const CRGB LILAC        = CRGB(180, 120, 255);
const CRGB DIM_LILAC    = CRGB(40, 20, 60);
const CRGB STEEL        = CRGB(20, 30, 45);    // a dim blue-gray
const CRGB SILVER       = CRGB(110, 120, 125);
const CRGB DIM_SILVER   = CRGB(30, 35, 35);     // a dim, neutral silver
const CRGB SPACE_BLUE   = CRGB(0, 12, 70);     // a deep night-sky blue

// The 8 hues of FastLED's rainbow, for a rainbow written color by color.
// The mixed ones are dimmed, so on LEDs every hue looks as bright as
// the others, and fading between neighbors looks even.
const CRGB SPECTRUM_RED    = CRGB(255, 0, 0);
const CRGB SPECTRUM_ORANGE = CRGB(171, 85, 0);
const CRGB SPECTRUM_YELLOW = CRGB(171, 170, 0);
const CRGB SPECTRUM_GREEN  = CRGB(0, 255, 0);
const CRGB SPECTRUM_AQUA   = CRGB(0, 171, 85);
const CRGB SPECTRUM_BLUE   = CRGB(0, 0, 255);
const CRGB SPECTRUM_PURPLE = CRGB(85, 0, 171);
const CRGB SPECTRUM_PINK   = CRGB(170, 0, 85);

// Colors for RAINBOW_COLORS looks, written as:
//
//   rainbowColor(brightness %, paleness %)
//
//   brightness .. 0 = off, 100 = full brightness
//   paleness .... 0 = full color, 100 = white
//
// There is no hue to pick: each LED takes its hue from its place in the
// group (on the clock: its place on the ring). Use these only in
// RAINBOW_COLORS looks (BLACK works there too).
const CRGB RAINBOW_PALE = rainbowColor(100, 40);   // bright and pale
const CRGB RAINBOW_DEEP = rainbowColor(80, 0);     // full color, a bit dim
const CRGB RAINBOW_FULL = rainbowColor(100, 0);    // full color, full brightness
