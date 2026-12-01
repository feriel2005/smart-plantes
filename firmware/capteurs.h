#pragma once
#include "types.h"

// Lit le DHT22 (3 essais) et le capteur d'air (moyenne de 16 lectures).
// Si SIMULATION_SERIE = 1, attend 5 s une saisie "T H A" sur le port série.
Mesure lireCapteurs();