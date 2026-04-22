#pragma once
#include <Arduino.h>

void setPixelLogico(uint8_t y, uint8_t x, bool on);
void desenharCaractere(int16_t x, uint8_t y, char c);
uint16_t larguraTexto(const char* txt);
void mostrarTextoRolando(const char* txt, uint16_t frameMs);
void desenharDigito(uint8_t x, uint8_t y, uint8_t d);
void desenharDoisDigitos(uint8_t x, uint8_t y, uint8_t valor);
