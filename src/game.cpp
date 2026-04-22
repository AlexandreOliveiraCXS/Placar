#include "game.h"
#include "globals.h"
#include "display.h"

int8_t detectarCampeao() {
    if (scoreA >= pontuacaoMax && (scoreA - scoreB) >= 2) return 1;
    if (scoreB >= pontuacaoMax && (scoreB - scoreA) >= 2) return 2;
    return 0;
}

void salvarResultado() {
    if (resultadoSalvo) return;
    Resultado r;
    strncpy(r.nomeA, nomeA, 31); r.nomeA[31] = '\0';
    strncpy(r.nomeB, nomeB, 31); r.nomeB[31] = '\0';
    r.scoreA    = scoreA;
    r.scoreB    = scoreB;
    r.max       = pontuacaoMax;
    r.duracaoMs = (partidaInicio > 0) ? (millis() - partidaInicio) : 0;
    if (totalResultados < MAX_HISTORICO) {
        historico[totalResultados++] = r;
    } else {
        for (int i = 0; i < MAX_HISTORICO - 1; i++) historico[i] = historico[i + 1];
        historico[MAX_HISTORICO - 1] = r;
    }
    resultadoSalvo = true;
}

void resetPlacar() {
    salvarResultado();
    scoreA        = 0;
    scoreB        = 0;
    partidaInicio = 0;  // zera cronômetro para a próxima partida
    resultadoSalvo = false;
    atualizarDisplay();
}

void piscarCampeao(uint8_t timeCampeao) {
    salvarResultado();
    const char* nome = (timeCampeao == 1) ? nomeA : nomeB;
    char nomeUp[32] = {};          // inicializa tudo com '\0' antes de preencher
    for (uint8_t i = 0; i < 31 && nome[i]; i++)
        nomeUp[i] = toupper((unsigned char)nome[i]);
    char msg[48];
    snprintf(msg, sizeof(msg), "%s CAMPEAO", nomeUp);
    mostrarTextoRolando(msg, 70);
    resetPlacar();
}

void atualizarDisplay() {
    M.clear();
    // Time A: começa no 2º LED da esquerda (X=1)
    desenharDoisDigitos(PLACAR_A_X, DIGIT_Y, scoreA);
    // Time B: bloco termina no penúltimo LED da direita (X=30)
    uint8_t placarBX = PLACAR_B_RIGHT_X - (SCORE_W - 1);
    desenharDoisDigitos(placarBX, DIGIT_Y, scoreB);
}
