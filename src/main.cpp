/*
 * ============================================================
 *  PLACAR DE VÔLEI — ESP32 + 4× MAX7219 8×8 + 4 Botões
 * ============================================================
 *
 *  LIGAÇÕES (ESP32 DevKit → Módulo 4-em-1 MAX7219)
 *  ─────────────────────────────────────────────────
 *  ESP32 GPIO 23  →  DIN
 *  ESP32 GPIO 18  →  CLK
 *  ESP32 GPIO  5  →  CS
 *  ESP32 3.3 V    →  VCC
 *  ESP32 GND      →  GND
 *
 *  BOTÕES (um lado no pino GPIO, outro lado no GND)
 *  ─────────────────────────────────────────────────
 *  GPIO 12  →  Time A  +1
 *  GPIO 13  →  Time A  -1
 *  GPIO 14  →  Time B  +1
 *  GPIO 27  →  Time B  -1
 *
 *  Display:  [ A A   B B ]
 *            [ 0 9   9 9 ]
 *
 *  Nota: se os dígitos aparecerem invertidos/espelhados,
 *  troque HARDWARE_TYPE para MD_MAX72XX::GENERIC_HW
 * ============================================================
 */

#include <Arduino.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <WebServer.h>
#include "globals.h"
#include "display.h"
#include "game.h"
#include "api.h"

// ─── Definição das variáveis globais ─────────────────────────────────────────
MD_MAX72XX M(HARDWARE_TYPE, PIN_DATA, PIN_CLK, PIN_CS, MAX_DEVICES);
WebServer  server(80);

int  scoreA = 0;
int  scoreB = 0;

char nomeA[32]    = "Time A";
char nomeB[32]    = "Time B";
int  pontuacaoMax = 25;

Resultado historico[MAX_HISTORICO];
int  totalResultados = 0;
bool resultadoSalvo  = false;
uint32_t partidaInicio = 0;

// ─── Estado dos botões ────────────────────────────────────────────────────────
static const uint8_t BTN_PINS[4]      = {BTN_A_MAIS, BTN_A_MENOS, BTN_B_MAIS, BTN_B_MENOS};
static bool          btnState[4]      = {HIGH, HIGH, HIGH, HIGH};
static bool          btnLastRead[4]   = {HIGH, HIGH, HIGH, HIGH};
static uint32_t      btnDebounce[4]   = {0};
static uint32_t      pressStart[4]    = {0, 0, 0, 0};
static bool          pressCanceled[4] = {false, false, false, false};
static bool          resetHandled     = false;

// ─────────────────────────────────────────────────────────────────────────────

void setup() {
    for (uint8_t i = 0; i < 4; i++) {
        pinMode(BTN_PINS[i], INPUT_PULLUP);
        btnState[i]    = HIGH;
        btnLastRead[i] = HIGH;
    }

    M.begin();
    M.control(MD_MAX72XX::INTENSITY, BRILHO);
    M.clear();

    setupWifi();
    atualizarDisplay();
}

void loop() {
    server.handleClient();

    for (uint8_t i = 0; i < 4; i++) {
        bool leitura = digitalRead(BTN_PINS[i]);

        if (leitura != btnLastRead[i]) {
            btnDebounce[i] = millis();
        }

        if ((millis() - btnDebounce[i]) > DEBOUNCE_MS && leitura != btnState[i]) {
            btnState[i] = leitura;
            uint32_t agora = millis();

            if (leitura == LOW) {
                pressStart[i]    = agora;
                pressCanceled[i] = false;
            } else {
                bool toqueCurto = (pressStart[i] != 0) && ((agora - pressStart[i]) <= SHORT_PRESS_MS);
                if (toqueCurto && !pressCanceled[i]) {
                    switch (i) {
                        case 0: if (btnState[1] == HIGH && scoreA < 99) scoreA++; break;  // A +1
                        case 1: if (btnState[0] == HIGH && scoreA >  0) scoreA--; break;  // A -1
                        case 2: if (btnState[3] == HIGH && scoreB < 99) scoreB++; break;  // B +1
                        case 3: if (btnState[2] == HIGH && scoreB >  0) scoreB--; break;  // B -1
                    }
                    // Inicia cronômetro no primeiro ponto da partida
                    if (partidaInicio == 0 && (scoreA > 0 || scoreB > 0))
                        partidaInicio = millis();
                    atualizarDisplay();
                    int8_t campeao = detectarCampeao();
                    if (campeao != 0) piscarCampeao((uint8_t)campeao);
                }
                pressStart[i] = 0;
            }
        }

        btnLastRead[i] = leitura;
    }

    uint8_t pressedCount = 0;
    for (uint8_t i = 0; i < 4; i++) {
        if (btnState[i] == LOW) pressedCount++;
    }

    bool comboAny = (pressedCount >= 2);
    if (comboAny) {
        if (!resetHandled) {
            resetPlacar();
            resetHandled = true;
        }
        for (uint8_t i = 0; i < 4; i++) {
            if (btnState[i] == LOW) pressCanceled[i] = true;
        }
    } else {
        resetHandled   = false;
        resultadoSalvo = false;  // permite novo jogo após reset físico
    }
}
