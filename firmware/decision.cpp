#include "config.h"
#include "telegram.h"
#include "decision.h"

// ---- État persistant : la mémoire RTC survit au deep sleep (la RAM normale, non) ----
// Index : 0 = température, 1 = humidité, 2 = air
RTC_DATA_ATTR static int8_t   condPrec[3]      = {0, 0, 0};   // -1 trop bas, 0 OK, +1 trop haut
RTC_DATA_ATTR static uint32_t cumulHorsMin[3]  = {0, 0, 0};   // minutes consécutives hors zone
RTC_DATA_ATTR static bool     alerteEnvoyee[3] = {false, false, false};
RTC_DATA_ATTR static bool     alerteActive     = false;       // une alerte a été envoyée et pas encore résolue

// -1 trop bas, 0 OK, +1 trop haut ; avec hystérésis : une grandeur déjà hors zone
// ne redevient OK qu'une fois rentrée de "marge" dans la zone.
static int8_t evaluerCondition(float v, float vmin, float vmax, float marge, int8_t prec) {
  if (v > vmax) return +1;
  if (v < vmin) return -1;
  if (prec == +1 && v > vmax - marge) return +1;
  if (prec == -1 && v < vmin + marge) return -1;
  return 0;
}

static const char* messageConseil(int grandeur, int8_t cond) {
  switch (grandeur) {
    case 0:  return (cond > 0) ? "🌡️ Trop chaud : aérer ou mettre les plantes à l'ombre"
                               : "🥶 Trop froid : éloigner les plantes des fenêtres et des courants d'air";
    case 1:  return (cond > 0) ? "💧 Trop humide : aérer pour éviter les moisissures"
                               : "🏜️ Air trop sec : arroser ou brumiser";
    default: return "😷 Air chargé : aérer la pièce";
  }
}

bool traiterMesure(const Mesure& m, const Zone& z) {
  if (!m.valide) {
    Serial.println("[DECISION] mesure invalide : aucun etat modifie");
    return false;
  }

  float val[3]   = { m.temp, m.hum, (float)m.air };
  float vmin[3]  = { z.tMin, z.hMin, -1000.0f };      // l'air n'a pas de seuil bas
  float vmax[3]  = { z.tMax, z.hMax, (float)z.airMax };
  float marge[3] = { MARGE_T, MARGE_H, (float)MARGE_AIR };

  String alertes = "";
  bool toutOK = true;

  for (int i = 0; i < 3; i++) {
    int8_t c = evaluerCondition(val[i], vmin[i], vmax[i], marge[i], condPrec[i]);

    if (c == 0) {
      cumulHorsMin[i]  = 0;
      alerteEnvoyee[i] = false;
    } else {
      toutOK = false;
      if (c != condPrec[i]) {            // nouveau sens de dépassement : on repart de zéro
        cumulHorsMin[i]  = 0;
        alerteEnvoyee[i] = false;
      }
      cumulHorsMin[i] += z.periodeMin;
      if (cumulHorsMin[i] >= z.dureeMin && !alerteEnvoyee[i]) {
        alertes += String(messageConseil(i, c)) + "\n";
      }
    }
    condPrec[i] = c;
  }

  if (alertes.length() > 0) {
    String msg = "⚠️ ALERTE espace plantes\n" + alertes +
                 "T=" + String(m.temp, 1) + "°C  H=" + String(m.hum, 1) +
                 "%  Air=" + String(m.air);
    if (envoyerTelegram(msg)) {          // "envoyée" seulement après succès : sinon on réessaie
      for (int i = 0; i < 3; i++)
        if (condPrec[i] != 0 && cumulHorsMin[i] >= z.dureeMin) alerteEnvoyee[i] = true;
      alerteActive = true;
    }
  } else if (toutOK && alerteActive) {
    if (envoyerTelegram("✅ Tout est revenu dans la zone idéale")) alerteActive = false;
  }

  return !toutOK;
}