#pragma once
#include <Arduino.h>
#include <MD_MAX72xx.h>
#include <WebServer.h>

// ─── Hardware ─────────────────────────────────────────────────────────────────
#define HARDWARE_TYPE     MD_MAX72XX::FC16_HW  // módulos 4-em-1 comuns (China)
#define MAX_DEVICES       4                     // 4 módulos 8×8 encadeados
#define PIN_CS            5
#define PIN_DATA          23
#define PIN_CLK           18

// ─── Pinos dos botões ─────────────────────────────────────────────────────────
#define BTN_A_MAIS        12   // Time A  +1
#define BTN_A_MENOS       13   // Time A  -1
#define BTN_B_MAIS        14   // Time B  +1
#define BTN_B_MENOS       27   // Time B  -1

#define DEBOUNCE_MS       50   // tempo de debounce em milissegundos
#define BRILHO             8   // 0 (mín) … 15 (máx)
#define SHORT_PRESS_MS    500  // clique curto máximo para alterar placar
#define CHECK_HOLD_MS     3000 // segurar 1 botão por 3s para verificar campeão

// ─── Geometria do display ─────────────────────────────────────────────────────
#define DIGIT_W           5
#define DIGIT_H           7
#define DIGIT_GAP         1
#define TOTAL_COLS        (MAX_DEVICES * 8)
#define SCORE_W           (DIGIT_W * 2 + DIGIT_GAP)
#define DIGIT_Y           0
#define PLACAR_A_X        1
#define PLACAR_B_RIGHT_X  30

// ─── WiFi ─────────────────────────────────────────────────────────────────────
#define AP_SSID           "Placar-Volei"
#define AP_PASS           "12345678"

// ─── Histórico ────────────────────────────────────────────────────────────────
#define MAX_HISTORICO     20

struct Resultado {
    char     nomeA[32];
    char     nomeB[32];
    int      scoreA;
    int      scoreB;
    int      max;        // pontuacaoMax vigente na partida
    uint32_t duracaoMs;  // duração da partida em milissegundos
};

// ─── Variáveis globais (definidas em main.cpp) ────────────────────────────────
extern MD_MAX72XX M;
extern WebServer  server;

extern int   scoreA;
extern int   scoreB;

extern char  nomeA[32];
extern char  nomeB[32];
extern int   pontuacaoMax;

extern uint32_t partidaInicio;  // millis() do primeiro ponto; 0 = partida não iniciada

extern Resultado historico[MAX_HISTORICO];
extern int       totalResultados;
extern bool      resultadoSalvo;
