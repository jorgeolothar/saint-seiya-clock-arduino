// =====================================================================
//  THE TIME FROM THE INTERNET
// =====================================================================
//
//  With USE_INTERNET_TIME (PART 1 of FlameClock.ino), an ESP32 on Wi-Fi
//  asks a time server for the time, about once an hour, and turns it
//  into your local time with TIME_ZONE (PART 3), daylight saving
//  included. The clock then:
//    - uses it while it's fresh: synced within the last day
//    - sets the clock module to it after each sync, so the module has
//      the right time when the internet is down, or after a power cut
//    - falls back on the clock module meanwhile, as without it
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab. You do not need to change anything here.
//
// =====================================================================

#pragma once

#if defined(USE_INTERNET_TIME) && !defined(USE_WIFI)
  #error "USE_INTERNET_TIME (PART 1) needs USE_WIFI too"
#elif defined(USE_INTERNET_TIME)

#include <time.h>
#include <sys/time.h>
#include <esp_sntp.h>

static_assert(sizeof(TIME_ZONE) > 1, "USE_INTERNET_TIME (PART 1): set TIME_ZONE (PART 3) to your time zone");

const unsigned long INTERNET_TIME_FRESH_MS = 24UL * 60 * 60 * 1000;   // Trusted this long after a sync

volatile bool internetTimeArrived = false;   // Set when a sync comes in (from the time server's task)
bool internetTimeEverSynced = false;
unsigned long lastInternetSync = 0;          // When the last sync came in (millis)

inline void noteInternetTime(struct timeval *) { internetTimeArrived = true; }

// The local time from the internet, while it's fresh. false = not synced
// yet, or not for over a day: use the clock module instead.
inline bool internetLocalTime(struct tm &t, uint16_t &ms) {
  if (!internetTimeEverSynced || millis() - lastInternetSync > INTERNET_TIME_FRESH_MS) return false;
  struct timeval now;
  gettimeofday(&now, nullptr);
  localtime_r(&now.tv_sec, &t);
  ms = now.tv_usec / 1000;
  return true;
}

// Call every loop. Starts asking once the Wi-Fi is joined. true = a sync
// just came in (the moment to set the clock module).
inline bool internetTimeLoop() {
  static bool asking = false;
  if (!asking) {
    if (WiFi.status() != WL_CONNECTED) return false;
    sntp_set_time_sync_notification_cb(noteInternetTime);
    configTzTime(TIME_ZONE, TIME_SERVER);
    asking = true;
  }
  if (!internetTimeArrived) return false;
  internetTimeArrived = false;
  internetTimeEverSynced = true;
  lastInternetSync = millis();
  return true;
}
#endif
