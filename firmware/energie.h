#pragma once
#include <Arduino.h>

// ---- MODULE D'ONS : deep sleep ----
// Endort l'ESP32 pour 'minutes' minutes. Ne retourne jamais (au réveil, setup() repart).
void dormir(uint32_t minutes);