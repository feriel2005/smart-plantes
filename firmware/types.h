// FICHIER PARTAGÉ : toute modification passe par une PR + prévenir l'équipe.
#pragma once
#include <Arduino.h>

// Résultat d'une lecture des capteurs (produit par capteurs.cpp)
struct Mesure {
  float temp;     // °C
  float hum;      // % d'humidité relative
  int   air;      // indice 0..100 (100 = très mauvais)
  bool  valide;   // false si le DHT22 a échoué
};

// Réglages modifiables à distance (stockés en Flash par stockage.cpp)
struct Zone {
  float    tMin = 18, tMax = 28;   // zone idéale température (°C)
  float    hMin = 40, hMax = 70;   // zone idéale humidité (%)
  int      airMax = 60;            // indice d'air maximal accepté
  uint32_t dureeMin   = 30;        // minutes hors zone avant alerte (X)
  uint32_t periodeMin = 15;        // minutes entre deux mesures (sommeil)
};

// Une ligne d'historique (stockée en Flash, publiée en MQTT)
struct Enregistrement {
  uint32_t ts;      // secondes epoch UTC ; 0 si l'heure est inconnue
  float    t;
  float    h;
  int      air;
  bool     alerte;  // true si au moins une grandeur était hors zone
};