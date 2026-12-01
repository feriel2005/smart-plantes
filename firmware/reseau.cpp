#include <WiFi.h>
#include <time.h>
#include "config.h"
#include "reseau.h"

static const time_t HEURE_VALIDE_APRES = 1700000000;  // nov. 2023 : en dessous, l'horloge n'est pas réglée

bool connecterWiFi(uint32_t timeoutMs) {
  if (WiFi.status() == WL_CONNECTED) return true;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long debut = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - debut < timeoutMs) delay(250);
  return WiFi.status() == WL_CONNECTED;
}

uint32_t maintenant() {
  static bool configure = false;
  if (!configure && WiFi.status() == WL_CONNECTED) {
    configTime(3600, 0, "pool.ntp.org", "time.google.com");  // l'epoch reste en UTC
    configure = true;
  }
  unsigned long debut = millis();
  while (time(nullptr) < HEURE_VALIDE_APRES && configure && millis() - debut < 5000) delay(100);
  time_t t = time(nullptr);
  return (t < HEURE_VALIDE_APRES) ? 0 : (uint32_t)t;
}