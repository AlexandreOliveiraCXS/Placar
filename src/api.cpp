#include "api.h"
#include "globals.h"
#include "game.h"
#include "display.h"
#include <WiFi.h>

// ─── Handlers (internos) ──────────────────────────────────────────────────────

static void handleOptions() {
    server.sendHeader("Access-Control-Allow-Origin",  "*");
    server.sendHeader("Access-Control-Allow-Methods", "GET,POST,OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    server.send(204);
}

static void handleConfigGet() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    String json = "{";
    json += "\"nomeA\":\""  + String(nomeA)       + "\",";
    json += "\"nomeB\":\""  + String(nomeB)       + "\",";
    json += "\"max\":"      + String(pontuacaoMax) + ",";
    json += "\"scoreA\":"   + String(scoreA)       + ",";
    json += "\"scoreB\":"   + String(scoreB);
    json += "}";
    server.send(200, "application/json", json);
}

static void handleConfigPost() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    if (!server.hasArg("plain")) {
        server.send(400, "application/json", "{\"erro\":\"sem body\"}");
        return;
    }
    String body = server.arg("plain");

    // Extrai valor de chave JSON string ("chave":"valor") ou numérica ("chave":valor)
    auto extrair = [&](const String& chave) -> String {
        String busca = "\"" + chave + "\":\"";
        int idx = body.indexOf(busca);
        if (idx != -1) {
            int ini = idx + busca.length();
            int fim = body.indexOf('"', ini);
            return body.substring(ini, fim);
        }
        busca = "\"" + chave + "\":";
        idx = body.indexOf(busca);
        if (idx == -1) return "";
        int ini = idx + busca.length();
        int fim = body.indexOf(',', ini);
        if (fim == -1) fim = body.indexOf('}', ini);
        return body.substring(ini, fim);
    };

    String vA   = extrair("nomeA"); vA.trim();
    String vB   = extrair("nomeB"); vB.trim();
    String vMax = extrair("max");   vMax.trim();

    if (vA.length()   > 0) { strncpy(nomeA, vA.c_str(),   31); nomeA[31] = '\0'; }
    if (vB.length()   > 0) { strncpy(nomeB, vB.c_str(),   31); nomeB[31] = '\0'; }
    if (vMax.length() > 0) {
        int v = vMax.toInt();
        if (v >= 1 && v <= 99) pontuacaoMax = v;
    }

    server.send(200, "application/json", "{\"ok\":true}");
    mostrarTextoRolando("CONFS ATUALIZADAS", 20);
    atualizarDisplay();
}

static void handleHistorico() {
    server.sendHeader("Access-Control-Allow-Origin", "*");
    String json = "[";
    for (int i = 0; i < totalResultados; i++) {
        Resultado& r = historico[i];

        char id[80];
        snprintf(id, sizeof(id), "%s%d%s%d%lu",
                 r.nomeA, r.scoreA, r.nomeB, r.scoreB,
                 (unsigned long)(r.duracaoMs / 1000));

        if (i > 0) json += ",";
        json += "{";
        json += "\"id\":\""     + String(id)       + "\",";
        json += "\"nomeA\":\"" + String(r.nomeA)  + "\",";
        json += "\"nomeB\":\"" + String(r.nomeB)  + "\",";
        json += "\"scoreA\":"  + String(r.scoreA) + ",";
        json += "\"scoreB\":"   + String(r.scoreB)              + ",";
        json += "\"duracao\":"  + String(r.duracaoMs / 1000)    + ",";
        json += "\"max\":"      + String(r.max);
        json += "}";
    }
    json += "]";
    server.send(200, "application/json", json);
}

// ─── Inicialização pública ────────────────────────────────────────────────────

void setupWifi() {
    WiFi.softAP(AP_SSID, AP_PASS);

    server.on("/config",    HTTP_GET,     handleConfigGet);
    server.on("/config",    HTTP_POST,    handleConfigPost);
    server.on("/config",    HTTP_OPTIONS, handleOptions);
    server.on("/historico", HTTP_GET,     handleHistorico);
    server.on("/historico", HTTP_OPTIONS, handleOptions);
    server.begin();
}
