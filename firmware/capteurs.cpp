#include <DHT.h>
#include "config.h"
#include "capteurs.h"

static DHT dht(PIN_DHT, TYPE_DHT);

static int lireAirIndice() {
  long somme = 0;
  for (int i = 0; i < 16; i++) {      // moyenne : l'ADC de l'ESP32 est bruité
    somme += analogRead(PIN_AIR);
    delay(5);
  }
  int brut = somme / 16;              // 0..4095
  return map(brut, 0, 4095, 0, 100);  // indice 0..100
}

#if SIMULATION_SERIE
static bool lireSerieSimulation(Mesure &m) {
  Serial.println("[SIM] Tape 'T H A' (ex: 35 50 80) dans les 5 s, ou rien pour les valeurs reelles");
  unsigned long debut = millis();
  while (millis() - debut < 5000) {
    if (Serial.available()) {
      float t = Serial.parseFloat();
      float h = Serial.parseFloat();
      int   a = Serial.parseInt();
      while (Serial.available()) Serial.read();
      m.temp = t; m.hum = h; m.air = a; m.valide = true;
      Serial.printf("[SIM] valeurs forcees : T=%.1f H=%.1f A=%d\n", t, h, a);
      return true;
    }
  }
  return false;
}
#endif

Mesure lireCapteurs() {
  Mesure m;
  m.temp = 0; m.hum = 0; m.valide = false;
  dht.begin();
  delay(2000);                              // le DHT22 demande 2 s entre deux lectures
  for (int essai = 0; essai < 3; essai++) {
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t) && !isnan(h)) {
      m.temp = t; m.hum = h; m.valide = true;
      break;
    }
    Serial.println("[DHT] lecture echouee, nouvel essai...");
    delay(2000);
  }
  m.air = lireAirIndice();
#if SIMULATION_SERIE
  lireSerieSimulation(m);
#endif
  return m;
}