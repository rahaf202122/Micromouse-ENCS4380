// =====================================================================
// M3 - T6: Radio-off build option (Wi-Fi + Bluetooth)
// Team T12 - Robot MAR3EE
//
// Purpose: prove that the Wi-Fi and Bluetooth radios of the ESP32 can be
// switched off with one compile-time flag. Radios must be OFF during the race.
// =====================================================================

#include <WiFi.h>ٍ
// Build option:
//   1 = radios OFF (race mode, default for the final firmware)
//   0 = radios ON  (only for the comparison test with a phone)
#define RADIO_OFF 1

void setup() {
  Serial.begin(115200);
  delay(1000);                       // give the serial monitor time to connect

#if RADIO_OFF
  // ---- Race mode: switch everything off ----
  WiFi.persistent(false);            // do not save Wi-Fi settings to flash
  WiFi.disconnect(true);             // disconnect and turn the Wi-Fi radio off
  WiFi.mode(WIFI_OFF);               // make sure the Wi-Fi mode is OFF
  btStop();                          // stop the Bluetooth controller
  Serial.println("RADIO_OFF = 1  (race mode)");
#else
  // ---- Comparison mode: radio ON so a phone can see it ----
  WiFi.mode(WIFI_AP);                // act as an access point
  WiFi.softAP("MAR3EE-TEST");        // visible network name on the phone
  Serial.println("RADIO_OFF = 0  (radios ON)");
  Serial.println("Look for the network MAR3EE-TEST on your phone");
#endif
}

void loop() {
  // Print the radio state once per second
  Serial.printf("WiFi mode = %d   (0 = OFF)\n", (int)WiFi.getMode());
  Serial.printf("Bluetooth started = %d   (0 = OFF)\n", (int)btStarted());
  delay(1000);
}