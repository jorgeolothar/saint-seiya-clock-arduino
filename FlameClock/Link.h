// =====================================================================
//  THE LINK BETWEEN TWO BOARDS
// =====================================================================
//
//  For a clock split over two boards (THIS_BOARD in PART 1 of
//  FlameClock.ino): the scenes board sends the time and the button's
//  choices to the rings board, over one wire, a few times a second.
//
//  A message is 13 bytes: two start bytes, the time, the lights, how far
//  the tour is, how many times the button was held, and a check byte.
//  The rings board can't listen while it sends colors to its LEDs, so
//  bytes get lost now and then: a message that doesn't check out is
//  dropped, and the next one takes its place.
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
const uint8_t LINK_SIZE = 13;
const uint8_t LINK_START1 = 0xF1;
const uint8_t LINK_START2 = 0xC5;

struct LinkMessage {
  uint32_t time;         // Time of day, in ms since midnight
  uint8_t lights;        // The button's lights (LIGHTS_NORMAL ...)
  uint32_t tourMs;       // How far the tour is, in ms (during the tour)
  uint8_t flameSteps;    // Counts long presses: each new one is the next flame
};

inline uint8_t linkCheck(const uint8_t *bytes) {   // Over bytes 2 to 11
  uint8_t sum = 0x5A;
  for (uint8_t i = 2; i < LINK_SIZE - 1; i++) sum = (uint8_t)((sum << 1 | sum >> 7) ^ bytes[i]);
  return sum;
}

inline void linkPack(const LinkMessage &m, uint8_t out[LINK_SIZE]) {
  out[0] = LINK_START1;
  out[1] = LINK_START2;
  for (uint8_t i = 0; i < 4; i++) out[2 + i] = (uint8_t)(m.time >> (8 * i));
  out[6] = m.lights;
  for (uint8_t i = 0; i < 4; i++) out[7 + i] = (uint8_t)(m.tourMs >> (8 * i));
  out[11] = m.flameSteps;
  out[12] = linkCheck(out);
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
    if (bytes[LINK_SIZE - 1] != linkCheck(bytes)) {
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
