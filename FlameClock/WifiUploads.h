// =====================================================================
//  WI-FI UPLOADS
// =====================================================================
//
//  With USE_WIFI (PART 1 of FlameClock.ino), an ESP32 joins your Wi-Fi
//  and serves an upload page, so the board can stay where it is:
//    http://SaintSeiya.local    (NETWORK_NAME, PART 3), or its address
//  The page asks for the user name "upload" and your upload password,
//  shows when the running sketch was uploaded, and takes a new one: the
//  .bin file from the Arduino IDE's Sketch > Export Compiled Binary.
//  Your Wi-Fi's name and passwords go in a secrets.h tab: see the Wi-Fi
//  notes in PART 4.
//
//  While an upload arrives, the scenes go dark. The board restarts when
//  it's done. A rings board keeps counting the time meanwhile.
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

const char *const UPLOAD_USER = "upload";
const char *const UPLOAD_REALM = "Saint Seiya Clock";

WebServer uploadServer(80);
void (*wifiUploadStarting)() = nullptr;
bool uploadWriting = false;   // A new sketch is being written
const char *const NO_SKETCH = "no sketch arrived";
String uploadProblem = NO_SKETCH;   // Why it failed, or empty when it worked

const char UPLOAD_PAGE_START[] =
  "<!doctype html><html><head><meta charset=utf-8>"
  "<meta name=viewport content='width=device-width,initial-scale=1'>"
  "<title>Saint Seiya Clock</title>"
  "<style>body{font-family:sans-serif;max-width:32em;margin:2em auto;padding:0 1em}"
  "button{font-size:1em;padding:.4em 1.2em}</style></head><body>"
  "<h1>Saint Seiya Clock</h1><p>";
const char UPLOAD_PAGE_END[] =
  ".</p><h2>Upload a new sketch</h2>"
  "<p>In the Arduino IDE: Sketch &gt; Export Compiled Binary, then pick "
  "FlameClock.ino.bin from the sketch's build folder.</p>"
  "<form method=post action=/update enctype=multipart/form-data>"
  "<p><input type=file name=sketch accept=.bin required></p>"
  "<p><button>Upload</button></p></form>"
  "<p>The scenes go dark while it uploads, and the board restarts when it's done.</p>"
  "</body></html>";

// Asks for the user name and upload password. false = not given yet.
inline bool uploadAllowed() {
  if (uploadServer.authenticate(UPLOAD_USER, UPLOAD_PASSWORD)) return true;
  uploadServer.requestAuthentication(DIGEST_AUTH, UPLOAD_REALM, "Wrong user name or upload password");
  return false;
}

inline void showUploadPage() {
  if (!uploadAllowed()) return;
  String page = UPLOAD_PAGE_START;
  page += THIS_BOARD == RINGS_BOARD ? "The rings board" : THIS_BOARD == SCENES_BOARD ? "The scenes board" : "The clock";
  page += ", running the sketch uploaded " __DATE__ " " __TIME__;
  page += UPLOAD_PAGE_END;
  uploadServer.send(200, "text/html", page);
}

// Stops writing the new sketch, and keeps the first reason
inline void uploadFailed(const char *why) {
  if (uploadProblem.isEmpty()) uploadProblem = why;
  if (uploadWriting) Update.abort();
  uploadWriting = false;
}

// The new sketch, a piece at a time, as it arrives
inline void takeUploadPiece() {
  HTTPUpload &piece = uploadServer.upload();
  if (piece.status == UPLOAD_FILE_START) {
    uploadProblem = NO_SKETCH;
    uploadWriting = false;
    if (!uploadServer.authenticate(UPLOAD_USER, UPLOAD_PASSWORD)) return;   // Ignored without the password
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
    uploadServer.send(500, "text/plain", "Upload failed: " + uploadProblem + ". The board keeps the sketch it had.");
    uploadProblem = NO_SKETCH;                     // Ready for the next try
    return;
  }
  uploadServer.send(200, "text/plain", "Uploaded. The board restarts with the new sketch.");
  delay(500);                                      // Lets the answer reach the browser
  ESP.restart();
}

// Starts joining the Wi-Fi. It keeps trying, and joins again after the
// Wi-Fi drops, while the clock runs. uploadStarting() is called when an
// upload begins.
inline void wifiBegin(void (*uploadStarting)()) {
  wifiUploadStarting = uploadStarting;
  btStop();                                        // Bluetooth isn't used
  WiFi.mode(WIFI_STA);
  WiFi.setTxPower(WIFI_POWER);
  WiFi.setHostname(NETWORK_NAME);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  WiFi.setTxPower(WIFI_POWER);                     // Again: some versions reset it on begin()
  uploadServer.on("/", HTTP_GET, showUploadPage);
  uploadServer.on("/update", HTTP_GET, showUploadPage);
  uploadServer.on("/update", HTTP_POST, finishUpload, takeUploadPiece);
}

// Call every loop: serves the page once the Wi-Fi is joined. An upload
// that arrives is taken in here, and the board restarts.
inline void wifiLoop() {
  static bool serving = false;
  if (!serving) {
    if (WiFi.status() != WL_CONNECTED) return;
    MDNS.begin(NETWORK_NAME);                      // NETWORK_NAME.local
    MDNS.addService("http", "tcp", 80);
    uploadServer.begin();
    serving = true;
  }
  uploadServer.handleClient();
}
#endif
