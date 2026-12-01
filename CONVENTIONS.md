# Conventions de l'équipe

## 1. Noms
- Fichiers : minuscules, sans accents, sans espaces (`mqtt_dashboard.cpp`).
- Code (variables, fonctions) : français sans accents, `camelCase` (`lireCapteurs`, `chargerZone`).
- Constantes et macros : `MAJUSCULES_AVEC_UNDERSCORES`.
- Messages affichés au port série : préfixés par le module : `[TG]`, `[DHT]`, `[DECISION]`, `[FLASH]`, `[MQTT]`, `[ENERGIE]`.
- Un module = `nom.h` + `nom.cpp`. On ne modifie que SES fichiers.

## 2. Structures partagées (définies dans `types.h`)
`Mesure`, `Zone`, `Enregistrement`. Les modifier = PR + prévenir les 3 autres.

## 3. Fonctions de chaque module (signatures figées)

| Module | Responsable | Fonction |
|---|---|---|
| capteurs | Feriel | `Mesure lireCapteurs()` |
| decision | Feriel | `bool traiterMesure(const Mesure&, const Zone&)` → true si au moins une grandeur hors zone |
| telegram | Feriel | `bool envoyerTelegram(const String&)` |
| reseau | Feriel | `bool connecterWiFi(uint32_t)`, `uint32_t maintenant()` |
| stockage | Lina | `Zone chargerZone()`, `void sauverZone(const Zone&)`, `void ajouterHistorique(const Enregistrement&)`, `int lireHistorique(Enregistrement*, int)` (du plus récent au plus ancien) |
| mqtt_dashboard | Ranim | `bool mqttPublierMesure(const Enregistrement&, bool)`, `bool mqttPublierHistorique(const Enregistrement*, int)`, `bool mqttRecevoirReglages(Zone&)` |
| energie | Ons | `void dormir(uint32_t minutes)` |

Besoin d'une autre signature ? On en parle, on met à jour ce tableau, puis on code.

## 4. Formats JSON (UTF-8)

Mesure (TOPIC_MESURE) et lignes d'historique :
```json
{"ts": 1764500000, "t": 24.5, "h": 55.2, "air": 32, "etat": "OK"}
```
`etat` vaut `"OK"` ou `"ALERTE"`. `ts` = secondes epoch UTC (0 si heure inconnue).

Historique (TOPIC_HISTORIQUE) : tableau des 20 dernières lignes, la plus récente en premier.

Réglages (TOPIC_REGLAGES) :
```json
{"tMin": 18, "tMax": 28, "hMin": 40, "hMax": 70, "airMax": 60, "dureeMin": 30, "periodeMin": 15}
```

## 5. Topics MQTT (définis dans `config.h`)
Préfixe unique `insat/rt3/plantes/<identifiant-equipe>` (le broker est partagé avec d'autres groupes).
`/mesure`, `/historique`, `/etat`, `/reglages` : tous publiés en **retained** pour que le dashboard
fonctionne même quand l'ESP32 dort.

## 6. Règles techniques
- Ce qui doit survivre au deep sleep et change souvent (compteurs) : mémoire **RTC** (`RTC_DATA_ATTR`). Ce qui doit survivre
  à une coupure de courant (réglages, historique) : **Flash**. Ne jamais écrire en Flash à chaque seconde (usure).
- Broches : ADC1 uniquement (GPIO 32 à 39) pour les capteurs analogiques, car l'ADC2 est inutilisable avec le Wi-Fi.
- Le Wi-Fi est connecté **une seule fois** par réveil (`firmware.ino`). `connecterWiFi()` retourne vite s'il l'est déjà.
- Toute fonction réseau retourne `false` en cas d'échec et ne bloque jamais plus de ~15 s.
- Pas de `delay()` long en dehors de `capteurs.cpp`.
- Secrets (jeton Telegram, mots de passe) : uniquement dans `secrets.h`, jamais commité, jamais dans une capture d'écran.

## 7. Workflow Git
- `main` compile toujours dans Wokwi. Personne ne pousse directement dessus (après la mise en place initiale).
- Une branche par fonctionnalité : `feat/<module>-<prenom>` (ex. `feat/stockage-lina`), corrections : `fix/<module>-<prenom>`.
- Commits courts au format `type(module): message` avec `feat`, `fix`, `docs`, `refactor`, `test`.
  Exemples : `feat(capteurs): moyenne sur 16 lectures ADC`, `docs(rapport): plan besoins et public`.
- Avant d'ouvrir une PR : `git pull --rebase origin main`, puis vérifier que ça compile.
- Pull Request obligatoire, relue par au moins une autre personne, puis « Squash and merge ».
- Un conflit sur un fichier d'une autre personne = on la prévient, on ne tranche pas seule.

## 8. Définition de « terminé » pour un module
1. Compile dans Wokwi avec `firmware.ino`.
2. Testé avec le jeu de tests du module (captures dans `docs/tests/`).
3. Diagramme correspondant à jour dans `docs/diagrammes/`.
4. Case cochée dans le README.