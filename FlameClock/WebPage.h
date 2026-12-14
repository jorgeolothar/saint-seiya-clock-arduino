// =====================================================================
//  THE WEB PAGE (Wi-Fi)
// =====================================================================
//
//  With USE_WIFI (PART 1 of FlameClock.ino), an ESP32 joins your Wi-Fi
//  and serves a page, so the board can stay where it is:
//    http://SaintSeiya.local    (NETWORK_NAME, PART 3), or its address
//
//  The controls: anyone on your Wi-Fi can use them, like the button.
//    Normal, Tour, All on, Clock only, All off ... the lights
//    Next flame ................................. like holding the button
//
//  Uploads: behind the user name "upload" and your upload password. The
//  page shows when the running sketch was uploaded, and takes a new one:
//  the .bin file from the Arduino IDE's Sketch > Export Compiled Binary.
//  While it arrives, the scenes go dark. The board restarts when it's
//  done. A rings board keeps counting the time meanwhile.
//
//  Your Wi-Fi's name and passwords go in a secrets.h tab: see the Wi-Fi
//  notes in PART 4.
//
//  Keep this file in the same folder as FlameClock.ino. The Arduino IDE
//  shows it as a tab. You do not need to change anything here.
//
// =====================================================================

#pragma once

#if defined(USE_WIFI) && !defined(ARDUINO_ARCH_ESP32)
  #error "USE_WIFI (PART 1) needs an ESP32: a Nano or Uno has no Wi-Fi"
#elif defined(USE_WIFI) && !__has_include("secrets.h")
  #error "USE_WIFI (PART 1) needs a secrets.h tab with your Wi-Fi's name and passwords: see the Wi-Fi notes in PART 4"
#elif defined(USE_WIFI)

#include <WiFi.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <Update.h>
#include "secrets.h"

// From FlameClock.ino
extern Lights lights;
void pickLights(Lights picked);   // As a short press would
void nextFlamePicked();           // As a long press would
uint32_t timeOfDay();             // The clock's time, in ms since midnight
const char *timeSource();         // Where it comes from

const char *const UPLOAD_USER = "upload";
const char *const UPLOAD_REALM = "Saint Seiya Clock";

WebServer webServer(80);
void (*wifiUploadStarting)() = nullptr;
bool pageHasScenes = false;   // Offer Tour, All on and Clock only
bool pageHasRings = false;    // Offer Next flame
const char *pageProblem = nullptr;   // Shown instead of the controls, when the clock can't run
bool uploadWriting = false;   // A new sketch is being written
const char *const NO_SKETCH = "no sketch arrived";
String uploadProblem = NO_SKETCH;   // Why it failed, or empty when it worked

// The lights, as the page offers them
struct LightsChoice { Lights lights; const char *name; const char *what; bool needsScenes; };
const LightsChoice LIGHTS_CHOICES[] = {
  { LIGHTS_NORMAL,     "Normal",     "The clock, and the scenes in their hours", false },
  { LIGHTS_TOUR,       "Tour",       "A whole day in a few minutes, then back", true },
  { LIGHTS_ALL_ON,   "All on",     "Every group of every scene on", true },
  { LIGHTS_CLOCK_ONLY, "Clock only", "The scenes off", true },
  { LIGHTS_ALL_OFF,        "All off",    "Everything off", false },
};

const char PAGE_START[] =
  "<!doctype html><html><head><meta charset=utf-8>"
  "<meta name=viewport content='width=device-width,initial-scale=1'>"
  "<title>Saint Seiya Clock</title><style>"
  ":root{color-scheme:light dark;--line:#8884;--on:#d4a017}"
  "body{font-family:sans-serif;max-width:30em;margin:1.5em auto;padding:0 1em}"
  "button{font-size:1.05em;padding:.6em 1em;width:100%;text-align:left;"
  "border:2px solid var(--line);border-radius:.5em;background:none;color:inherit;margin:.25em 0}"
  "button.on{border-color:var(--on);font-weight:bold}"
  "small{display:block;opacity:.7;font-weight:normal}"
  "a{color:inherit}</style></head><body><h1>Saint Seiya Clock</h1>";
const char PAGE_END[] = "</body></html>";

// The bottom of each page: the clock's time and where it comes from,
// and the board's address, for phones that can't open NETWORK_NAME.local
// (most Android phones)
inline String addressLine() {
  uint32_t seconds = timeOfDay() / 1000;
  uint8_t hour = seconds / 3600, minute = seconds / 60 % 60, second = seconds % 60;
  char time[16];
  snprintf(time, sizeof(time), "%u:%02u:%02u %s", (hour + 11) % 12 + 1, minute, second, hour < 12 ? "AM" : "PM");
  return String("<p><small>The time: ") + time + ", from " + timeSource() + ".<br>"
         "This board's address: http://" + WiFi.localIP().toString() + "</small></p>";
}

// Back to the controls after a tap, so a reload doesn't tap again
inline void backToControls() {
  webServer.sendHeader("Location", "/");
  webServer.send(303);
}

inline void showControls() {
  String page = PAGE_START;
  if (pageProblem) {
    page += "<p><strong>";
    page += pageProblem;
    page += "</strong></p>";
  } else if (THIS_BOARD == RINGS_BOARD) {
    page += "<p>The rings board: the controls are on the scenes board's page.</p>";
  } else {
    page += "<form method=post action=/lights>";
    for (const LightsChoice &c : LIGHTS_CHOICES) {
      if (c.needsScenes && !pageHasScenes) continue;
      page += "<button name=to value=";
      page += (int)c.lights;
      if (c.lights == lights) page += " class=on";
      page += ">";
      page += c.name;
      page += "<small>";
      page += c.what;
      page += "</small></button>";
    }
    page += "</form>";
    if (pageHasRings) {
      page += "<form method=post action=/flame><button>Next flame"
              "<small>The flame moving on each ring changes to the next one</small></button></form>";
    }
  }
  page += "<p><a href=/update>Upload a new sketch</a></p>";
  page += addressLine();
  page += PAGE_END;
  webServer.send(200, "text/html", page);
}

inline void takeLights() {
  if (!pageProblem && THIS_BOARD != RINGS_BOARD && webServer.hasArg("to")) {
    long to = webServer.arg("to").toInt();
    for (const LightsChoice &c : LIGHTS_CHOICES) {
      if (c.lights == to && (pageHasScenes || !c.needsScenes)) pickLights(c.lights);
    }
  }
  backToControls();
}

inline void takeNextFlame() {
  if (!pageProblem && THIS_BOARD != RINGS_BOARD && pageHasRings) nextFlamePicked();
  backToControls();
}

// ---------------------------------------------------------------------
//  Uploads
// ---------------------------------------------------------------------

// Asks for the user name and upload password. false = not given yet.
inline bool uploadAllowed() {
  if (webServer.authenticate(UPLOAD_USER, UPLOAD_PASSWORD)) return true;
  webServer.requestAuthentication(DIGEST_AUTH, UPLOAD_REALM, "Wrong user name or upload password");
  return false;
}

inline void showUploadPage() {
  if (!uploadAllowed()) return;
  String page = PAGE_START;
  page += "<p>";
  page += THIS_BOARD == RINGS_BOARD ? "The rings board" : THIS_BOARD == SCENES_BOARD ? "The scenes board" : "The clock";
  page += ", running the sketch uploaded " __DATE__ " " __TIME__ ".</p>"
          "<h2>Upload a new sketch</h2>"
          "<p>In the Arduino IDE: Sketch &gt; Export Compiled Binary, then pick "
          "FlameClock.ino.bin from the sketch's build folder.</p>"
          "<form method=post action=/update enctype=multipart/form-data>"
          "<p><input type=file name=sketch accept=.bin required></p>"
          "<p><button>Upload</button></p></form>"
          "<p>The scenes go dark while it uploads, and the board restarts when it's done.</p>"
          "<p><a href=/>Back to the controls</a></p>";
  page += addressLine();
  page += PAGE_END;
  webServer.send(200, "text/html", page);
}

// Stops writing the new sketch, and keeps the first reason
inline void uploadFailed(const char *why) {
  if (uploadProblem.isEmpty()) uploadProblem = why;
  if (uploadWriting) Update.abort();
  uploadWriting = false;
}

// The new sketch, a piece at a time, as it arrives
inline void takeUploadPiece() {
  HTTPUpload &piece = webServer.upload();
  if (piece.status == UPLOAD_FILE_START) {
    uploadProblem = NO_SKETCH;
    uploadWriting = false;
    if (!webServer.authenticate(UPLOAD_USER, UPLOAD_PASSWORD)) return;   // Ignored without the password
    if (wifiUploadStarting) wifiUploadStarting();
    uploadProblem = "";
    if (Update.begin(UPDATE_SIZE_UNKNOWN)) uploadWriting = true;
    else uploadFailed(Update.errorString());
  } else if (!uploadWriting) {
    return;                                        // Not writing: ignored
  } else if (piece.status == UPLOAD_FILE_WRITE) {
    if (Update.write(piece.buf, piece.currentSize) != piece.currentSize) uploadFailed(Update.errorString());
  } else if (piece.status == UPLOAD_FILE_END) {
    if (Update.end(true)) uploadWriting = false;   // Written and checked
    else uploadFailed(Update.errorString());
  } else if (piece.status == UPLOAD_FILE_ABORTED) {
    uploadFailed("the upload was cut off");
  }
}

// After the whole upload: restart into the new sketch, or say what failed
inline void finishUpload() {
  if (!uploadAllowed()) return;
  if (!uploadProblem.isEmpty()) {
    webServer.send(500, "text/plain", "Upload failed: " + uploadProblem + ". The board keeps the sketch it had.");
    uploadProblem = NO_SKETCH;                     // Ready for the next try
    return;
  }
  webServer.send(200, "text/plain", "Uploaded. The board restarts with the new sketch.");
  delay(500);                                      // Lets the answer reach the browser
  ESP.restart();
}

// ---------------------------------------------------------------------
//  Joining the Wi-Fi
// ---------------------------------------------------------------------

// Starts joining the Wi-Fi. It keeps trying, and joins again after the
// Wi-Fi drops, while the clock runs. uploadStarting() is called when an
// upload begins.
inline void wifiBegin(void (*uploadStarting)(), bool hasScenes, bool hasRings) {
  wifiUploadStarting = uploadStarting;
  pageHasScenes = hasScenes;
  pageHasRings = hasRings;
  btStop();                                        // Bluetooth isn't used
  WiFi.mode(WIFI_STA);
  WiFi.setTxPower(WIFI_POWER);
  WiFi.setHostname(NETWORK_NAME);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  WiFi.setTxPower(WIFI_POWER);                     // Again: some versions reset it on begin()
  WiFi.setSleep(false);                            // Keeps the radio awake: waking up between the
                                                   // router's messages held up the LED data, and the
                                                   // strips flashed wrong colors
  webServer.on("/", HTTP_GET, showControls);
  webServer.on("/lights", HTTP_POST, takeLights);
  webServer.on("/flame", HTTP_POST, takeNextFlame);
  webServer.on("/update", HTTP_GET, showUploadPage);
  webServer.on("/update", HTTP_POST, finishUpload, takeUploadPiece);
}

// Call every loop: serves the page once the Wi-Fi is joined. An upload
// that arrives is taken in here, and the board restarts.
inline void wifiLoop() {
  static bool serving = false;
  if (!serving) {
    if (WiFi.status() != WL_CONNECTED) return;
    MDNS.begin(NETWORK_NAME);                      // NETWORK_NAME.local
    MDNS.addService("http", "tcp", 80);
    webServer.begin();
    serving = true;
  }
  webServer.handleClient();
}
#endif
