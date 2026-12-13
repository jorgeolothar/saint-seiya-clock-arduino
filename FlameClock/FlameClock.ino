// =====================================================================
//  FLAME CLOCK FOR THE ZODIAC CLOCK TOWER
// =====================================================================
//
//  WHAT IT DOES
//  Each ring of 12 LEDs is a clock face. A flickering "flame" moves
//  around it, one LED at a time. Each ring can show:
//    Hours ...... one LED per hour
//    Minutes .... one LED per 5 minutes
//    Seconds .... one LED per 5 seconds
//
//  The flame goes around twice, with a different flame each time:
//    Hours ...... one flame from midnight to noon, another from noon to midnight
//    Minutes .... one flame in even hours (12, 2, 4 ...), another in odd hours
//    Seconds .... one flame in even minutes, another in odd minutes
//
//  As the flame reaches an LED, it slowly lights up. Then it fades into
//  its "trail", the color it leaves behind, and moves on. A black trail
//  leaves the ring dark behind the flame.
//
//  THE BUTTON
//    Short press ...... turns the clock on or off. With scenes, it moves
//                       to the next of these, then back to the first:
//                         Normal ...... the clock, and the scenes in
//                                       their hours
//                         Tour ........ a whole day, midnight to
//                                       midnight, in 2 minutes: hours
//                                       rings and every scene. Then back
//                                       to the lights before it.
//                         All on ...... every group of every scene on
//                         Clock only .. the scenes off
//                         All off ..... everything off
//    Hold 1 second .... changes the flame you see moving to the next one.
//                       Each ring then shows the flame's number like the
//                       hours on a clock: flame 3 lights 1, 2 and 3 o'clock.
//                       Hold again for the next one.
//    The clock remembers the flame and the lights (all but the tour), even
//    when unplugged.
//    No button? The lights start as START_LIGHTS (PART 1). On an ESP32
//    with Wi-Fi, a web page has the same controls (USE_WIFI, PART 1).
//
//  SCENES (optional, all switched off)
//  The Arduino can also light scenes: groups of LEDs, like the temples
//  of the Sanctuary, Asgard, Poseidon and Hades, that each light up in
//  their hour. Set them up in the Scenes.h tab. See SCENES.md.
//
//  WIRING (Arduino Nano or Uno)
//    LED ring ............ 5V to 5V, GND to GND, DIN to pin D6
//                          (ring 2 to D7, ring 3 to D8, ring 4 to D9)
//    Scenes .............. DIN to pin D10 (Sanctuary), D11 (Asgard),
//                          D12 (Poseidon), A0 (Hades). Each scene on its
//                          own 5V power supply, with its GND joined to the
//                          Arduino's GND, and a 330 ohm resistor at its
//                          first LED's DIN (see SCENES.md).
//    Button .............. one leg to pin D2, the other leg to GND
//    Clock module (RTC) .. optional. SDA to A4, SCL to A5, VCC to 5V, GND to GND
//
//  LIBRARIES TO INSTALL
//  In the Arduino IDE: Sketch > Include Library > Manage Libraries
//    FastLED ....... always needed
//    RTClib ........ only for a clock module without a DS3231 chip, or
//                    on a board that isn't a Nano or Uno (see the clock
//                    module notes in PART 4)
//
//  FILES
//  Keep these files together in a folder called FlameClock. The Arduino
//  IDE shows them as tabs.
//    FlameClock.ino ... this file: your clocks and settings
//    Flames.h ......... the clock's flames
//    Scenes.h ......... the scenes
//    SceneLooks.h ..... the scenes' looks
//    Colors.h ......... the named colors the flames and looks use
//  The building blocks (no need to open them):
//    LookTypes.h ...... what a look (a flame) is
//    ClockTypes.h ..... what a clock (a ring) is
//    SceneTypes.h ..... what a group and a scene are
//    Effects.h ........ how looks are drawn
//    SceneDriver.h .... how scenes are drawn
//    Power.h .......... the power limit
//    ClockModule.h .... reads and sets the clock module's time
//    Link.h ........... joins a clock split over two boards
//    WebPage.h ........ the web page: controls and uploads, on an ESP32
//    InternetTime.h ... the time from the internet, on an ESP32
//
// =====================================================================

// Do not change these lines
#include <FastLED.h>
#include <EEPROM.h>
#include "ClockTypes.h"
#include "Flames.h"
#include "Effects.h"
#include "Power.h"
#include "Scenes.h"
#include "SceneDriver.h"

// =====================================================================
//  PART 1: YOUR CLOCKS
//  Write one line for each LED ring (1 to 4 rings), ring 1 first:
//
//    { what it shows, 1st flame, 2nd flame, top LED },
//
//    what it shows .. SHOW_HOURS, SHOW_MINUTES or SHOW_SECONDS
//    1st flame ...... the flame for midnight to noon, even hours, or even
//                     minutes. Use any flame name from the Flames.h tab.
//    2nd flame ...... the flame for the other half. It can be the same one.
//    top LED ........ which LED is at 12 o'clock. Usually 1. If the ring
//                     is turned, see "Finding the top LED" in PART 2.
//
//  Lines to copy, one per ring:
//
//    { SHOW_HOURS,   COOL,         EMBER,         1 },
//      Hours: the Sanctuary fire clock. In the morning a white flame
//      lights the ring blue, one LED per hour. In the afternoon the blue
//      flames burn out, one per hour, like the countdown through the
//      twelve zodiac temples.
//
//    { SHOW_MINUTES, SPARK,        SPARK,         1 },
//      Minutes: a bright spark jumps one LED every 5 minutes and leaves
//      no trail.
//
//    { SHOW_SECONDS, RAINBOW_GLOW, RAINBOW_EMBER, 1 },
//      Seconds: in even minutes a rainbow fills the ring, one LED every
//      5 seconds. In odd minutes each color burns out to black.
//
//  Ring 1 goes on D6, ring 2 on D7, ring 3 on D8 and ring 4 on D9
//  (RING1_PIN to RING4_PIN, PART 3).
// =====================================================================

const Clock CLOCKS[] = {
  { SHOW_HOURS,   COOL,         EMBER,         1 },
  { SHOW_HOURS,   COOL,         EMBER,         1 },
  { SHOW_HOURS,   COOL,         EMBER,         1 },
};

// What the lights show after an upload:
//   LIGHTS_NORMAL ....... the clock, and the scenes in their hours
//   LIGHTS_ALL_ON ....... the clock, and every group of every scene on
//                         (handy for checking the wiring)
//   LIGHTS_CLOCK_ONLY ... the scenes off
//   LIGHTS_ALL_OFF ...... everything off, until the button or the web
//                         page turns it on
// The lights stay as they are until the button or the web page changes
// them. After unplugging or a power cut, the clock comes back to their
// last choice (REMEMBER_CHOICES, PART 3).
const Lights START_LIGHTS = LIGHTS_ALL_ON;

// Do you have a clock module (RTC)? It keeps the real time, even
// while the clock is unplugged.
//   No ... leave the next line as it is. The clock starts at START_TIME
//          (PART 2) every time it is plugged in.
//   Yes .. remove the two slashes at the start of the next line, and read
//          the clock module notes in PART 4.
#define USE_RTC

// How many boards run your clock?
//   ONE_BOARD ........ one board runs everything (most clocks)
//   NANO_AND_ESP32 ... two boards joined by one wire: the rings on a Nano
//                      (or Uno), the scenes on an ESP32. Upload this same
//                      sketch to both: each board takes its own job, and
//                      the IDE says which while it builds.
//                        Rings board .... the rings. The time, the lights
//                                         and the long press come from
//                                         the scenes board.
//                        Scenes board ... the scenes, the clock module,
//                                         the button and Wi-Fi. Sends
//                                         them to the rings board.
//   RINGS_BOARD, SCENES_BOARD ... any other pair of boards: set each
//                      board's copy to its job by hand.
// The link: the scenes board's link pin to the rings board's RX pin,
// plus GND (see "Two Boards" in the README).
#define CLOCK_BOARDS NANO_AND_ESP32

// Wi-Fi? Only on an ESP32: a web page with the button's controls, for
// any phone or computer on your Wi-Fi, and uploads over Wi-Fi.
//   No ... leave the next line as it is.
//   Yes .. remove the two slashes at the start of the next line, and read
//          the Wi-Fi notes in PART 4.
#define USE_WIFI

// Set the time from the internet? Only with USE_WIFI. The clock then
// follows daylight saving time by itself, and keeps the clock module (if
// you have one) set, for when the internet is down.
//   No ... leave the next line as it is.
//   Yes .. remove the two slashes at the start of the next line, and set
//          TIME_ZONE in PART 3.
#define USE_INTERNET_TIME

// Dim the LEDs at night? From NIGHT_START to MORNING_START, the rings
// and scenes dim to this % of their own brightness (the rings' in
// PART 3, each scene's in Scenes.h), over half an hour.
//   100 ... no dimming (the night setting is off)
//   50 .... half the brightness at night
const uint8_t NIGHT_PERCENT = 50;
const uint32_t NIGHT_START = clockTime(19, 0, 0);     // 7 in the evening
const uint32_t MORNING_START = clockTime(7, 0, 0);    // 7 in the morning

// =====================================================================
//  PART 2: TESTING
//  Handy for checking colors and timing. Set BEHAVIOR back to
//  MODE_REGULAR when you are done.
// =====================================================================

// What should the clock do?
//   MODE_REGULAR ....... show the time (the normal setting)
//   MODE_ACCELERATED ... a sped-up day starting at START_TIME, to watch a
//                        whole day go by in minutes
//   MODE_COLOR_TEST .... hold still and show the colors of both flames:
//                          12 o'clock ....... 1st flame
//                          1 to 5 o'clock ... 2nd flame's trail
//                          6 o'clock ........ 2nd flame
//                          7 to 11 o'clock .. 1st flame's trail
//   MODE_FREEZE ........ hold still at FREEZE_TIME, to look closely at
//                        the colors
const Behavior BEHAVIOR = MODE_REGULAR;

// Finding the top LED: use MODE_COLOR_TEST with top LED 1. The single
// LED in the 1st flame's color should be at 12 o'clock. If it is at
// another hour, set top LED to 13 minus that hour (at 3 o'clock: 10).

// Times are written clockTime(hour, minute, second), on a 24 hour clock:
//   clockTime(0, 0, 0) ....... midnight
//   clockTime(15, 45, 0) ..... 3:45 in the afternoon

// Where the clock starts when there is no clock module, and where
// MODE_ACCELERATED starts
const uint32_t START_TIME = clockTime(0, 0, 0);

// Where MODE_FREEZE stops. This time shows every kind of ring with its
// flame at full color.
const uint32_t FREEZE_TIME = clockTime(3, 32, 32.5);

// How much faster MODE_ACCELERATED runs:
//     60 = a whole day in 24 minutes
//    600 = a whole day in 2.4 minutes
// Minutes and seconds rings are a blur when sped up a lot; try 10.
const uint32_t ACCELERATED_SPEED = 60;

// Show the time and colors on the computer? Remove the two slashes,
// upload, and open Tools > Serial Monitor (set to 115200 baud). Handy
// when asking for help. Leave it off otherwise: it takes memory.
// #define PRINT_TO_SERIAL

// The scenes follow these modes too: MODE_ACCELERATED runs through
// their hours faster (their looks keep their own speed),
// MODE_COLOR_TEST shows every group's look, first color, and
// MODE_FREEZE holds them still. START_LIGHTS = LIGHTS_ALL_ON (PART 1)
// turns every group on.

// =====================================================================
//  PART 3: MORE SETTINGS
//  Most people never need to change these.
// =====================================================================

// Brightness of the rings, in %: 1 to 100 = full. Every color is dimmed
// by it, so a dim color dims even more. Each scene has its own, in
// Scenes.h. Brightness is a share of the light: 50% gives half the
// light, which looks about three quarters as bright, because eyes see
// brightness on a curve. To look clearly dimmer, go lower than you'd
// think: 10% looks about a third as bright.
const uint8_t RING_BRIGHTNESS_PERCENT = 25;
static_assert(RING_BRIGHTNESS_PERCENT >= 1 && RING_BRIGHTNESS_PERCENT <= 100,
              "RING_BRIGHTNESS_PERCENT goes from 1 to 100");

// The most current the rings may draw, so the clock dims itself instead
// of asking too much from its power supply:
//   { most milliamps, milliamps per color }
//   most milliamps ........ the rings share the Arduino's 5V. From a
//                           computer's USB port, keep it at 400 or less.
//   milliamps per color ... what red, green or blue of one LED draws at
//                           full. WS2812B: about 20.
// This is an estimate, not a measurement: keep your fuses.
const PowerLimit RING_POWER = { 400, 20 };

// How fast flames flicker, in %: 100 = normal, 200 = twice as fast,
// 50 = half as fast
const uint16_t FLICKER_SPEED_PERCENT = 100;
static_assert(FLICKER_SPEED_PERCENT >= 1 && FLICKER_SPEED_PERCENT <= 1000,
              "FLICKER_SPEED_PERCENT goes from 1 to 1000");

// How often the LEDs are updated, in thousandths of a second
const unsigned long FRAME_MS = 30;

// The button
#define BUTTON_PIN NANO_OR_ESP32(2, 10)       // The pin the button is on
const unsigned long LONG_PRESS_MS = 1000;     // How long to hold it (1000 = 1 second)
const unsigned long DEBOUNCE_MS = 40;         // Ignore shorter presses (button noise)

// How long the button's tour of a whole day takes, in seconds
const uint16_t TOUR_SECONDS = 120;

// Remember the flames and lights picked with the button or the web page,
// when unplugged? true = yes, false = no. Uploading a changed sketch
// always goes back to the flames and START_LIGHTS in PART 1.
const bool REMEMBER_CHOICES = true;

// The LED rings
#define COLOR_ORDER GRB     // If red and green look swapped, change to RGB
#define RING1_PIN 6         // The pin for ring 1
#define RING2_PIN 7         // The pin for ring 2
#define RING3_PIN 8         // The pin for ring 3
#define RING4_PIN 9         // The pin for ring 4

// The clock module's pins. A Nano or Uno always uses A4 (SDA) and A5 (SCL);
// an ESP32 can use other pins. Power it from 3.3V on an ESP32.
#define RTC_SDA_PIN NANO_OR_ESP32(A4, 6)
#define RTC_SCL_PIN NANO_OR_ESP32(A5, 7)

// The link's pin on an ESP32, for a clock split over two boards (PART 1).
// A Nano or Uno always uses TX (D1) on the scenes board, and RX (D0) on
// the rings board.
#define LINK_PIN_ESP32 21

// Wi-Fi (PART 1), on an ESP32
#define NETWORK_NAME "SaintSeiya"     // The board's name on your Wi-Fi: http://SaintSeiya.local
#define WIFI_POWER WIFI_POWER_8_5dBm  // How strongly it transmits. An ESP32-C3 Super Mini can't join
                                      // at full power (WIFI_POWER_19_5dBm); others can go up to it.

// The time from the internet (USE_INTERNET_TIME, PART 1): your time
// zone, with its daylight saving rules, between the quotes. Some:
//   "EST5EDT,M3.2.0,M11.1.0" ....... US Eastern
//   "CST6CDT,M3.2.0,M11.1.0" ....... US Central
//   "MST7MDT,M3.2.0,M11.1.0" ....... US Mountain
//   "MST7" ......................... Arizona (no daylight saving)
//   "PST8PDT,M3.2.0,M11.1.0" ....... US Pacific
//   "GMT0BST,M3.5.0/1,M10.5.0" ..... UK
//   "CET-1CEST,M3.5.0,M10.5.0/3" ... Central Europe
//   "CST6" ......................... Mexico City (no daylight saving)
// Others: look up your city in the list at
// https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv
#define TIME_ZONE "CST6CDT,M3.2.0,M11.1.0"
#define TIME_SERVER "pool.ntp.org"    // Where the time comes from

// The scenes' pins, chips and power limits are in Scenes.h

// =====================================================================
//  PART 4: NOTES
// =====================================================================
//
//  CLOCK MODULE NOTES (only if you use one)
//  - The first time it is used, the clock module is set to your
//    computer's time at the moment you upload. Check your computer's
//    clock first.
//  - Its battery keeps the time while the clock is unplugged.
//  - With USE_INTERNET_TIME (PART 1), the internet sets it, daylight
//    saving included. Without it, it does not change for daylight saving
//    time. To set the time again:
//    remove the two slashes from "// #define SET_RTC_NOW" below, upload,
//    then put the slashes back and upload again. (Without the second
//    upload, it goes back to the upload time every time it is plugged in.)
//  - Battery: most blue DS3231 modules are made for a rechargeable
//    LIR2032 battery. A regular CR2032 can leak or overheat in them.
//    Check your module's instructions.
//
// #define SET_RTC_NOW
//
//  - The chip: its name is printed on the module's biggest chip.
//    DS3231 (the most common), DS1307, PCF8523 or PCF8563.
//
#define RTC_CHIP DS3231
//
//  - The DS3231 needs no library: the sketch has its own code for it,
//    which takes far less program space. The other chips need the
//    RTClib library (by Adafruit), installed from the Library Manager.
//    To use RTClib for a DS3231 too, remove the two slashes. (Boards
//    other than an Uno or a Nano, like an ESP32, always use RTClib.)
//
// #define USE_RTCLIB
//
//  WI-FI NOTES (only with USE_WIFI)
//  - Make a tab called secrets.h (the "..." at the right of the tabs,
//    then New Tab) with your Wi-Fi's name and password, and a password
//    you make up for uploads:
//
//      const char *WIFI_NAME = "your Wi-Fi's name";
//      const char *WIFI_PASSWORD = "your Wi-Fi's password";
//      const char *UPLOAD_PASSWORD = "a password for uploads";
//
//    Keep secrets.h to yourself: leave it out when you share the sketch.
//  - Upload over USB once. After that, open http://SaintSeiya.local
//    (NETWORK_NAME, PART 3) in a browser, on a computer or a phone.
//  - The controls: the lights (Normal, Tour, All on, Clock only, All off)
//    and Next flame, like the button. Anyone on your Wi-Fi can use them.
//  - Uploads: "Upload a new sketch" asks for the user name "upload" and
//    your upload password, and shows when the running sketch was
//    uploaded. In the Arduino IDE, Sketch > Export Compiled Binary, then
//    pick FlameClock.ino.bin from the build folder inside the sketch's
//    folder, and press Upload.
//  - Android phones can't open .local names: use the board's address
//    instead, like http://10.0.0.113. The page shows it at the bottom.
//    Reserve that address in your router (a "DHCP reservation"), so it
//    never changes.
//  - Your computer must be on the same network. Only 2.4 GHz Wi-Fi: an
//    ESP32 doesn't see 5 GHz networks.
//
//  TROUBLESHOOTING
//  - Nothing lights up: check the 5V, GND and DIN wires (DIN goes to pin
//    D6 for ring 1). Press the button, in case the clock is off.
//  - The scenes stay dark: press the button until they come back. Clock
//    only and All off turn them off.
//  - Red and green look swapped: change COLOR_ORDER to RGB (PART 3).
//  - The first LED keeps blinking red: the clock module was not found.
//    Check its SDA (A4) and SCL (A5) wires, or put the two slashes back
//    in front of "#define USE_RTC".
//  - The flame starts in the wrong place: see "Finding the top LED"
//    (PART 2).
//  - Holding the button does nothing: hold it a full second.
//  - A flame you changed in PART 1 does not show: the clock remembers
//    the flame picked with the button. Uploading the changed sketch
//    clears that.
//
// =====================================================================
//  PART 5: THE PROGRAM
//  Nothing below this line needs to be changed.
// =====================================================================

// Which job this board does (CLOCK_BOARDS, PART 1)
#if CLOCK_BOARDS == NANO_AND_ESP32
  #define THIS_BOARD NANO_OR_ESP32(RINGS_BOARD, SCENES_BOARD)
#else
  #define THIS_BOARD CLOCK_BOARDS
#endif
#if THIS_BOARD != ONE_BOARD && THIS_BOARD != RINGS_BOARD && THIS_BOARD != SCENES_BOARD
  #error "CLOCK_BOARDS (PART 1) must be ONE_BOARD, NANO_AND_ESP32, RINGS_BOARD or SCENES_BOARD"
#elif THIS_BOARD == RINGS_BOARD
  #pragma message "Building the RINGS BOARD: the rings only (CLOCK_BOARDS, PART 1)"
#elif THIS_BOARD == SCENES_BOARD
  #pragma message "Building the SCENES BOARD: the scenes, the clock module and the button (CLOCK_BOARDS, PART 1)"
#endif

// A clock split over two boards: each one leaves out the other's parts
#if THIS_BOARD == RINGS_BOARD
  #undef USE_DEMO
  #undef USE_SANCTUARY
  #undef USE_ASGARD
  #undef USE_POSEIDON
  #undef USE_HADES
  #undef USE_RTC
  #undef USE_INTERNET_TIME             // The time comes from the scenes board
  #ifndef ARDUINO_ARCH_ESP32
    #undef USE_WIFI                    // A Nano has no Wi-Fi
  #endif
#endif

#include "ClockModule.h"
#include "Link.h"
#include "WebPage.h"
#include "InternetTime.h"

#define MAX_RINGS 4
#define LED_PER_RING 12   // The clock face needs exactly 12 LEDs per ring

const int NUM_CLOCKS = (THIS_BOARD == SCENES_BOARD) ? 0 : sizeof(CLOCKS) / sizeof(CLOCKS[0]);
const int FLAME_COUNT = sizeof(FLAME_LIST) / sizeof(FLAME_LIST[0]);

static_assert(sizeof(CLOCKS) / sizeof(CLOCKS[0]) >= 1 && NUM_CLOCKS <= MAX_RINGS, "CLOCKS must list 1, 2, 3 or 4 rings");
static_assert(FLAME_COUNT >= 1 && FLAME_COUNT <= LED_PER_RING, "FLAME_LIST must hold 1 to 12 flames");


// ---------------------------------------------------------------------
//  Program state
// ---------------------------------------------------------------------
CRGB leds[MAX_RINGS][LED_PER_RING];         // One row of LEDs per ring

// The scenes switched on in Scenes.h: their LEDs, and where each
// one starts in the flicker pattern
#ifdef USE_DEMO
CRGB demoLeds[ledsIn(DEMO_GROUPS)];
const Scene demo(SCENE_GROUPS(DEMO_GROUPS), demoLeds, DEMO, 36000);
static_assert(DEMO.brightnessPercent >= 1 && DEMO.brightnessPercent <= 100, "DEMO (Scenes.h): .brightnessPercent goes from 1 to 100 (a missing one counts as 0)");
static_assert(cycleFitsADay(DEMO_GROUPS, DEMO.lighting), "DEMO (Scenes.h): a cycle can be up to 24 hours. With FILL_AND_EMPTY, the highest hour can be up to 12");
#endif
#ifdef USE_SANCTUARY
CRGB sanctuaryLeds[ledsIn(SANCTUARY_GROUPS)];
const Scene sanctuary(SCENE_GROUPS(SANCTUARY_GROUPS), sanctuaryLeds, SANCTUARY, 4000);
static_assert(SANCTUARY.brightnessPercent >= 1 && SANCTUARY.brightnessPercent <= 100, "SANCTUARY (Scenes.h): .brightnessPercent goes from 1 to 100 (a missing one counts as 0)");
static_assert(cycleFitsADay(SANCTUARY_GROUPS, SANCTUARY.lighting), "SANCTUARY (Scenes.h): a cycle can be up to 24 hours. With FILL_AND_EMPTY, the highest hour can be up to 12");
#endif
#ifdef USE_ASGARD
CRGB asgardLeds[ledsIn(ASGARD_GROUPS)];
const Scene asgard(SCENE_GROUPS(ASGARD_GROUPS), asgardLeds, ASGARD, 12000);
static_assert(ASGARD.brightnessPercent >= 1 && ASGARD.brightnessPercent <= 100, "ASGARD (Scenes.h): .brightnessPercent goes from 1 to 100 (a missing one counts as 0)");
static_assert(cycleFitsADay(ASGARD_GROUPS, ASGARD.lighting), "ASGARD (Scenes.h): a cycle can be up to 24 hours. With FILL_AND_EMPTY, the highest hour can be up to 12");
#endif
#ifdef USE_POSEIDON
CRGB poseidonLeds[ledsIn(POSEIDON_GROUPS)];
const Scene poseidon(SCENE_GROUPS(POSEIDON_GROUPS), poseidonLeds, POSEIDON, 20000);
static_assert(POSEIDON.brightnessPercent >= 1 && POSEIDON.brightnessPercent <= 100, "POSEIDON (Scenes.h): .brightnessPercent goes from 1 to 100 (a missing one counts as 0)");
static_assert(cycleFitsADay(POSEIDON_GROUPS, POSEIDON.lighting), "POSEIDON (Scenes.h): a cycle can be up to 24 hours. With FILL_AND_EMPTY, the highest hour can be up to 12");
#endif
#ifdef USE_HADES
CRGB hadesLeds[ledsIn(HADES_GROUPS)];
const Scene hades(SCENE_GROUPS(HADES_GROUPS), hadesLeds, HADES, 28000);
static_assert(HADES.brightnessPercent >= 1 && HADES.brightnessPercent <= 100, "HADES (Scenes.h): .brightnessPercent goes from 1 to 100 (a missing one counts as 0)");
static_assert(cycleFitsADay(HADES_GROUPS, HADES.lighting), "HADES (Scenes.h): a cycle can be up to 24 hours. With FILL_AND_EMPTY, the highest hour can be up to 12");
#endif

const Scene *const SCENES[] = {
#ifdef USE_DEMO
  &demo,
#endif
#ifdef USE_SANCTUARY
  &sanctuary,
#endif
#ifdef USE_ASGARD
  &asgard,
#endif
#ifdef USE_POSEIDON
  &poseidon,
#endif
#ifdef USE_HADES
  &hades,
#endif
  nullptr   // The end of the list
};
const int NUM_SCENES = sizeof(SCENES) / sizeof(SCENES[0]) - 1;

// Where each ring's and each scene's colors are sent (set up in setup())
CLEDController *ringOutputs[MAX_RINGS];
CLEDController *sceneOutputs[NUM_SCENES > 0 ? NUM_SCENES : 1];

// Each pin can do only one job. With two chains on one pin, only one of
// them would light, so the sketch doesn't compile if two share a pin.
const uint8_t UNUSED_PIN = 255;    // A ring that isn't in CLOCKS
const uint8_t LINK_PIN = NANO_OR_ESP32(THIS_BOARD == SCENES_BOARD ? 1 : 0, LINK_PIN_ESP32);
constexpr uint8_t PINS_IN_USE[] = {
  THIS_BOARD != RINGS_BOARD ? BUTTON_PIN : UNUSED_PIN,
  THIS_BOARD != ONE_BOARD ? LINK_PIN : UNUSED_PIN,
  NUM_CLOCKS >= 1 ? RING1_PIN : UNUSED_PIN,
  NUM_CLOCKS >= 2 ? RING2_PIN : UNUSED_PIN,
  NUM_CLOCKS >= 3 ? RING3_PIN : UNUSED_PIN,
  NUM_CLOCKS >= 4 ? RING4_PIN : UNUSED_PIN,
#ifdef USE_RTC
  RTC_SDA_PIN, RTC_SCL_PIN,
#endif
#ifdef USE_DEMO
  DEMO_PIN,
#endif
#ifdef USE_SANCTUARY
  SANCTUARY_PIN,
#endif
#ifdef USE_ASGARD
  ASGARD_PIN,
#endif
#ifdef USE_POSEIDON
  POSEIDON_PIN,
#endif
#ifdef USE_HADES
  HADES_PIN,
#endif
};
constexpr int timesUsed(uint8_t pin, size_t from = 0) {
  return from == sizeof(PINS_IN_USE) ? 0 : (PINS_IN_USE[from] == pin) + timesUsed(pin, from + 1);
}
static_assert(NUM_CLOCKS < 1 || timesUsed(RING1_PIN) == 1, "RING1_PIN (PART 3) shares its pin with the button, another ring or a scene");
static_assert(NUM_CLOCKS < 2 || timesUsed(RING2_PIN) == 1, "RING2_PIN (PART 3) shares its pin with the button, another ring or a scene");
static_assert(NUM_CLOCKS < 3 || timesUsed(RING3_PIN) == 1, "RING3_PIN (PART 3) shares its pin with the button, another ring or a scene");
static_assert(NUM_CLOCKS < 4 || timesUsed(RING4_PIN) == 1, "RING4_PIN (PART 3) shares its pin with the button, another ring or a scene");
#ifdef USE_DEMO
static_assert(timesUsed(DEMO_PIN) == 1, "DEMO_PIN (Scenes.h) shares its pin with a ring, the button, the clock module or another scene");
#endif
#ifdef USE_SANCTUARY
static_assert(timesUsed(SANCTUARY_PIN) == 1, "SANCTUARY_PIN (Scenes.h) shares its pin with a ring, the button, the clock module or another scene");
#endif
#ifdef USE_ASGARD
static_assert(timesUsed(ASGARD_PIN) == 1, "ASGARD_PIN (Scenes.h) shares its pin with a ring, the button, the clock module or another scene");
#endif
#ifdef USE_POSEIDON
static_assert(timesUsed(POSEIDON_PIN) == 1, "POSEIDON_PIN (Scenes.h) shares its pin with a ring, the button, the clock module or another scene");
#endif
#ifdef USE_HADES
static_assert(timesUsed(HADES_PIN) == 1, "HADES_PIN (Scenes.h) shares its pin with a ring, the button, the clock module or another scene");
#endif

static_assert(NIGHT_PERCENT <= 100, "NIGHT_PERCENT (PART 1) goes up to 100");
static_assert(START_LIGHTS < LIGHTS_COUNT && START_LIGHTS != LIGHTS_TOUR,
              "START_LIGHTS (PART 1) must be LIGHTS_NORMAL, LIGHTS_ALL_ON, LIGHTS_CLOCK_ONLY or LIGHTS_ALL_OFF");
static_assert(TOUR_SECONDS >= 1, "TOUR_SECONDS (PART 3) must be at least 1");
const uint32_t TOUR_MS = TOUR_SECONDS * 1000UL;

// The two flames each ring shows right now. They start as written in
// PART 1, and the long press changes them.
const Look *currentFlame[MAX_RINGS][2];

Lights lights = LIGHTS_ALL_OFF;             // What the button picked (setup picks the first)
Lights savedLights = START_LIGHTS;          // The lights to come back to: all but the tour
unsigned long tourStart = 0;                // When the tour started (millis)

uint32_t countedTime = START_TIME % DAY_MS; // Time counted without an RTC (ms since midnight)
unsigned long lastTick = 0;                 // When countedTime was last moved on

uint8_t flameSteps = 0;                     // Long presses so far: sent to the rings board, or heard from the scenes board
uint32_t linkTime = 0;                      // The last time heard from the scenes board
unsigned long linkAt = 0;                   // When it was heard (millis)
bool linkHeard = false;                     // Has the scenes board been heard yet?

bool buttonDown = false;                    // Is the button being held?
bool longPressDone = false;                 // Was the flame already changed during this hold?
unsigned long pressStartTime = 0;           // When the current press started

// ---------------------------------------------------------------------
//  TIME: milliseconds since midnight
// ---------------------------------------------------------------------
#ifdef USE_RTC
// Real time from the RTC. The RTC only counts whole seconds, so the
// Arduino's own timer fills in the part of a second to keep fades smooth.
uint32_t rtcTimeOfDay() {
  static uint8_t lastSecond = 255;
  static unsigned long secondStarted = 0;
  static ClockTime t = { 0, 0, 0 };
  clockModuleTime(t);                              // A failed read keeps the last time
  if (t.second != lastSecond) {
    lastSecond = t.second;
    secondStarted = millis();
  }
  unsigned long partOfSecond = millis() - secondStarted;
  if (partOfSecond > 999) partOfSecond = 999;
  return (t.hour * 3600UL + t.minute * 60UL + t.second) * 1000UL + partOfSecond;
}
#endif

uint32_t timeOfDay() {
  if (BEHAVIOR == MODE_FREEZE) return FREEZE_TIME % DAY_MS;
  if (THIS_BOARD == RINGS_BOARD && linkHeard) {   // The scenes board's time, moved on since it came
    uint32_t speed = (BEHAVIOR == MODE_ACCELERATED) ? ACCELERATED_SPEED : 1;
    return (linkTime + (millis() - linkAt) * speed) % DAY_MS;
  }
#ifdef USE_INTERNET_TIME
  struct tm local;
  uint16_t ms;
  if (BEHAVIOR != MODE_ACCELERATED && internetLocalTime(local, ms)) {
    return ((local.tm_hour * 60UL + local.tm_min) * 60UL + local.tm_sec) * 1000UL + ms;
  }
#endif
#ifdef USE_RTC
  if (BEHAVIOR != MODE_ACCELERATED) return rtcTimeOfDay();
#endif
  // No RTC (or accelerated): move the counted time on by the time passed
  unsigned long now = millis();
  uint32_t speed = (BEHAVIOR == MODE_ACCELERATED) ? ACCELERATED_SPEED : 1;
  countedTime = (countedTime + (now - lastTick) * speed) % DAY_MS;
  lastTick = now;
  return countedTime;
}

// Where timeOfDay() takes the time from, for the web page
const char *timeSource() {
  if (BEHAVIOR != MODE_REGULAR) return "a test mode (BEHAVIOR, PART 2)";
  if (THIS_BOARD == RINGS_BOARD) return linkHeard ? "the scenes board" : "its own count, until the scenes board is heard";
#ifdef USE_INTERNET_TIME
  struct tm local;
  uint16_t ms;
  if (internetLocalTime(local, ms)) return "the internet";
#endif
#ifdef USE_RTC
  return "the clock module";
#else
  return "its own count since it started (no clock module)";
#endif
}

#ifdef USE_INTERNET_TIME
// Sets the clock module to the internet's time, after each sync
void keepClockModuleSet() {
#ifdef USE_RTC
  struct tm local;
  uint16_t ms;
  if (internetLocalTime(local, ms)) {
    setClockModuleTime(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                       local.tm_hour, local.tm_min, local.tm_sec);
  }
#endif
}
#endif

// Length of one step (one LED) in milliseconds
uint32_t stepLength(Unit unit) {
  switch (unit) {
    case SHOW_MINUTES: return 5UL * 60 * 1000;    // 5 minutes
    case SHOW_SECONDS: return 5UL * 1000;         // 5 seconds
    default:           return 60UL * 60 * 1000;   // 1 hour
  }
}

// Where a ring's flame is at a time of day:
//   pass: 0 = 1st flame, 1 = 2nd flame
//   position: 0 to 11, the place on the clock face (0 = 12 o'clock)
//   progress: 0.0 when the flame arrives on the LED, up to 1.0 when it leaves
void findFlame(int ring, uint32_t ms, int &pass, int &position, float &progress) {
  uint32_t step = stepLength(CLOCKS[ring].unit);
  uint32_t inTwoLaps = ms % (step * 2 * LED_PER_RING);
  int stepNumber = inTwoLaps / step;
  pass = stepNumber / LED_PER_RING;
  position = stepNumber % LED_PER_RING;
  progress = (float)(inTwoLaps % step) / (float)step;
}

// Turns a place on the clock face (0 = 12 o'clock) into the LED's number
// on the ring, starting from the ring's top LED
int ringLed(int ring, int position) {
  return (CLOCKS[ring].topLed + LED_PER_RING - 1 + position) % LED_PER_RING;
}

// ---------------------------------------------------------------------
//  SHOWING THE LEDS
// ---------------------------------------------------------------------
// Sends the colors to the LEDs. The rings and each scene are dimmed as
// they are sent, in one step: by their own brightness, the night (set
// with FastLED.setBrightness()), and, if needed, their power supply's
// limit. Their colors are left as drawn, so fades stay smooth.
void showLeds() {
  uint8_t ringScale = powerScale(leds[0], NUM_CLOCKS * LED_PER_RING, RING_POWER, RING_BRIGHTNESS_PERCENT * 255 / 100);
  for (int ring = 0; ring < NUM_CLOCKS; ring++) {
    ringOutputs[ring]->setCorrection(CRGB(ringScale, ringScale, ringScale));
  }
  for (int i = 0; i < NUM_SCENES; i++) {
    const Scene &scene = *SCENES[i];
    uint8_t scale = powerScale(scene.leds, scene.ledCount, scene.power, scene.brightness);
    sceneOutputs[i]->setCorrection(CRGB(scale, scale, scale));
  }
  FastLED.show();
}

// ---------------------------------------------------------------------
//  DRAWING ONE RING
// ---------------------------------------------------------------------
#ifdef PRINT_TO_SERIAL
// Prints the time and ring 1's flame color (before flicker) about once per second
void printFlame(uint32_t ms, int pass, int position, CRGB c) {
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint < 1000) return;
  lastPrint = millis();
  uint32_t seconds = ms / 1000;
  int parts[3] = { (int)(seconds / 3600), (int)(seconds / 60 % 60), (int)(seconds % 60) };
  Serial.print(F("time "));
  for (int i = 0; i < 3; i++) {
    if (i > 0) Serial.print(':');
    if (parts[i] < 10) Serial.print('0');
    Serial.print(parts[i]);
  }
  Serial.print(pass == 0 ? F("  1st flame") : F("  2nd flame"));
  Serial.print(F(" at "));
  Serial.print(position == 0 ? 12 : position);
  Serial.print(F(" o'clock  RGB = "));
  Serial.print(c.r);
  Serial.print(F(", "));
  Serial.print(c.g);
  Serial.print(F(", "));
  Serial.println(c.b);
}
#endif

// One flame moves around the ring:
//   Behind the flame: its own trail (the last color of its list).
//   Ahead of the flame: the trail the other flame left on its lap.
//   The flame itself fades in from that old trail through its color
//   list, and ends on its own trail.
// steady = true turns the flicker (and a failing look's dropouts) off.
void drawClock(int ring, uint32_t ms, bool steady) {
  int pass, flamePosition;
  float progress;
  findFlame(ring, ms, pass, flamePosition, progress);
  const Look &now = *currentFlame[ring][pass];          // The flame moving now
  const Look &before = *currentFlame[ring][1 - pass];   // The flame of the last lap

  uint16_t ringSpot = ring * 523;                       // A failing flame fails the whole ring at once
  for (int position = 0; position < LED_PER_RING; position++) {
    uint16_t spot = position * 97 + ringSpot;           // The LED's place in the flicker pattern
    CRGB color;
    if (position < flamePosition) {                     // Behind: this flame's trail
      color = drawLook(now, now, 1.0f, position, LED_PER_RING, spot, ringSpot, steady);
    } else if (position > flamePosition) {              // Ahead: the last lap's trail
      color = drawLook(before, before, 1.0f, position, LED_PER_RING, spot, ringSpot, steady);
    } else {                                            // The flame, taking over from the old trail
      color = drawLook(now, before, progress, position, LED_PER_RING, spot, ringSpot, steady);
#ifdef PRINT_TO_SERIAL
      if (ring == 0) {
        printFlame(ms, pass, position, drawLook(now, before, progress, position, LED_PER_RING, spot, ringSpot, true));
      }
#endif
    }
    leds[ring][ringLed(ring, position)] = color;
  }
}

// MODE_COLOR_TEST: 12 = 1st flame, 1-5 = 2nd trail, 6 = 2nd flame, 7-11 = 1st trail
// (the flame is the first color of its list, the trail the last)
void drawColorTest(int ring) {
  const Look &first = *currentFlame[ring][0];
  const Look &second = *currentFlame[ring][1];
  for (int position = 0; position < LED_PER_RING; position++) {
    CRGB color;
    if (position == 0)      color = firstColor(first, position, LED_PER_RING);
    else if (position < 6)  color = endColor(second, position, LED_PER_RING);
    else if (position == 6) color = firstColor(second, position, LED_PER_RING);
    else                    color = endColor(first, position, LED_PER_RING);
    leds[ring][ringLed(ring, position)] = color;
  }
}

// ---------------------------------------------------------------------
//  THE TOUR: a whole day, from midnight, in TOUR_SECONDS
// ---------------------------------------------------------------------
const uint32_t TOUR_SPEED = DAY_MS / TOUR_MS;   // How much faster than real time (720 for 2 minutes)

void startTour() {
  tourStart = millis();
}

// The time of day the tour shows
uint32_t tourTime() {
  uint32_t into = millis() - tourStart;
  if (into >= TOUR_MS) into = TOUR_MS - 1;      // The last moment, until the tour ends
  return into * TOUR_SPEED;
}

// The time a ring shows: during the tour, hours rings go round the
// day with the scenes. Minutes and seconds rings keep the time.
uint32_t ringTime(int ring, uint32_t ms) {
  if (lights != LIGHTS_TOUR || CLOCKS[ring].unit != SHOW_HOURS) return ms;
  return tourTime();
}

// The time a scene shows, and how much faster than real time it runs
uint32_t sceneTime(const Scene &, uint32_t ms, uint32_t &speed) {
  if (lights != LIGHTS_TOUR) return ms;
  speed = TOUR_SPEED;
  return tourTime();
}

// ---------------------------------------------------------------------
//  NIGHT: dimmer from NIGHT_START to MORNING_START (PART 1)
// ---------------------------------------------------------------------
const uint32_t NIGHT_FADE_MS = 30UL * 60 * 1000;   // Half an hour to dim, and to brighten

// How much of the night it is at time of day 'ms', from 0 (day) to 255
// (night): it dims over the half hour after NIGHT_START, and brightens
// over the half hour before MORNING_START
uint8_t nightLevel(uint32_t ms) {
  uint32_t length = (MORNING_START % DAY_MS + DAY_MS - NIGHT_START % DAY_MS) % DAY_MS;
  uint32_t since = (ms % DAY_MS + DAY_MS - NIGHT_START % DAY_MS) % DAY_MS;
  if (since >= length) return 0;                   // Day
  uint32_t edge = (since < length - since) ? since : length - since;
  return edge >= NIGHT_FADE_MS ? 255 : edge * 255 / NIGHT_FADE_MS;
}

// How much of their own brightness the LEDs keep, for a night level
// (0 = day, 255 = night): 255 by day, NIGHT_PERCENT of it at night
uint8_t nightBrightness(uint8_t level) {
  uint16_t night = (255 * NIGHT_PERCENT + 50) / 100;
  return 255 - (uint32_t)(255 - night) * level / 255;
}

// Draws every ring and every scene
void updateDisplay() {
  if (lights == LIGHTS_TOUR && millis() - tourStart >= TOUR_MS) lights = savedLights;    // The tour is over: back
  uint32_t ms = timeOfDay();
  for (int ring = 0; ring < NUM_CLOCKS; ring++) {
    if (BEHAVIOR == MODE_COLOR_TEST) drawColorTest(ring);
    else drawClock(ring, ringTime(ring, ms), BEHAVIOR == MODE_FREEZE);   // No flicker while frozen
  }
  for (int i = 0; i < NUM_SCENES; i++) {
    const Scene &scene = *SCENES[i];
    if (lights == LIGHTS_CLOCK_ONLY) {
      for (uint16_t led = 0; led < scene.ledCount; led++) scene.leds[led] = CRGB(0, 0, 0);
      continue;
    }
    uint32_t speed = (BEHAVIOR == MODE_ACCELERATED) ? ACCELERATED_SPEED : 1;
    uint32_t at = sceneTime(scene, ms, speed);
    drawScene(scene, at, speed, BEHAVIOR == MODE_FREEZE, BEHAVIOR == MODE_COLOR_TEST,
              lights == LIGHTS_ALL_ON);
  }
  bool colorCheck = (BEHAVIOR == MODE_COLOR_TEST || BEHAVIOR == MODE_FREEZE);   // Never dimmed
  FastLED.setBrightness(nightBrightness(colorCheck ? 0 : nightLevel(ms)));
  showLeds();
}

void clearDisplay() {
  FastLED.clear();
  FastLED.show();
}

#ifdef USE_RTC
// Waits. With Wi-Fi, the upload page still answers meanwhile.
void waitTakingUploads(unsigned long ms) {
#ifdef USE_WIFI
  unsigned long start = millis();
  while (millis() - start < ms) {
    wifiLoop();
    delay(1);
  }
#else
  delay(ms);
#endif
}

// Blinks the first LED red forever, to tell you the RTC was not found:
// ring 1's, or on a scenes board the first scene's. With Wi-Fi, it still
// takes uploads, so a fix can be uploaded from afar.
void showRtcError() {
#ifdef USE_WIFI
  pageProblem = "The clock module wasn't found: check its wires (SDA, SCL, power), "
                "or upload a sketch without USE_RTC. The first LED blinks red meanwhile.";
#endif
  CRGB &led = (NUM_CLOCKS > 0 || NUM_SCENES == 0) ? leds[0][0] : SCENES[0]->leds[0];
  while (true) {
    led = CRGB::Red;
    showLeds();
    waitTakingUploads(300);
    led = CRGB::Black;
    showLeds();
    waitTakingUploads(300);
  }
}
#endif

// ---------------------------------------------------------------------
//  REMEMBERING THE BUTTON'S CHOICES
// ---------------------------------------------------------------------
// The choices are stored in the Arduino's EEPROM memory, which keeps its
// contents without power. A number made from the upload time is stored
// with them, so a new upload starts again from the flames in PART 1, and
// from Normal.
struct SavedChoice {
  uint16_t uploadId;
  uint8_t flameNumber[MAX_RINGS][2];   // Place in FLAME_LIST, 255 = as written in PART 1
  uint8_t lights;                      // All but LIGHTS_TOUR
};

uint16_t uploadId() {
  const char *text = __DATE__ __TIME__;
  uint16_t id = 0;
  while (*text) id = id * 31 + *text++;
  return id;
}

// A flame's place in FLAME_LIST (0 = first), or -1 if it is not in the list
int flameNumber(const Look *flame) {
  for (int i = 0; i < FLAME_COUNT; i++) {
    if (FLAME_LIST[i] == flame) return i;
  }
  return -1;
}

void saveChoice() {
  if (!REMEMBER_CHOICES) return;
  SavedChoice saved;
  saved.uploadId = uploadId();
  for (int ring = 0; ring < MAX_RINGS; ring++) {
    for (int pass = 0; pass < 2; pass++) {
      saved.flameNumber[ring][pass] = (ring < NUM_CLOCKS) ? (uint8_t)flameNumber(currentFlame[ring][pass]) : 255;
    }
  }
  saved.lights = savedLights;
  EEPROM.put(0, saved);   // Only writes the bytes that changed
#ifdef ARDUINO_ARCH_ESP32
  EEPROM.commit();
#endif
}

void loadChoice() {
  if (!REMEMBER_CHOICES) return;
  SavedChoice saved;
  EEPROM.get(0, saved);
  if (saved.uploadId != uploadId()) return;   // New upload: keep the flames from PART 1, and Normal
  for (int ring = 0; ring < NUM_CLOCKS; ring++) {
    for (int pass = 0; pass < 2; pass++) {
      uint8_t number = saved.flameNumber[ring][pass];
      if (number < FLAME_COUNT) currentFlame[ring][pass] = FLAME_LIST[number];
    }
  }
  if (saved.lights < LIGHTS_COUNT && saved.lights != LIGHTS_TOUR) savedLights = (Lights)saved.lights;
}

// ---------------------------------------------------------------------
//  LONG PRESS: next flame
// ---------------------------------------------------------------------
// Blinks each ring's flame number twice, like the hours on a clock:
// flame 3 lights the LEDs at 1, 2 and 3 o'clock, in that flame's color.
void showFlameNumbers(const Look *const flame[], const int number[]) {
  for (int blink = 0; blink < 2; blink++) {
    FastLED.clear();
    for (int ring = 0; ring < NUM_CLOCKS; ring++) {
      for (int hour = 1; hour <= number[ring]; hour++) {
        int position = hour % LED_PER_RING;
        leds[ring][ringLed(ring, position)] = firstColor(*flame[ring], position, LED_PER_RING);
      }
    }
    showLeds();
    delay(400);
    clearDisplay();
    delay(200);
  }
}

// The flame moving right now on each ring becomes the next one in FLAME_LIST
void nextFlame() {
  flameSteps = nextFlameStep(flameSteps);          // A scenes board sends it on to the rings board
  if (NUM_CLOCKS == 0) return;
  uint32_t ms = timeOfDay();
  const Look *shown[MAX_RINGS];
  int number[MAX_RINGS];
  for (int ring = 0; ring < NUM_CLOCKS; ring++) {
    int pass, position;
    float progress;
    findFlame(ring, ringTime(ring, ms), pass, position, progress);   // The flame on show, in the tour too
    int next = (flameNumber(currentFlame[ring][pass]) + 1) % FLAME_COUNT;
    currentFlame[ring][pass] = FLAME_LIST[next];
    shown[ring] = FLAME_LIST[next];
    number[ring] = next + 1;
  }
  saveChoice();
  showFlameNumbers(shown, number);
}

// ---------------------------------------------------------------------
//  BUTTON: short press = next lights, long press = next flame
// ---------------------------------------------------------------------
// Changes the lights, from the button or the web page
void pickLights(Lights picked) {
  lights = picked;
  if (lights == LIGHTS_TOUR) startTour();
  if (lights == LIGHTS_ALL_OFF) clearDisplay();
  if (lights != LIGHTS_TOUR) {
    savedLights = lights;                          // Remembered when unplugged
    saveChoice();
  }
}

void nextLightsPressed() {
  pickLights(nextLights(lights, NUM_SCENES > 0));
}

// The next flame, from the button, the web page or the link
void nextFlamePicked() {
  nextFlame();
  if (lights == LIGHTS_ALL_OFF) clearDisplay();
}

void handleButton() {
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);
  unsigned long now = millis();

  if (pressed && !buttonDown) {                    // Button was just pressed
    buttonDown = true;
    longPressDone = false;
    pressStartTime = now;
  }
  else if (pressed && buttonDown && !longPressDone && now - pressStartTime >= LONG_PRESS_MS) {
    longPressDone = true;                          // Held long enough: next flame
    nextFlamePicked();
  }
  else if (!pressed && buttonDown) {               // Button was released
    buttonDown = false;
    if (!longPressDone && now - pressStartTime >= DEBOUNCE_MS) {
      nextLightsPressed();                         // Short press: the next lights
    }
  }
}

// ---------------------------------------------------------------------
//  THE LINK: a clock split over two boards (Link.h)
// ---------------------------------------------------------------------
#ifdef ARDUINO_ARCH_ESP32
  #define LINK_PORT Serial1
#else
  #define LINK_PORT Serial
#endif

#if THIS_BOARD == SCENES_BOARD
// Scenes board: sends the time and the button's choices
void sendLink() {
  static unsigned long lastSent = 0;
  static Lights lastLights = LIGHTS_ALL_OFF;
  static uint8_t lastSteps = 0;
  unsigned long now = millis();
  if (now - lastSent < LINK_EVERY_MS && lights == lastLights && flameSteps == lastSteps) return;
  lastSent = now;
  lastLights = lights;
  lastSteps = flameSteps;
  LinkMessage m;
  m.time = timeOfDay();
  m.lights = lights;
  m.tourMs = (lights == LIGHTS_TOUR) ? now - tourStart : 0;
  m.flameSteps = flameSteps;
  uint8_t bytes[LINK_SIZE];
  linkPack(m, bytes);
  LINK_PORT.write(bytes, LINK_SIZE);
}
#endif

#if THIS_BOARD == RINGS_BOARD
// Rings board: takes the time and the button's choices
void readLink() {
  static LinkReader reader;
  static LinkFollower follower;
  LinkMessage m;
  while (LINK_PORT.available()) {
    if (!reader.feed(LINK_PORT.read(), m, DAY_MS, LIGHTS_COUNT)) continue;
    if (!follower.confirm(m, DAY_MS)) continue;    // Only when it agrees with the message before it
    linkTime = m.time;
    linkAt = millis();
    if (m.lights == LIGHTS_TOUR) tourStart = linkAt - m.tourMs;   // In step with the scenes board's tour
    if (m.lights != lights) {
      lights = (Lights)m.lights;
      if (lights == LIGHTS_ALL_OFF) clearDisplay();
    }
    if (linkHeard && isNewLongPress(m.flameSteps, flameSteps)) nextFlamePicked();
    flameSteps = m.flameSteps;
    linkHeard = true;
  }
}
#endif

// ---------------------------------------------------------------------
//  ARDUINO SETUP AND LOOP
// ---------------------------------------------------------------------
void setup() {
#ifdef PRINT_TO_SERIAL
  Serial.begin(115200);
#endif
#ifdef ARDUINO_ARCH_ESP32
  EEPROM.begin(sizeof(SavedChoice));
#endif
#if THIS_BOARD == SCENES_BOARD && defined(ARDUINO_ARCH_ESP32)
  Serial1.begin(LINK_BAUD, SERIAL_8N1, -1, LINK_PIN);
#elif THIS_BOARD == RINGS_BOARD && defined(ARDUINO_ARCH_ESP32)
  Serial1.begin(LINK_BAUD, SERIAL_8N1, LINK_PIN, -1);
#elif THIS_BOARD != ONE_BOARD
  Serial.begin(LINK_BAUD);
  if (THIS_BOARD == RINGS_BOARD) pinMode(0, INPUT_PULLUP);   // RX stays high between the link's zeros
#endif

  // One data pin per ring
  if (NUM_CLOCKS >= 1) ringOutputs[0] = &FastLED.addLeds<WS2812B, RING1_PIN, COLOR_ORDER>(leds[0], LED_PER_RING);
  if (NUM_CLOCKS >= 2) ringOutputs[1] = &FastLED.addLeds<WS2812B, RING2_PIN, COLOR_ORDER>(leds[1], LED_PER_RING);
  if (NUM_CLOCKS >= 3) ringOutputs[2] = &FastLED.addLeds<WS2812B, RING3_PIN, COLOR_ORDER>(leds[2], LED_PER_RING);
  if (NUM_CLOCKS >= 4) ringOutputs[3] = &FastLED.addLeds<WS2812B, RING4_PIN, COLOR_ORDER>(leds[3], LED_PER_RING);
  // One data pin per scene, in the order of SCENES
  int scene = 0;
#ifdef USE_DEMO
  sceneOutputs[scene++] = &FastLED.addLeds<DEMO_CHIP, DEMO_PIN, DEMO_ORDER>(demoLeds, demo.ledCount);
#endif
#ifdef USE_SANCTUARY
  sceneOutputs[scene++] = &FastLED.addLeds<SANCTUARY_CHIP, SANCTUARY_PIN, SANCTUARY_ORDER>(sanctuaryLeds, sanctuary.ledCount);
#endif
#ifdef USE_ASGARD
  sceneOutputs[scene++] = &FastLED.addLeds<ASGARD_CHIP, ASGARD_PIN, ASGARD_ORDER>(asgardLeds, asgard.ledCount);
#endif
#ifdef USE_POSEIDON
  sceneOutputs[scene++] = &FastLED.addLeds<POSEIDON_CHIP, POSEIDON_PIN, POSEIDON_ORDER>(poseidonLeds, poseidon.ledCount);
#endif
#ifdef USE_HADES
  sceneOutputs[scene++] = &FastLED.addLeds<HADES_CHIP, HADES_PIN, HADES_ORDER>(hadesLeds, hades.ledCount);
#endif
  (void)scene;                                     // Unused without scenes
  FastLED.setBrightness(255);                      // Day: each set of LEDs at its own brightness
#ifdef USE_WIFI
  wifiBegin(clearDisplay, NUM_SCENES > 0, NUM_CLOCKS > 0 || THIS_BOARD == SCENES_BOARD);   // Dark while an upload arrives
#endif

#ifdef USE_RTC
  if (!clockModuleBegin()) {
    showRtcError();                                // RTC not found
  }
#ifdef SET_RTC_NOW
  setClockModuleToUploadTime();                    // Set to the upload time
#else
  if (clockModuleLostTime()) {
    setClockModuleToUploadTime();                  // First start, or its battery ran out: set to the upload time
  }
#endif
#endif

  // Start with the flames written in PART 1, then any saved button choice
  for (int ring = 0; ring < NUM_CLOCKS; ring++) {
    currentFlame[ring][0] = CLOCKS[ring].flame[0];
    currentFlame[ring][1] = CLOCKS[ring].flame[1];
  }
  loadChoice();
  if (NUM_SCENES == 0 && (savedLights == LIGHTS_ALL_ON || savedLights == LIGHTS_CLOCK_ONLY)) {
    savedLights = LIGHTS_NORMAL;                   // Those need scenes
  }
  lights = savedLights;

  if (THIS_BOARD != RINGS_BOARD) pinMode(BUTTON_PIN, INPUT_PULLUP);   // Button input with internal pull-up
  lastTick = millis();
  clearDisplay();
}

void loop() {
#ifdef USE_WIFI
  wifiLoop();
#endif
#ifdef USE_INTERNET_TIME
  if (internetTimeLoop()) keepClockModuleSet();    // A sync just came in
#endif
#if THIS_BOARD == RINGS_BOARD
  readLink();                                      // The button is on the scenes board
#else
  handleButton();
#endif
#if THIS_BOARD == SCENES_BOARD
  sendLink();
#endif

  // A new frame every FRAME_MS, however long drawing it takes. If drawing
  // takes longer than that, the next frame starts right away.
  static unsigned long frameStart = 0;
  unsigned long now = millis();
  if (now - frameStart < FRAME_MS) return;         // Not time yet
  frameStart = (now - frameStart < 2 * FRAME_MS) ? frameStart + FRAME_MS : now;

  if (lights != LIGHTS_ALL_OFF) {
    updateDisplay();                               // Redraw every frame so flames keep flickering
  }
}
