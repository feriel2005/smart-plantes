#pragma once
#include "types.h"

// Compare la mesure à la zone, met à jour les compteurs (mémoire RTC),
// envoie au plus UN message Telegram par appel.
// Retourne true si au moins une grandeur est actuellement hors zone.
bool traiterMesure(const Mesure& m, const Zone& z);