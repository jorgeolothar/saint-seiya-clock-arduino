// =====================================================================
//  THE LINK BETWEEN TWO BOARDS
// =====================================================================
//
//  For a clock split over two boards (CLOCK_BOARDS in PART 1 of
//  FlameClock.ino): the scenes board sends the time and the button's
//  choices to the rings board, over one wire, a few times a second.
//
//  A message is 14 bytes: two start bytes, the time, the lights, how far
//  the tour is, how many times the button was held, and a check number
//  (a CRC). The rings board can't listen while it sends colors to its
//  LEDs, so bytes get lost now and then: a message that doesn't check
//  out is dropped, and the next one takes its place. And the rings board
//  only acts on a message that agrees with the one before it, so a
//  garbled message that happens to check out can't change anything.
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab. You do not need to change anything here.
//
// =====================================================================

#pragma once
#include <stdint.h>
#include <string.h>

const unsigned long LINK_BAUD = 115200;
const unsigned long LINK_EVERY_MS = 200;   // How often the scenes board sends
const uint8_t LINK_SIZE = 14;
const uint8_t LINK_START1 = 0xF1;
const uint8_t LINK_START2 = 0xC5;

struct LinkMessage {
  uint32_t time;         // Time of day, in ms since midnight
  uint8_t lights;        // The button's lights (LIGHTS_NORMAL ...)
  uint32_t tourMs;       // How far the tour is, in ms (during the tour)
  uint8_t flameSteps;    // Counts long presses: each new one is the next flame
};

// The check number: a CRC-16 (CCITT) over bytes 2 to 11. It catches any
// one damaged byte, and lets about 1 in 65,000 other garbles through.
inline uint16_t linkCheck(const uint8_t *bytes) {
  uint16_t crc = 0xFFFF;
  for (uint8_t i = 2; i < LINK_SIZE - 2; i++) {
    crc ^= (uint16_t)bytes[i] << 8;
    for (uint8_t bit = 0; bit < 8; bit++) crc = (crc & 0x8000) ? (uint16_t)(crc << 1 ^ 0x1021) : (uint16_t)(crc << 1);
  }
  return crc;
}

inline void linkPack(const LinkMessage &m, uint8_t out[LINK_SIZE]) {
  out[0] = LINK_START1;
  out[1] = LINK_START2;
  for (uint8_t i = 0; i < 4; i++) out[2 + i] = (uint8_t)(m.time >> (8 * i));
  out[6] = m.lights;
  for (uint8_t i = 0; i < 4; i++) out[7 + i] = (uint8_t)(m.tourMs >> (8 * i));
  out[11] = m.flameSteps;
  uint16_t check = linkCheck(out);
  out[12] = (uint8_t)check;
  out[13] = (uint8_t)(check >> 8);
}

// The scenes board counts long presses 1, 2 ... 255, then 1 again. It
// starts at 0, which no long press gives: when the scenes board starts
// again (a new upload, or a power cut on its own), the rings board
// doesn't take it for a long press.
inline uint8_t nextFlameStep(uint8_t steps) { return steps == 255 ? 1 : steps + 1; }

// Rings board: is 'heard' one long press on from 'before'? A start
// again (0), or a count that jumps, only brings the count up to date.
inline bool isNewLongPress(uint8_t heard, uint8_t before) {
  return heard != 0 && heard == nextFlameStep(before);
}

// Reads the link a byte at a time. feed() returns true when a whole
// message has arrived and checks out; it is then in 'message'.
struct LinkReader {
  uint8_t bytes[LINK_SIZE];
  uint8_t count = 0;

  bool feed(uint8_t b, LinkMessage &message, uint32_t dayMs, uint8_t lightsCount) {
    if (count == 0 && b != LINK_START1) return false;          // Waiting for the start
    if (count == 1 && b != LINK_START2) {                      // Not a start after all
      count = (b == LINK_START1) ? 1 : 0;
      return false;
    }
    bytes[count++] = b;
    if (count < LINK_SIZE) return false;
    count = 0;
    if ((bytes[12] | (uint16_t)bytes[13] << 8) != linkCheck(bytes)) {
      // A byte went missing: the next message may already have started
      // in these bytes. Keep it, from its start.
      for (uint8_t i = 1; i < LINK_SIZE; i++) {
        if (bytes[i] == LINK_START1 && (i + 1 == LINK_SIZE || bytes[i + 1] == LINK_START2)) {
          count = LINK_SIZE - i;
          memmove(bytes, bytes + i, count);
          break;
        }
      }
      return false;
    }
    LinkMessage m;
    m.time = 0;
    m.tourMs = 0;
    for (uint8_t i = 0; i < 4; i++) {
      m.time |= (uint32_t)bytes[2 + i] << (8 * i);
      m.tourMs |= (uint32_t)bytes[7 + i] << (8 * i);
    }
    m.lights = bytes[6];
    m.flameSteps = bytes[11];
    if (m.time >= dayMs || m.lights >= lightsCount) return false;   // Makes no sense: dropped
    message = m;
    return true;
  }
};

// Rings board: a message is used only when it agrees with the one before
// it: the same lights and long presses, the time about one message
// later, and the tour too. confirm() returns true for those.
struct LinkFollower {
  LinkMessage last;
  bool haveLast = false;

  bool confirm(const LinkMessage &m, uint32_t dayMs) {
    const uint32_t CLOSE_MS = 2000;
    bool agrees = haveLast && m.lights == last.lights && m.flameSteps == last.flameSteps &&
                  (m.time + dayMs - last.time) % dayMs < CLOSE_MS &&       // Moved on a little (across midnight too)
                  m.tourMs - last.tourMs < CLOSE_MS;
    last = m;
    haveLast = true;
    return agrees;
  }
};
