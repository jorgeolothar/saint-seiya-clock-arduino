# 🔥 Flame Clock for the Saint Seiya Zodiac Clock Tower

[🧩 **View the 3D Model on MakerWorld**](https://makerworld.com/en/models/930419-saint-seiya-clock?from=search#profileId-1965434)

## ✨ What It Does

Click below for video:

[![Saint Seiya Clock Arduino](https://img.youtube.com/vi/aKjive5c41w/0.jpg)](https://www.youtube.com/watch?v=aKjive5c41w)

Each ring of 12 LEDs is a **clock face**. A flickering **"flame"** moves around it, one LED at a time.

Each ring can show something different:

| Ring shows | One LED per | 1st flame | 2nd flame |
|---|---|---|---|
| 🕐 **Hours** | hour | 🌙 midnight → noon | ☀️ noon → midnight |
| ⏱️ **Minutes** | 5 minutes | even hours (12, 2, 4 …) | odd hours |
| ⏲️ **Seconds** | 5 seconds | even minutes | odd minutes |

The flame goes around the ring twice, with a different flame each time.

### 🕯️ How a flame moves

When the flame reaches an LED, it slowly lights up. Halfway through, it's at full flame. Then it fades into its **trail**, the color it leaves behind, and moves on to the next LED.

| Arrives | | Halfway | | Leaves |
|:---:|:---:|:---:|:---:|:---:|
| ⬛ | 🔸 | 🔥 | 🔸 | 🟥 |
| old color | fading in | full flame | fading out | trail |

A **black trail** leaves the ring dark behind the flame.

That's how most of the built-in flames work. Some differ: `SPARK` flashes on at once, and flames you make can have more colors (see [Making your own flame](#️-making-your-own-flame)).

## 🏛️ The Sanctuary Fire Clock (the default)

> The clock from the **Sanctuary chapter**: twelve blue flames that burn out one per hour while the Bronze Saints race through the twelve zodiac temples.

This is how the hours ring is set up when you first upload the sketch:

```cpp
{ SHOW_HOURS, COOL, EMBER, 1 },
```

### 🌙 Morning (midnight → noon): the flames are lit

A white flame lights one blue flame per hour. By noon, all twelve are burning.

At about 9:30 in the morning:

| 12 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🔥 | ⬛ | ⬛ |

### ☀️ Afternoon (noon → midnight): the countdown

Every hour, one blue flame flares up and burns out. By midnight the ring is dark, and the morning lights it again.

At about 3:30 in the afternoon:

| 12 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| ⬛ | ⬛ | ⬛ | 🔥 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 | 🟦 |

- ⬛ **Behind the flame:** the flames that have burned out.
- 🔥 **The flame:** the one burning out right now, on the 3 o'clock LED.
- 🟦 **Ahead of the flame:** the blue flames still burning.

> 🟧 The orange glow as each flame burns out is an extra touch, not from the series. For an all-blue countdown, change `DEEP_ORANGE` to `ICE_BLUE` in the `EMBER_COLORS` line of `Flames.h`.

## 🔘 Button Controls

<details>
<summary>Show the button controls</summary>

- **Short press** → turns the clock **on or off**. With [scenes](SCENES.md), it moves to the next of these, then back to the first:

  | | Rings | Scenes |
  |---|---|---|
  | **Normal** | The time | Each group in its hour |
  | **Tour** | Hours rings go round a whole day in 2 minutes, from midnight: they light up, then count down | The scenes run through the same day with them. Then back to the lights before it, by itself |
  | **All on** | The time | Every group on |
  | **Clock only** | The time | Off |
  | **All off** | Off | Off |

- **Hold for 1 second** → changes the flame you see moving to the **next flame**.
  - Each ring shows the new flame's number like the hours on a clock: flame 3 lights the LEDs at 1, 2 and 3 o'clock.
  - Hold again for the next one.
- The clock remembers the flame and the lights (all but the tour), even when unplugged. The tour's length is `TOUR_SECONDS` in **PART 3** (120 as the sketch comes).

**No button?** The lights start as `START_LIGHTS` in **PART 1**: `LIGHTS_NORMAL`, `LIGHTS_ALL_ON` (every scene group on, handy for checking the wiring), `LIGHTS_CLOCK_ONLY` or `LIGHTS_ALL_OFF`. On an ESP32 with Wi-Fi, a [web page](#-wi-fi-controls-and-uploads-optional) has the same controls, for any phone or computer on your Wi-Fi.

</details>

## 🚀 Getting Started

1. Download the **[FlameClock](FlameClock/)** folder. Keep its files together:

   | File | What's in it |
   |---|---|
   | [FlameClock.ino](FlameClock/FlameClock.ino) | Your clocks and settings. Open this one. |
   | [Flames.h](FlameClock/Flames.h) | The clock's flames. |
   | [Colors.h](FlameClock/Colors.h) | The named colors the flames use. |
   | [Scenes.h](FlameClock/Scenes.h), [SceneLooks.h](FlameClock/SceneLooks.h) | Optional scenes, switched off. See [SCENES.md](SCENES.md). |
   | [LookTypes.h](FlameClock/LookTypes.h), [ClockTypes.h](FlameClock/ClockTypes.h), [SceneTypes.h](FlameClock/SceneTypes.h), [Effects.h](FlameClock/Effects.h), [SceneDriver.h](FlameClock/SceneDriver.h), [Power.h](FlameClock/Power.h), [ClockModule.h](FlameClock/ClockModule.h), [Link.h](FlameClock/Link.h), [WebPage.h](FlameClock/WebPage.h), [InternetTime.h](FlameClock/InternetTime.h) | The building blocks. No need to open them. |

2. Install the libraries (see [Wiring and Libraries](#-wiring-and-libraries)).
3. Open **FlameClock.ino** in the Arduino IDE. The other files show up as tabs.
4. Set up your rings in **PART 1** (see below), then upload.

## ⏰ Setting Up Your Clocks

In **PART 1** of `FlameClock.ino`, write one line for each LED ring (1 to 4 rings), ring 1 first:

```cpp
const Clock CLOCKS[] = {
  { SHOW_HOURS,   COOL,         EMBER,         1 },   // the Sanctuary Fire Clock
  { SHOW_MINUTES, SPARK,        SPARK,         1 },   // a spark jumps every 5 minutes
  { SHOW_SECONDS, RAINBOW_GLOW, RAINBOW_EMBER, 1 },   // a rainbow fills and burns out every 2 minutes
};
```

The sketch comes with the hours ring only. The comments in **PART 1** have these lines to copy, with what each ring shows.

Each line is: **what it shows**, **1st flame**, **2nd flame**, **top LED**.

- **What it shows:** `SHOW_HOURS`, `SHOW_MINUTES` or `SHOW_SECONDS`.
- **1st and 2nd flame:** any flame name from `Flames.h`. Both can be the same flame.
- **Top LED:** which LED is at 12 o'clock. Usually `1`. If your ring is turned, see *Finding the top LED* under [Testing and Troubleshooting](#-testing-and-troubleshooting).

## 🎨 The Flames

These flames come built in. The number is what a ring shows when you pick it with the button.

| # | Flame | Trail, then flame ➡️ | Description |
|:---:|---|:---:|---|
| 1 | 🔥 `FIRE` | <small>🟥🟥</small>🟧 | Orange flame, red trail |
| 2 | 🧊 `COOL` | <small>🟦🟦</small>⬜ | Icy white flame, ice blue trail |
| 3 | ⚡ `SPARK` | <small>⬛⬛</small>🟨 | A bright flash that dies out quickly, no trail |
| 4 | 🟠 `SOLID` | <small>🟧🟧</small>🟧 | Steady amber, no fading, no flicker |
| 5 | 🌈 `RAINBOW_GLOW` | <small>🟥🟨</small>🌈 | A rainbow around the ring: pale flame, deep colored trail |
| 6 | 🪵 `EMBER` | <small>⬛⬛</small>🟧 | Orange flame that burns out quickly to black. The countdown in the Sanctuary Fire Clock (see above) |
| 7 | ❄️ `FROST` | <small>⬛⬛</small>⬜ | Icy flame that melts away to black |
| 8 | 🕯️ `CANDLE` | <small>🟫🟫</small>🟧 | Warm flame that leaves a faint glow |
| 9 | 💡 `NEON` | <small>🩵🩵</small>🩷 | Pink neon that hardly flickers, dim teal trail |
| 10 | 🌈 `RAINBOW_EMBER` | <small>⬛⬛</small>🌈 | Each LED burns its own rainbow color down to black |

### ✏️ Making your own flame

<details>
<summary>Show how to make a flame</summary>

Flames live in **Flames.h**. Each one is two lines. The first is its **color list**, in the order the colors show on an LED, with how to fade into each one:

```cpp
const ColorStop FIRE_COLORS[] = { { SMOOTH_FADE, ORANGE }, { SMOOTH_FADE, RED } };
const Look FIRE               = { FLAME, FIRE_COLORS, 70, FIXED_COLORS };
```

> "FIRE fades smoothly into ORANGE, then fades smoothly into a RED trail, with 70% flicker, using the colors as written."

**The color list** can have as many colors as you like, not just two. The LED fades from its old color into the 1st color, then into the 2nd, and so on. Each color gets an equal share of the step: half each with 2 colors, a third each with 3. The **last color is the trail**, what the flame leaves behind (`BLACK` = no trail).

For example, a flame that burns white-hot, cools to orange, and leaves a red trail:

```cpp
const ColorStop BLAZE_COLORS[] = { { SMOOTH_FADE, SPARK_WHITE }, { SMOOTH_FADE, ORANGE }, { SMOOTH_FADE, RED } };
const Look BLAZE               = { FLAME, BLAZE_COLORS, 70, FIXED_COLORS };
```

| 1st third | 2nd third | Last third |
|:---:|:---:|:---:|
| fades into white | white cools to orange | orange settles into the red trail |

With only one color, the LED fades into it and stays: `SOLID` is a one-color flame.

**The second line:**

| Value | What it means |
|---|---|
| **Effect** | `FLAME` = flickers. `GRADIENT` = steady. `HEARTBEAT` = beats twice, then rests. `PULSES` = a burst of short pulses, then rests. `FAILING` = steady, but goes out or stutters now and then. `LIGHTNING` = a sky, still or with drifting clouds, struck with quick flashes now and then. `BUILDUP` = charges up, throbbing faster and faster, then bursts. `EXPLOSION` = flashes, then cools, crackling. `FLOW` = steady, with the colors traveling along a scene group's LEDs. The last seven are made for scenes: see [SCENES.md](SCENES.md#-heartbeat-looks) |
| **Color list** | The name of the first line |
| **Amount** | For `FLAME`, the flicker in %: `0` = steady, `100` = strongest. For `HEARTBEAT`, how strong the 2nd beat is, in %. For `PULSES`, how many pulses (1 to 8). For `FAILING`, how often it fails, in %. For `LIGHTNING`, how often it strikes, in %. For `BUILDUP`, how deep the throbs are, in %. For `EXPLOSION`, how much the embers crackle and flare up, in %. For `FLOW`, how far behind a group's last LED is, in % of the cycle. `GRADIENT` ignores it |
| **Colors** | `FIXED_COLORS` = the colors as written. `RAINBOW_COLORS` = a rainbow across the LEDs: around a ring, or across a scene group's own LEDs |

> 💡 **Tip:** to see every effect before picking one, switch on the [demo scene](SCENES.md#-the-demo): a 12-LED ring or strip on pin A3, showing every effect.

**The fades:**

| Fade | What it does |
|---|---|
| `SNAP` | Switches to the color at once, at the start of its part |
| `HOLD` | Keeps the color before, and switches at the end of its part |
| `STEADY_FADE` | Changes at an even pace |
| `SMOOTH_FADE` | Gentle at the start and at the end |
| `EARLY_FADE` | Most of the change happens early |
| `LATE_FADE` | Most of the change happens late |

> 💡 **Tip:** how one flame takes over from the other is set by the fade of the arriving flame's **first color**. A flame starting with `SNAP` (like `SPARK`) replaces the other flame's trail at once.

**Colors** are named in `Colors.h`, written as `CRGB(red, green, blue)` with numbers from 0 to 255:

```cpp
const CRGB ORANGE = CRGB(255, 110, 0);
```

Change a color there, and every flame that uses it changes too. Search the web for "RGB color picker" to find the numbers you want.

**Rainbow colors** for `RAINBOW_COLORS` flames are written as `rainbowColor(brightness %, paleness %)`. Each LED takes its hue from its place on the ring, so there's no hue to pick:

```cpp
const CRGB RAINBOW_PALE = rainbowColor(100, 40);   // full brightness, a bit pale
```

To let the button pick your new flame, add its name to `FLAME_LIST` at the bottom of `Flames.h` (up to 12 flames).

</details>

### 🔁 Pairing flames

How the two flames on a ring work together depends on their trails. Some ideas for an hours ring:

| Look | Hours ring line | What happens |
|---|---|---|
| 🔥 Flame only | `{ SHOW_HOURS, FROST, EMBER, 1 }` | Only the flame is lit |
| 🌅 Fill & empty | `{ SHOW_HOURS, COOL, EMBER, 1 }` | The morning fills the ring, the afternoon empties it. This is the Sanctuary Fire Clock |
| 🔄 Always lit | `{ SHOW_HOURS, COOL, FIRE, 1 }` | The ring is never dark: each flame replaces the other's trail |
| 🔃 Empty & fill | `{ SHOW_HOURS, FROST, FIRE, 1 }` | The morning empties the ring, the afternoon fills it |

## 🏛️ Scenes

The sketch can also light scenes on extra pins: groups of LEDs, like temples, that light up hour by hour. They're optional and switched off, so the clock doesn't need them. See **[SCENES.md](SCENES.md)**, and start with the [demo](SCENES.md#-the-demo): one LED for each effect.

## 💡 Brightness and Power Limit

The rings' brightness and power limit sit together in **PART 3**:

```cpp
const uint8_t RING_BRIGHTNESS_PERCENT = 25;   // 1 to 100
const PowerLimit RING_POWER = { 400, 20 };    // most milliamps, milliamps per color
```

- **`RING_BRIGHTNESS_PERCENT`** dims every color on the rings. Each [scene](SCENES.md#️-the-settings-of-each-scene) has its own brightness, so the temples can be brighter or dimmer than the clock.
- **`RING_POWER`** is the most current the rings may draw. The clock estimates what they draw, and dims them further if it's more. **Milliamps per color** is what red, green or blue of one LED draws at full (about 20 for WS2812B; check your LEDs' datasheet). This is an estimate, not a measurement: keep the fuses in your wiring.

The brightness, the night and the power limit dim the LEDs in one step, as the colors are sent, so fades stay smooth even when dim.

**Brightness is a share of the light.** 50% gives half the light, which looks about three quarters as bright, because eyes see brightness on a curve. To make something look clearly dimmer, go lower than you'd think: 10% looks about a third as bright.

## 🌙 Night

The LEDs can **dim at night**. In **PART 1** of `FlameClock.ino`:

```cpp
const uint8_t NIGHT_PERCENT = 50;                     // 50% of the brightness at night (100 = no dimming)
const uint32_t NIGHT_START = clockTime(19, 0, 0);     // 7 in the evening
const uint32_t MORNING_START = clockTime(7, 0, 0);    // 7 in the morning
```

The LEDs dim over the half hour after `NIGHT_START`, and brighten over the half hour before `MORNING_START`. `NIGHT_PERCENT` is a share of each one's own brightness: rings at 25% are about 12.5% of full at night. The test modes that hold still for checking colors are never dimmed.

## 🔌 Wiring and Libraries

<details>
<summary>Show the wiring and the libraries to install</summary>

Designed for an **Arduino Nano or Arduino Uno**.

### 💡 LED Ring

| Connection | Pin |
|---|---|
| 5V | 5V |
| GND | GND |
| DIN — Ring 1 | D6 |
| DIN — Ring 2 | D7 |
| DIN — Ring 3 | D8 |
| DIN — Ring 4 | D9 |

The project supports **1 to 4 LED rings**.

### 🔘 Push Button

- One leg → **D2**
- Other leg → **GND**

### 🕐 Optional Clock Module (RTC)

A clock module keeps the real time, even while the clock is unplugged. Without one, the clock starts at a set time every time it's plugged in. Modules with a DS3231, DS1307, PCF8523 or PCF8563 chip all work.

| RTC | Arduino |
|---|---|
| SDA | A4 |
| SCL | A5 |
| VCC | 5V |
| GND | GND |

To use it, remove the two slashes in front of `#define USE_RTC` in **PART 1**. If your module's chip isn't a DS3231, also set `RTC_CHIP` in **PART 4**. The first time, the module is set to your computer's time when you upload, so check your computer's clock first. **PART 4** of `FlameClock.ino` also explains how to change the time for daylight saving, and which battery to use. On an ESP32 with Wi-Fi, the internet can keep it set instead, daylight saving included: see [Internet time](#️-internet-time).

### 📚 Required Libraries

Install these through:

**Arduino IDE → Sketch → Include Library → Manage Libraries**

- **FastLED** — always required
- **RTClib** (by Adafruit) — only for a clock module with a DS1307, PCF8523 or PCF8563 chip, or on a board that isn't a Nano or Uno, like an ESP32. The DS3231 needs no library on a Nano or Uno: the sketch has its own code for it, which takes far less program space. To use RTClib for a DS3231 there too, turn on `USE_RTCLIB` in **PART 4**.

</details>

## 🔗 Two Boards (optional)

Most clocks run on one Arduino. If yours sits sealed inside the tower, the clock can be split over two boards joined by one wire:

<details>
<summary>Show how to split the clock over two boards</summary>

| Board | Does | Where |
|---|---|---|
| **Rings board** | The rings | Inside the tower, closed up for good |
| **Scenes board** | The scenes, the clock module and the button. Sends the time, the lights, the tour and the long press to the rings board, 5 times a second | Somewhere you can reach it |

Everything you'd ever change (the scenes, the time, daylight saving) is then on the board you can reach. An ESP32 makes a good scenes board: it's fast and has the memory for long LED strips.

**Setting it up.** Both boards run the same sketch, with the same settings. Set `CLOCK_BOARDS` in **PART 1**:

| `CLOCK_BOARDS` | For |
|---|---|
| `ONE_BOARD` | One board runs everything (most clocks) |
| `NANO_AND_ESP32` | The rings on a Nano (or Uno), the scenes on an ESP32. Upload the same sketch to both: each board takes its own job, and the IDE's output says which (`Building the RINGS BOARD` or `Building the SCENES BOARD`) |
| `RINGS_BOARD`, `SCENES_BOARD` | Any other pair of boards: set each board's copy to its job by hand |

The rings board ignores the scenes, the clock module, the button and Wi-Fi; the scenes board ignores `CLOCKS`. Pins that differ between a Nano and an ESP32 are written as `NANO_OR_ESP32(Nano pin, ESP32 pin)`, so the settings work on both.

**Wiring the link:**

| Scenes board | Rings board |
|---|---|
| Link pin: TX (D1) on a Nano, `LINK_PIN_ESP32` (GPIO 21) on an ESP32 | RX (D0), through a Schottky diode (1N5817 or 1N5819), **band toward the scenes board** |
| GND | GND |

The diode lets the scenes board pull RX low for each "0", and the rings board holds it high the rest of the time. An ESP32's 3.3V signal then works on a 5V Nano, without the Nano's USB chip fighting it. A 1 kΩ resistor instead of the diode worked on an Uno.

On an ESP32-C3, the sketch comes set to these pins:

| ESP32-C3 pin | Job |
|---|---|
| GPIO 0, 1, 3, 4, 5 | Demo, Sanctuary, Asgard, Poseidon, Hades |
| GPIO 6, 7 | Clock module SDA, SCL |
| GPIO 10 | Button |
| GPIO 21 | Link |

**On an ESP32:**

- Its pins give 3.3V, and LED strips and rings want 5V data. Put a **74AHCT125** between each scene pin and its first LED (one chip shifts 4 chains). The blue "bidirectional level shifter" boards are too slow for LED data.
- Power the clock module from **3.3V**, not 5V.
- It needs the **RTClib** library for the clock module.

**Good to know:**

- If the link drops, the rings keep counting the time on their own, and catch up when it's back.
- The rings board's RX pin is also how it's uploaded over USB: **unplug the link wire while uploading** to it.

</details>

## 📶 Wi-Fi Controls and Uploads (optional)

On an ESP32, the sketch can serve a web page with the button's controls, for any phone or computer on your Wi-Fi, and take new uploads over Wi-Fi, so a board on a shelf never needs a USB cable again.

<details>
<summary>Show how to set up the web page</summary>

1. Turn on `USE_WIFI` in **PART 1**.
2. Make a tab called `secrets.h` (the **⋯** at the right of the tabs → **New Tab**) with your Wi-Fi's name and password, and a password you make up for uploads:

   ```cpp
   const char *WIFI_NAME = "your Wi-Fi's name";
   const char *WIFI_PASSWORD = "your Wi-Fi's password";
   const char *UPLOAD_PASSWORD = "a password for uploads";
   ```

   Keep `secrets.h` to yourself: leave it out when you share the sketch. This repository ignores it.
3. Upload over USB once.
4. From then on, open **http://SaintSeiya.local** in a browser, on a computer or a phone.

**The controls** work like the button, and anyone on your Wi-Fi can use them:

- **Normal, Tour, All on, Clock only, All off:** the lights. The one showing is highlighted.
- **Next flame:** like holding the button.

**Uploads** need the user name `upload` and your upload password. Under **Upload a new sketch**, the page shows when the running sketch was uploaded. In the Arduino IDE, **Sketch → Export Compiled Binary**, then pick `FlameClock.ino.bin` from the `build` folder inside the sketch's folder, and press **Upload**.

The bottom of each page shows the clock's time and where it comes from: the internet, the clock module, or the board's own count.

### 🕰️ Internet time

With Wi-Fi on, the board can also take the time from the internet, and follow daylight saving time by itself:

1. Turn on `USE_INTERNET_TIME` in **PART 1**.
2. Set `TIME_ZONE` in **PART 3** to your time zone, with its daylight saving rules. The comments list some, like `"CST6CDT,M3.2.0,M11.1.0"` for US Central. For others, look up your city in [this list](https://github.com/nayarsystems/posix_tz_db/blob/master/zones.csv).

The board then asks a time server for the time about once an hour, and uses it while it's fresh: synced within the last day. After each sync, it also sets the [clock module](#-optional-clock-module-rtc), if you have one, so the module has the right time when the internet is down or after a power cut. Until the first sync, and whenever the internet time is over a day old, the clock runs on the module as before.

On two boards, only the scenes board needs it: the rings board takes its time over the link, as always.

**Good to know:**

- Your computer must be on the same network. An ESP32 only sees **2.4 GHz** Wi-Fi.
- **Android phones can't open `.local` names.** Use the board's address instead, like `http://10.0.0.113`. The page shows it at the bottom, so open the page on a computer first, or find the board in your router's list of devices. Then:
  - **reserve that address in your router** (often called a *DHCP reservation* or *fixed IP*), so it never changes;
  - **add it to the phone's home screen** (in Chrome: **⋮ → Add to Home screen**).
- While an upload arrives, the scenes go dark, and the board restarts when it's done. The rings keep the time meanwhile.
- A wrong or damaged file is refused, and the board keeps the sketch it had.
- **`WIFI_POWER`** (**PART 3**) comes set low, to 8.5 dBm: an ESP32-C3 Super Mini can't join at full power. Other ESP32s can go up to `WIFI_POWER_19_5dBm`.
- With two ESP32s on the same Wi-Fi, give each its own **`NETWORK_NAME`** (**PART 3**).
- The Wi-Fi radio stays awake, which takes about 70 mA more. When it dozed between the router's messages, each wake-up held up the LED data, and the strips flashed wrong colors.
- **A single-core ESP32, like the ESP32-C3, can drive only one scene cleanly with Wi-Fi on.** With two or more, Wi-Fi still corrupts the LED data now and then: wrong colors toward the end of the strips. For several scenes, use a two-core ESP32, like an ESP32-S3 or a classic ESP32.

</details>

## 🧪 Testing and Troubleshooting

<details>
<summary>Show the test modes, finding the top LED, and fixes for common problems</summary>

### 🎛️ Test modes

In **PART 2** of `FlameClock.ino`, set `BEHAVIOR` to one of these:

| Setting | What the clock does |
|---|---|
| `MODE_REGULAR` | Shows the time. The normal setting |
| `MODE_ACCELERATED` | A sped-up day, to watch a whole day go by in minutes |
| `MODE_COLOR_TEST` | Holds still and shows the colors of both flames |
| `MODE_FREEZE` | Holds still at one moment, to look closely at the colors |

Set it back to `MODE_REGULAR` when you're done.

### 🎯 Finding the top LED

`MODE_COLOR_TEST` shows every ring like this:

| 12 | 1 – 5 | 6 | 7 – 11 |
|:---:|:---:|:---:|:---:|
| 🔥 1st flame | 2nd flame's trail | 🔥 2nd flame | 1st flame's trail |

With top LED set to `1`, the single LED in the 1st flame's color should be at 12 o'clock. If it's at another hour, set top LED to **13 minus that hour**. For example, if it's at 3 o'clock, use `10`.

### 🩺 Troubleshooting

- **Nothing lights up:** check the 5V, GND and DIN wires. Press the button, in case the clock is off.
- **The scenes stay dark:** press the button until they come back. **Clock only** and **All off** turn them off.
- **Red and green look swapped:** change `COLOR_ORDER` to `RGB` in **PART 3**.
- **The first LED keeps blinking red:** the clock module wasn't found. Check its SDA and SCL wires.
- **The flame starts in the wrong place:** see [Finding the top LED](#-finding-the-top-led) above.
- **A flame you changed doesn't show:** the clock remembers the flame picked with the button. Uploading the changed sketch clears that.

</details>

## 🛠️ Changes from the Original Sketch

<details>
<summary>Show what changed</summary>

The original sketch comes with the 3D model: [🧩 **Saint Seiya Clock on MakerWorld**](https://makerworld.com/en/models/930419-saint-seiya-clock?from=search#profileId-1965434). This version changes it:

- Comments translated to English
- Replaced the original hour countdown with a **moving, flickering flame**
- Each ring can show **hours, minutes or seconds**, with its own two flames
- **10 built-in flames**, and you can make your own with named colors
- **Rainbow flames** that color each LED by its place on the ring
- Holding the button **switches flames**, and the choice is remembered when unplugged
- With scenes, the button also picks a **tour** of a whole day in 2 minutes, **all on**, every group lit,, or the **clock only**
- The LEDs can **dim at night**, between two times you pick
- Can operate **without an RTC module**, using a built-in software clock
- **Test modes** for checking colors, timing and the top LED, and a sped-up day for demos
- Supports **1 to 4 LED rings**, each with its own top LED
- Flames are **color lists of any length**
- A **power limit** that dims the LEDs to stay within the power supply's current

</details>
