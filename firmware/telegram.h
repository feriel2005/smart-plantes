#pragma once
#include <Arduino.h>

// Envoie un message Telegram (HTTPS vers api.telegram.org).
// Retourne true UNIQUEMENT si Telegram a répondu HTTP 200.
bool envoyerTelegram(const String& texte);