# 🏛️ Scenes

Besides the clock rings, the Arduino can light up to five scenes. Each scene is one chain of LEDs on its own pin, split into **groups**: a few LEDs that light up together, like a temple, part of a throne or a street lamp. Each group lights up in its hour.

The scenes are optional, and all five are switched off in the sketch as it comes. Switched off, they use no memory on the Arduino.

| Scene | Groups | Cycle | Pin |
|---|---|---|---|
| **Demo** | 1 LED for each effect, always on | — | A3 |
| **Sanctuary** | 12 zodiac temples, each with an LED strip on its ceiling, split into groups over its fighters, each with a look of its own. Athena's temple is ready for later | 24 hours, like the hours ring: the temples light up one per hour from midnight, then go out in the same order from noon. Each burns for 12 hours | D10 |
| **Asgard** | 7 temples, one per hour, then Odin's throne in hour 8 | 8 hours, 3 times a day | D11 |
| **Poseidon** | 7 temples, one per hour, then Poseidon's throne in hour 8 | 8 hours, 3 times a day | D12 |
| **Hades** | 7 temples, one per hour, then Hades' throne in hour 8 | 8 hours, 3 times a day | A0 |

## 🔘 The button

With scenes, a short press of the clock's button moves to the next of these, then back to the first:

| | What the scenes do |
|---|---|
| **Normal** | Each group lights in its hour |
| **Tour** | A whole day, from midnight, in 2 minutes: the scenes run through their hours, and the hours rings light up and count down with them. A 12-hour scene runs twice, an 8-hour scene 3 times, and a `FILL_AND_EMPTY` Sanctuary fills and empties once. Then back to Normal by itself. Looks keep their own speed |
| **All on** | Every group of every scene on |
| **Clock only** | The scenes are off, the rings show the time |
| **All off** | Everything off |

The clock remembers the lights (all but the tour), even when unplugged. Set the tour's length with `TOUR_SECONDS` in **PART 3** of `FlameClock.ino`.

## 🎬 The demo

The **Demo** scene shows every effect at once, so you can see them before setting up a scene of your own. Wire a 12-LED ring or strip to **A3**, and switch on `USE_DEMO`. For 5mm LEDs, also set `DEMO_ORDER` to `RGB`:

| LED | Effect | Look |
|---|---|---|
| 1 | [`GRADIENT`](README.md#️-making-your-own-flame) | `SEA` |
| 2 | [`FLAME`](README.md#️-making-your-own-flame) | `FIRE` |
| 3 | [`FLAME`](README.md#️-making-your-own-flame), [dimmed](#️-setting-up-the-groups) | `FIRE` again, with `dimmed(10, ...)`: 10% of the scene's light, next to the full one. It looks about a third as bright: eyes see brightness on a curve |
| 4 | [`HEARTBEAT`](#-heartbeat-looks) | `HEART`, with a pause: it beats every 3 seconds |
| 5 | [`PULSES`](#-pulse-looks) | `BEACON` |
| 6 | [`FAILING`](#-failing-lights) | `FAULTY_LIGHT` |
| 7 | [`LIGHTNING`](#️-lightning) | `STORM_SKY`, with its own amount of 60, so it strikes more often |
| 8 | [`BUILDUP`](#-buildup-looks) | `FREEZE_RAY`, with a pause: it charges every 7 seconds |
| 9 | [`EXPLOSION`](#-explosions) | `FIREBALL`, with a pause: it goes off every 6 seconds |
| 10 – 12 | [`FLOW`](#-flowing-looks) | `MOVING_RAINBOW`, traveling along 3 LEDs |

Its lines in **Scenes.h** are also an example of a group's own amount, of `pauseThenRepeat`, and of `dimmed()`.

## 🔛 Switching a scene on

Each scene has a `#define USE_...` line in **Scenes.h**. Remove the two slashes in front of it to switch the scene on:

```cpp
#define USE_SANCTUARY        // on
// #define USE_ASGARD        // off
```

## 🏗️ Setting up the groups

<details>
<summary>Show how to set up the groups</summary>

Each group is one line in **Scenes.h**, in the order its LEDs are wired: the group whose LEDs come first on the chain goes first.

```cpp
//  hour    LEDs  on look    off look  cycle ms  repeat
  { 1,      2,    COOL,      OFF,      2000,     REPEAT },   // Aries
  { ALWAYS, 2,    GOLD_GLOW, OFF,      4000,     REPEAT },   // Athena's temple
```

| Value | What it means |
|---|---|
| **Hour** | Which hour of the scene's cycle the group is on, from 1. `ALWAYS` = on all the time. `FIRST_HALF_OF_CYCLE` and `SECOND_HALF_OF_CYCLE` = on for that half of the cycle. The cycle is as long as the highest hour (twice that with `FILL_AND_EMPTY`), then starts again |
| **LEDs** | How many LEDs the group has. To add an LED, change this number: nothing else moves |
| **On look** | The look while it's on: any look from `SceneLooks.h` or `Flames.h` |
| **Off look** | The look while it's off. `OFF` = dark, `CINDERS` = a dim flickering glow |
| **Cycle ms** | One cycle of the on look, in thousandths of a second (`2000` = 2 seconds, up to `65000`). `0` = fade in and hold |
| **Repeat** | What happens after one cycle: `REPEAT` = again and again, `pauseThenRepeat(6000)` = wait 6 seconds on the end color between cycles, `ONCE_HOLD` = stay on the last color, `ONCE_OFF` = turn to the off look |
| **Amount** | Optional. The on look's amount for this group only: see below. Leave it out to use the look's own amount |

When a group turns on, its look fades in from the off look. With `REPEAT`, each cycle starts where the last one ended, so a look whose colors go back and forth pulses smoothly.

Groups can share an hour. A throne can be several groups, each with its own look, and lights that should act on their own, like street lamps, are one group each.

**A group's own amount.** Add an amount at the end of a line to change the on look's amount for that group only, so several groups can share one look but flicker, fail or strike more or less. It replaces whatever the amount means for that look: the flicker for a flame, how often a light fails, how many pulses, and so on.

```cpp
//  hour  LEDs  on look       off look  cycle ms  repeat  amount
  { 1,    2,    FAULTY_LIGHT, OFF,      0,        REPEAT },        // lamp 1: FAULTY_LIGHT's own 30%
  { 1,    2,    FAULTY_LIGHT, OFF,      0,        REPEAT, 10 },    // lamp 2: fails less often
  { 1,    2,    FAULTY_LIGHT, OFF,      0,        REPEAT, 60 },    // lamp 3: fails more often
```

This saves writing a new look for each amount, and each look you write takes a little memory, while an amount on a line takes none.

**A group's own brightness.** A group that looks brighter than its neighbors, in a small or white diorama for example, can take a share of the scene's brightness with `dimmed()`:

```cpp
  { 10, 1, DRAGON_COSMOS, OFF, 2000, REPEAT },                           // Capricorn: Shiryu, the scene's brightness
  dimmed(70, { 10, 1, EXCALIBUR, OFF, 800, pauseThenRepeat(4000) }),    // Capricorn: Shura, 70% of it
```

Keep it to a modest cut, like 60 to 90%, to even out neighbors. Brightness is a share of the light, and eyes see it on a curve: 70% looks only a little dimmer, and it takes about 30% or less to look clearly dimmer (the demo's dimmed FIRE uses 10%). A group's dimming changes its colors before they're sent, so a deeply dimmed group has fewer steps to fade through. To dim a whole scene, lower its `brightnessPercent` instead: see [the settings of each scene](#️-the-settings-of-each-scene).

**Taking turns.** Groups that turn on together start their cycles together. To make one answer the others, start it later with `delayed()`, in thousandths of a second:

```cpp
  { 2, 4, GREAT_HORN, OFF, 2500, pauseThenRepeat(4000) },                      // Taurus: Aldebaran fires
  delayed(2000, { 2, 4, PEGASUS_METEORS, OFF, 1500, pauseThenRepeat(5000) }),  // Taurus: Seiya answers, 2 s later
```

Until its delay is over, a delayed group shows its off look. Give the groups that take turns the same cycle ms plus pause (6.5 s here), so they stay in step. A group can be both delayed and dimmed: `dimmed(70, delayed(2000, { ... }))`.

**Going the other way.** A look that travels or spreads along a group, like a `FLOW`, a lightning sky's clouds or rainbow colors, goes from the group's first LED on the chain to its last. `reversed()` sends it the other way:

```cpp
  reversed({ 3, 6, NEBULA_STREAM, OFF, 2500, REPEAT }),   // Gemini: Shun's stream flows toward Gemini, on his left
```

It combines with `dimmed()` and `delayed()`.

**Spreading, and pushed back.** A look that stays in place, like an explosion, can still spread along a strip: make each LED its own group, each delayed a little more than the one before:

```cpp
  delayed(300, { 7, 1, COFFIN_CRACK, OFF, 3000, pauseThenRepeat(3000) }),   // Libra: the crack starts next to the sword,
  delayed(420, { 7, 1, COFFIN_CRACK, OFF, 3000, pauseThenRepeat(3000) }),   // then spreads, one LED at a time
  delayed(540, { 7, 1, COFFIN_CRACK, OFF, 3000, pauseThenRepeat(3000) }),
```

To make it pull back as well, as if pushed, also give each one a shorter cycle than the one before, so the farthest goes out first: Virgo's fire does this. Either way, keep each group's cycle ms plus pause the same, so they stay in step.

</details>

## ⚙️ The settings of each scene

<details>
<summary>Show the settings</summary>

| Setting | What it means |
|---|---|
| `..._PIN` | The Arduino pin the chain's DIN is wired to. A0 to A3 work as well as D2 to D13. Each scene needs a pin of its own, not used by a ring or the button |
| `..._CHIP` | The LED chip: `WS2812B`, or for 5mm LEDs often `PL9823` or `APA106` |
| `..._ORDER` | `RGB` for 5mm LEDs, `GRB` for LED strips and rings. The four temple scenes come set to `RGB`, the demo to `GRB`. If red and green look swapped, change it |

The rest of a scene's settings go in one block, each by name. Keep them in this order and write all four:

```cpp
constexpr SceneSettings SANCTUARY = {
  .lighting          = FILL_AND_EMPTY,
  .start             = clockTime(0, 0, 0),
  .power             = { 2000, 20 },
  .brightnessPercent = 50,
};
```

| Setting | What it means |
|---|---|
| `.lighting` | `SPOTLIGHT` lights only the current hour's groups. `FILL` keeps each group on from its hour until the end of the cycle. `FILL_AND_EMPTY` works like the hours ring: see below |
| `.start` | When hour 1 starts, as `clockTime(hour, minute, 0)` |
| `.power` | The scene's power limit: `{ most milliamps, milliamps per color }`. See [Power limit](#-power-limit) |
| `.brightnessPercent` | The scene's brightness, 1 to 100. Every color in the scene is dimmed by it, and by `NIGHT_PERCENT` at night. It's a share of the light: 50% looks about three quarters as bright, and 10% about a third. The rings have their own, `RING_BRIGHTNESS_PERCENT` in PART 3 of `FlameClock.ino` |

The scene's groups follow, in `SANCTUARY_GROUPS`. A missing or zero `brightnessPercent` stops the upload with a message, rather than leaving the scene dark.

The cycle should fit a day evenly (8 or 12 hours, for example). If it doesn't, it starts again at `.start` every day.

**`FILL_AND_EMPTY`** mirrors the hours ring: the groups light up one by one, then go out one by one in the same order. Its cycle is twice the highest hour, and each group stays on for half of it. For the Sanctuary, with `.start` at midnight, the cycle is 24 hours and every temple burns for 12: Aries from midnight to noon, Taurus from 1 AM to 1 PM, through Pisces from 11 AM to 11 PM. Give Athena's temple the hour `SECOND_HALF_OF_CYCLE`, and it lights from noon to midnight, as the temples go out. A group with `FIRST_HALF_OF_CYCLE` lights from midnight to noon instead, while they light up:

```cpp
  .lighting          = FILL_AND_EMPTY,
...
//  hour                  LEDs  on look    off look  cycle ms  repeat
  { 12,                   2,    COOL,      OFF,      2000,     REPEAT },   // Pisces
  { SECOND_HALF_OF_CYCLE, 2,    GOLD_GLOW, OFF,      4000,     REPEAT },   // Athena's temple
```

To check the wiring, the button's **All on** turns every group of every scene on, whatever the hour. Without a button, set `START_LIGHTS = LIGHTS_ALL_ON` in **PART 1** of `FlameClock.ino`.

</details>

## 🎨 The scene looks

These come in **SceneLooks.h**. Any flame from `Flames.h` works in a scene too. To see each effect before picking one, switch on the [demo](#-the-demo). Each effect links to how it works.

| Look | Effect | What it is |
|---|---|---|
| `OFF` | [`GRADIENT`](README.md#️-making-your-own-flame) | Dark. The usual off look |
| `CINDERS` | [`FLAME`](README.md#️-making-your-own-flame) | A dim red glow that flickers. An off look for a fire temple |
| `GOLD_GLOW` | [`FLAME`](README.md#️-making-your-own-flame) | A gold glow that swells and settles. For Athena's temple |
| `UNDERWORLD` | [`FLAME`](README.md#️-making-your-own-flame) | A deep purple flame with a dim violet glow. For Hades' temples |
| `SEA` | [`GRADIENT`](README.md#️-making-your-own-flame) | Deep sea blue that drifts into teal and back. For Poseidon's temples |
| `HEART` | [`HEARTBEAT`](#-heartbeat-looks) | A heartbeat: two quick red beats, resting on a dark red glow. A cycle ms of `1000` = 60 beats a minute |
| `BEACON` | [`PULSES`](#-pulse-looks) | A burst of 3 short white flashes, then dark. The cycle ms is how often the burst comes |
| `FAULTY_LIGHT` | [`FAILING`](#-failing-lights) | A cold white light that goes out for a moment or stutters now and then, like a bad wire |
| `STORM_SKY` | [`LIGHTNING`](#️-lightning) | A dim stormy blue sky, struck now and then by 1 to 4 quick white flashes |
| `THUNDERSTORM` | [`LIGHTNING`](#️-lightning) | Dark clouds drifting along the group, struck now and then by 1 to 4 quick white flashes |
| `FREEZE_RAY` | [`BUILDUP`](#-buildup-looks) | A dim teal that charges up to ice blue, throbbing faster and faster, bursts in ice white, and fades back down |
| `FIREBALL` | [`EXPLOSION`](#-explosions) | A white-hot flash that cools through orange and red to smoldering cinders, crackling and flaring up as it cools |
| `STROBE` | [`GRADIENT`](README.md#️-making-your-own-flame) | Quick flashes of cold white. The cycle ms is the rate: `200` = 5 flashes a second. The LEDs are updated every 30 ms, so below `120` some flashes get skipped, though that's hard to see at that speed |
| `MOVING_RAINBOW` | [`FLOW`](#-flowing-looks) | A rainbow that travels along the group. Give it 6 LEDs or more |
| `COOLANT` | [`FLOW`](#-flowing-looks) | Pulses of ice blue running through a dim teal tube |

**The Sanctuary's looks.** `SceneLooks.h` also holds a look for each fighter in the Sanctuary, from `MU_HAMMER` in Aries to `NEBULA_STORM` in Pisces, a few for the temples' roofs, and some that no temple uses now, ready for a scene of your own. `Scenes.h` shows which temple uses which. Each look you use takes a little memory, so a scene of your own can reuse them, with [its own amount](#️-setting-up-the-groups) on a line.

Scene looks are written the same way as flames: see [Making your own flame](README.md#️-making-your-own-flame) in the README.

> 🌈 **Rainbow looks** (`RAINBOW_COLORS`, like `RAINBOW_GLOW` and `RAINBOW_EMBER`) spread the rainbow across each group's own LEDs, and every group starts it over at red. A 1-LED group is always red, and a 2-LED group is red and aqua. The hues don't move over time.

> 🔅 **Dim colors** are dimmed again by the scene's `brightnessPercent` (50% as the sketch comes). At that setting, a dim rainbow color needs about 15% or more to show, for example `rainbowColor(20, 0)`. A color that's mostly one of red, green or blue, like `DARK_RED`, can go dimmer.

### 💓 Heartbeat looks

<details>
<summary>Show how a heartbeat works</summary>

A look with the `HEARTBEAT` effect beats twice in each cycle, like a heart, then rests until the cycle ends. Each beat plays the look's color list quickly, and its **last color** is the resting color between heartbeats. The amount is how strong the 2nd beat is, in %:

```cpp
const ColorStop HEART_COLORS[] = { { EARLY_FADE, RED }, { SMOOTH_FADE, DARK_RED } };
const Look HEART               = { HEARTBEAT, HEART_COLORS, 60, FIXED_COLORS };
```

| Part of the cycle | What the LED does |
|---|---|
| 0 – 15% | 1st beat: plays the color list |
| 15 – 25% | Rests on the last color |
| 25 – 40% | 2nd beat, at the amount's strength |
| 40 – 100% | Rests until the next heartbeat |

The group's **cycle ms** sets the heart rate: `1000` = 60 beats a minute, `600` = 100. Use `REPEAT`, so it keeps beating. A heartbeat doesn't flicker.

</details>

### 🔦 Pulse looks

<details>
<summary>Show how pulses work</summary>

A look with the `PULSES` effect gives a quick burst of short pulses at the start of each cycle, then rests until the cycle ends, like a beacon. Each pulse plays the look's color list quickly, and its **last color** is the resting color. The amount is how many pulses, from 1 to 8:

```cpp
const ColorStop BEACON_COLORS[] = { { SNAP, SPARK_WHITE }, { EARLY_FADE, BLACK } };
const Look BEACON               = { PULSES, BEACON_COLORS, 3, FIXED_COLORS };
```

Each pulse takes 8% of the cycle, with 4% between pulses. With a cycle ms of `2000` and 3 pulses:

| Time | What the LED does |
|---|---|
| 0 – 160 ms | 1st pulse |
| 160 – 240 ms | Rests on the last color |
| 240 – 400 ms | 2nd pulse |
| 400 – 480 ms | Rests |
| 480 – 640 ms | 3rd pulse |
| 640 – 2000 ms | Rests until the next burst |

So a longer cycle ms makes each pulse longer too. Use `REPEAT`, so the bursts keep coming. Pulses don't flicker.

</details>

### 💡 Failing lights

<details>
<summary>Show how a failing light works</summary>

A look with the `FAILING` effect plays its color list like `GRADIENT`, so with one color it's a steady light. Now and then it goes out for a moment, or stutters: out, on, out again, all within a fifth of a second. The amount is how often it fails, in %:

```cpp
const ColorStop FAULTY_LIGHT_COLORS[] = { { SNAP, ICE_WHITE } };
const Look FAULTY_LIGHT               = { FAILING, FAULTY_LIGHT_COLORS, 30, FIXED_COLORS };
```

| Amount | How often each LED fails |
|---|---|
| `100` | Every 0.8 seconds. It's still on most of the time |
| `30` | About every 2.7 seconds, at random |
| `10` | About every 8 seconds, at random |

**A group's LEDs fail together,** like one light: the whole room goes dark at once. For lights that fail on their own, like two street lamps, make each light its own group with the same hour. Different groups fail at different moments, and with [their own amounts](#️-setting-up-the-groups) they fail at different rates.

The failures follow real time, not the group's cycle, so they're the same whatever the cycle ms. With one color, the cycle ms doesn't matter: use `0`. A failing light doesn't flicker. `MODE_FREEZE` and `MODE_COLOR_TEST` show it steady.

</details>

### ⛈️ Lightning

<details>
<summary>Show how lightning works</summary>

A look with the `LIGHTNING` effect is a sky, and now and then lightning strikes: 1 to 4 quick flashes. Its **first color** is the flash, and the **other colors** are the sky. The first flash is at full strength, and the others at 40 to 100%. The amount is how often it strikes, in %:

```cpp
const ColorStop LIGHTNING_COLORS[] = { { SNAP, ICE_WHITE }, { EARLY_FADE, STORM_BLUE } };
const Look STORM_SKY               = { LIGHTNING, LIGHTNING_COLORS, 30, FIXED_COLORS };
```

| Amount | How often it strikes |
|---|---|
| `100` | Every 2 seconds |
| `30` | About every 7 seconds, at random |
| `10` | About every 20 seconds, at random |

Each flash takes 150 ms: it goes into the flash color (here with `SNAP`: at once), then fades back into the sky, quickly at first. The next one follows 60 to 180 ms after it starts. A strike is over in under 0.7 seconds.

**A group's LEDs strike together,** like one sky. For clouds that strike on their own, make each cloud its own group with the same hour. To make one cloud strike more often than the others, give its line its own amount. One LED per group makes the strikes pop here and there, like a storm: see Leo and Aquarius in `Scenes.h`. To keep drifting clouds across one-LED groups, delay each by a share of the cycle, as in Pisces.

**Drifting clouds.** With more than one sky color, the sky drifts along the group like a flowing look, one wave along it per cycle, and the strikes light up over it:

```cpp
const ColorStop THUNDERSTORM_COLORS[] = { { SNAP, ICE_WHITE }, { SMOOTH_FADE, STORM_BLUE }, { SMOOTH_FADE, CLOUD_GRAY } };
const Look THUNDERSTORM               = { LIGHTNING, THUNDERSTORM_COLORS, 30, FIXED_COLORS };
```

```cpp
//  hour  LEDs  on look       off look  cycle ms  repeat
  { 1,    6,    STORM_SKY,    OFF,      0,        REPEAT },   // A still sky: the cycle doesn't matter
  { 2,    6,    THUNDERSTORM, OFF,      8000,     REPEAT },   // Clouds drift along the 6 LEDs every 8 s
```

The group's **cycle ms** is how long the clouds take to drift along the group. Give drifting clouds a few LEDs in a row; on one LED, the sky just slowly brightens and darkens. With one sky color, or a cycle of `0`, the sky holds still on the last color. It doesn't flicker. `MODE_FREEZE` holds the sky still and stops the strikes, and `MODE_COLOR_TEST` shows the flash color.

</details>

### 🔋 Buildup looks

<details>
<summary>Show how a buildup works</summary>

A look with the `BUILDUP` effect charges up through its color list, throbbing faster and faster, then bursts on its **last color** and fades back down to its **first color**, ready to charge again. The amount is how deep the throbs are, in %: `0` = a smooth rise, `100` = each throb goes dark.

```cpp
const ColorStop FREEZE_RAY_COLORS[] = { { SMOOTH_FADE, DIM_TEAL }, { STEADY_FADE, ICE_BLUE }, { LATE_FADE, ICE_WHITE } };
const Look FREEZE_RAY               = { BUILDUP, FREEZE_RAY_COLORS, 60, FIXED_COLORS };
```

| Part of the cycle | What the LED does |
|---|---|
| 0 – 80% | Charges: plays the color list, throbbing 8 times (or the look's own number), faster and faster |
| 80 – 85% | The burst: the last color, at full |
| 85 – 100% | Fades back down to the first color, quickly at first |

It throbs 8 times, unless the look adds its own number after the color style. Milo's Scarlet Needle stings 14 times before Antares bursts:

```cpp
const Look ANTARES = { BUILDUP, ANTARES_COLORS, 80, FIXED_COLORS, 14 };
```

The throbs speed up, so the last one is the shortest: about 1/(2 × throbs) of the charge. Keep it above about 100 ms, or the last throbs blur together: 14 throbs want a cycle of at least 4 seconds.

The group's **cycle ms** is how long one charge, burst and fade back take: `4000` = 4 seconds. Use `REPEAT` to charge again at once, `pauseThenRepeat(...)` to rest on the first color between charges, or `ONCE_HOLD` for a single charge that settles on the first color. A buildup doesn't flicker.

```cpp
//  hour  LEDs  on look     off look  cycle ms  repeat
  { 1,    4,    FREEZE_RAY, OFF,      4000,     pauseThenRepeat(6000) },   // Charges for 4 s, rests for 6 s
```

</details>

### 💥 Explosions

<details>
<summary>Show how an explosion works</summary>

A look with the `EXPLOSION` effect flashes on its **first color** at once, then cools through the rest of its color list to its **last color**, most of the change early. The amount is how much the embers crackle as they cool, in %: `0` = a smooth fade, `100` = crackling hard.

```cpp
const ColorStop FIREBALL_COLORS[] = { { SNAP, SPARK_WHITE }, { EARLY_FADE, ORANGE }, { STEADY_FADE, RED }, { SMOOTH_FADE, CINDER } };
const Look FIREBALL               = { EXPLOSION, FIREBALL_COLORS, 60, FIXED_COLORS };
```

| Part of the cycle | What the LED does |
|---|---|
| 0 – 5% | The flash: the first color, at full, steady |
| 5 – 100% | Cools through the rest of the color list, quickly at first |

**The crackle** grows as it cools: the LEDs flicker more and more, and now and then the embers flare back up toward the flash for a moment. The higher the amount, the more often: at `100`, about every half second. **A group's LEDs flare up together,** like one fire; different groups flare up at different times. Once it has cooled, the flare-ups stop, but the last color keeps crackling. `MODE_FREEZE` turns the crackle off.

The group's **cycle ms** is how long it takes from the flash to cold: `3000` = 3 seconds. Use `pauseThenRepeat(...)` to set the time between explosions, or `ONCE_HOLD` to go off once when the group's hour starts and smolder on the last color.

```cpp
//  hour  LEDs  on look   off look  cycle ms  repeat
  { 1,    2,    FIREBALL, OFF,      3000,     ONCE_HOLD },               // Goes off as hour 1 starts
  { 2,    2,    FIREBALL, OFF,      3000,     pauseThenRepeat(5000) },   // Goes off every 8 s
```

</details>

### 🌊 Flowing looks

<details>
<summary>Show how a flow works</summary>

A look with the `FLOW` effect plays its color list like `GRADIENT`, but each LED of the group is a little behind the one before, so the colors travel along the group, from its first LED to its last. Give it a few LEDs in a row: a 1-LED group just fades.

```cpp
const ColorStop COOLANT_COLORS[] = { { SMOOTH_FADE, ICE_BLUE }, { SMOOTH_FADE, DIM_TEAL }, { HOLD, DIM_TEAL }, { HOLD, DIM_TEAL } };
const Look COOLANT               = { FLOW, COOLANT_COLORS, 100, FIXED_COLORS };
```

The amount is how far behind the group's last LED is, in % of the cycle:

| Amount | What it looks like |
|---|---|
| `100` | One full wave along the group. On a ring, the colors join up all the way around |
| `200` | Two waves |
| `50` | Half a wave: the group shows half the color list at a time |
| `0` | All the LEDs together, like `GRADIENT` |

The group's **cycle ms** is how long the colors take to travel one wave along it: `3000` = 3 seconds. When the group turns on, the colors spread from its first LED; the others wait on the off look until the flow reaches them. With `pauseThenRepeat(...)` or `ONCE_OFF`, each LED rests or goes dark in turn, so a single pulse can run along a tube:

```cpp
//  hour  LEDs  on look  off look  cycle ms  repeat
  { 1,    6,    COOLANT, OFF,      2000,     pauseThenRepeat(3000) },   // A pulse along the tube, every few seconds
```

`MOVING_RAINBOW` is a flow through the 8 `SPECTRUM_...` colors in `Colors.h`: FastLED's rainbow, with the mixed hues dimmed so every hue looks as bright as the others. On a clock ring, a flowing look fades like `GRADIENT`: the colors only travel in a scene group.

</details>

## 🧪 Test modes

The scenes follow the clock's `BEHAVIOR` setting in **PART 2** of `FlameClock.ino`:

| Setting | What the scenes do |
|---|---|
| `MODE_ACCELERATED` | Runs through their hours faster. The looks keep their own speed |
| `MODE_COLOR_TEST` | Every group shows its on look's first color |
| `MODE_FREEZE` | Holds them still |

## ⚡ Power limit

Each scene estimates how much current its LEDs draw, and dims them if it's more than its `.power` limit:

```cpp
  .power             = { 2000, 20 },   // most milliamps, milliamps per color
```

The dimming happens as the colors are sent, together with the scene's brightness and the night's, so fades stay smooth.

**Milliamps per color** is what red, green or blue of one LED draws at full (about 20 for WS2812B; check your LEDs' datasheet). This is an estimate, not a measurement: keep the fuses in your wiring.

## 🔌 Wiring

<details>
<summary>Show the wiring</summary>

| Connection | Pin |
|---|---|
| DIN — Demo | A3 |
| DIN — Sanctuary | D10 |
| DIN — Asgard | D11 |
| DIN — Poseidon | D12 |
| DIN — Hades | A0 |

- Give each scene its own 5V power supply, and **join its GND to the Arduino's GND**.
- Put a 330 Ω resistor in the data line, right at the first LED's DIN. It protects that LED from data arriving before its power, and from the signal bouncing on a long wire. The other LEDs don't need one.

</details>

## 💾 Memory

<details>
<summary>Show how much memory the scenes take</summary>

The Uno and Nano have 2 KB of memory. Each scene switched on takes some of it for its LEDs. Its list of groups is kept in program space, so that part costs no memory.

| Switched on | Memory used |
|---|---|
| 1 ring, no scenes | 515 bytes (25%) |
| 1 ring and the demo | 788 bytes (38%) |
| 1 ring and the Sanctuary | 1,502 bytes (73%) |
| 3 rings and the Sanctuary | 1,618 bytes (79%) |
| 3 rings and every scene but the Sanctuary | 1,305 bytes (63%) |
| 3 rings and all five scenes | Doesn't fit: 2,264 bytes (110%) |

With its ceiling strips, the Sanctuary has 144 LEDs, and takes about 430 bytes for them. To run it with other scenes, put the scenes on an ESP32, which has plenty of memory: see [Two Boards](README.md#-two-boards-optional) in the README.

If the clock resets by itself or the LEDs show garbage, memory may be running out: switch off a scene you don't need.

</details>

## 🩺 Troubleshooting

<details>
<summary>Show fixes for common problems</summary>

- **The sketch doesn't compile: "... shares its pin":** two scenes, or a scene and a ring or the button, are set to the same pin. Only one of them would light, so give each its own pin.
- **A scene stays dark:** press the button until the scenes come back: **Clock only** and **All off** turn them off. Then check that its `#define USE_...` line has no slashes in front. Press the button for **All on** to rule out the hour.
- **Red and green look swapped:** change the scene's `..._ORDER`: `RGB` for 5mm LEDs, `GRB` for strips and rings. A group showing `SOLID` should look amber, not green.
- **Colors flicker or the chain shows random colors:** check the 330 Ω resistor and that the scene's GND is joined to the Arduino's GND. Try `PL9823` or `APA106` as the scene's `..._CHIP`.
- **The wrong group lights up:** the lines in `Scenes.h` must be in the order the LEDs are wired, with the right number of LEDs per group.

</details>
