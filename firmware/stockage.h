#pragma once
#include "types.h"

// ---- MODULE DE LINA : mémoire Flash (Preferences ou LittleFS) ----
Zone chargerZone();                                  // réglages en Flash, ou valeurs par défaut si vide
void sauverZone(const Zone& z);
void ajouterHistorique(const Enregistrement& e);     // garde au plus HISTORIQUE_MAX lignes
int  lireHistorique(Enregistrement* tab, int max);   // du plus RÉCENT au plus ancien ; retourne le nombre lu