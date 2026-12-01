#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>   // version 7 requise (JsonDocument)
#include "config.h"
#include "reseau.h"
#include "telegram.h"

bool envoyerTelegram(const String& texte) {
  if (!connecterWiFi()) { Serial.println("[TG] pas de Wi-Fi"); return false; }

  WiFiClientSecure client;
  client.setInsecure();   // projet scolaire : certificat non vérifié (à signaler dans le rapport)

  HTTPClient http;
  String url = String("https://api.telegram.org/bot") + BOT_TOKEN + "/sendMessage";
  if (!http.begin(client, url)) return false;
  http.addHeader("Content-Type", "application/json");

  JsonDocument doc;
  doc["chat_id"] = CHAT_ID;
  doc["text"]    = texte;
  String corps;
  serializeJson(doc, corps);   // gère accents et emojis (UTF-8)

  int code = http.POST(corps);
  Serial.printf("[TG] HTTP %d\n", code);
  http.end();
  return code == 200;
}