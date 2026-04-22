#pragma once
#include <Arduino.h>

int8_t detectarCampeao();
void   salvarResultado();
void   resetPlacar();        // salva histórico (se houver jogo) e zera o placar
void   piscarCampeao(uint8_t timeCampeao);
void   atualizarDisplay();
