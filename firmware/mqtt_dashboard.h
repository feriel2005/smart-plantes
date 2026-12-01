#pragma once
#include "types.h"

// ---- MODULE DE RANIM : MQTT (le Wi-Fi est déjà connecté par firmware.ino) ----
bool mqttPublierMesure(const Enregistrement& e, bool horsZone);          // TOPIC_MESURE + TOPIC_ETAT (retained)
bool mqttPublierHistorique(const Enregistrement* tab, int n);            // TOPIC_HISTORIQUE (retained)
bool mqttRecevoirReglages(Zone& z);                                      // true si de NOUVEAUX réglages ont été reçus