#include "display.h"
#include "globals.h"
#include "font.h"

void setPixelLogico(uint8_t y, uint8_t x, bool on) {
    // Corrige espelhamento horizontal comum em alguns arranjos MAX7219.
    uint8_t xFisico = (TOTAL_COLS - 1) - x;
    M.setPoint(y, xFisico, on);
}

static const uint8_t* obterGlyph(char c) {
    switch (c) {
        case 'A': return GLYPH_A;
        case 'B': return GLYPH_B;
        case 'C': return GLYPH_C;
        case 'D': return GLYPH_D;
        case 'E': return GLYPH_E;
        case 'F': return GLYPH_F;
        case 'G': return GLYPH_G;
        case 'H': return GLYPH_H;
        case 'I': return GLYPH_I;
        case 'J': return GLYPH_J;
        case 'K': return GLYPH_K;
        case 'L': return GLYPH_L;
        case 'M': return GLYPH_M;
        case 'N': return GLYPH_N;
        case 'O': return GLYPH_O;
        case 'P': return GLYPH_P;
        case 'Q': return GLYPH_Q;
        case 'R': return GLYPH_R;
        case 'S': return GLYPH_S;
        case 'T': return GLYPH_T;
        case 'U': return GLYPH_U;
        case 'V': return GLYPH_V;
        case 'W': return GLYPH_W;
        case 'X': return GLYPH_X;
        case 'Y': return GLYPH_Y;
        case 'Z': return GLYPH_Z;
        case ' ': return GLYPH_SPACE;
        default:  return GLYPH_SPACE;
    }
}

void desenharCaractere(int16_t x, uint8_t y, char c) {
    const uint8_t* glyph = obterGlyph(c);
    for (uint8_t row = 0; row < DIGIT_H; row++) {
        uint8_t linha = glyph[row];
        for (uint8_t col = 0; col < DIGIT_W; col++) {
            int16_t px = x + col;
            if (px < 0 || px >= TOTAL_COLS) continue;
            bool on = (linha >> (DIGIT_W - 1 - col)) & 0x01;
            setPixelLogico(y + row, (uint8_t)px, on);
        }
    }
}

uint16_t larguraTexto(const char* txt) {
    uint16_t len = 0;
    while (txt[len] != '\0') len++;
    if (len == 0) return 0;
    return (len * (DIGIT_W + 1)) - 1;
}

void mostrarTextoRolando(const char* txt, uint16_t frameMs) {
    uint16_t largura = larguraTexto(txt);
    for (int16_t xBase = TOTAL_COLS; xBase >= -(int16_t)largura; xBase--) {
        M.clear();
        for (uint16_t i = 0; txt[i] != '\0'; i++) {
            int16_t xChar = xBase + (int16_t)i * (DIGIT_W + 1);
            desenharCaractere(xChar, DIGIT_Y, txt[i]);
        }
        delay(frameMs);
    }
}

void desenharDigito(uint8_t x, uint8_t y, uint8_t d) {
    if (d > 9) return;
    for (uint8_t row = 0; row < DIGIT_H; row++) {
        uint8_t linha = DIGITS_5X7[d][row];
        for (uint8_t col = 0; col < DIGIT_W; col++) {
            bool on = (linha >> (DIGIT_W - 1 - col)) & 0x01;
            setPixelLogico(y + row, x + col, on);
        }
    }
}

void desenharDoisDigitos(uint8_t x, uint8_t y, uint8_t valor) {
    desenharDigito(x, y, valor / 10);
    desenharDigito(x + DIGIT_W + DIGIT_GAP, y, valor % 10);
}
