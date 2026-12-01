#pragma once
#include <Arduino.h>

// Se connecte au Wi-Fi (retourne true si déjà connecté). Appelée UNE fois par réveil.
bool connecterWiFi(uint32_t timeoutMs = 15000);

// Heure actuelle en secondes epoch UTC (via NTP). Retourne 0 si indisponible.
uint32_t maintenant();