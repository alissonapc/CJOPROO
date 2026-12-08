/**
 * @file Utilitarios.h
 * @brief Funções auxiliares de desenho e números aleatórios.
 */
#pragma once

#include "raylib.h"

namespace Util {

    /// Retorna um número real aleatório entre min e max.
    float Aleatorio(float min, float max);

    /// Distância entre dois pontos.
    float Distancia(Vector2 a, Vector2 b);

    /**
     * Desenha um triângulo sem se preocupar com a ordem dos vértices.
     * A Raylib só desenha triângulos em sentido anti-horário; esta
     * função corrige a ordem automaticamente (útil quando espelhamos
     * desenhos, como os navios que andam para a esquerda).
     */
    void Triangulo(Vector2 a, Vector2 b, Vector2 c, Color cor);

    /// Desenha um quadrilátero qualquer (a, b, c, d em sequência).
    void Quadrilatero(Vector2 a, Vector2 b, Vector2 c, Vector2 d, Color cor);

    /// Desenha um texto centralizado horizontalmente na posição x informada.
    void TextoCentralizado(const char* texto, float x, float y, int tamanho, Color cor);

    /// Desenha um texto com uma sombra escura, para facilitar a leitura.
    void TextoComSombra(const char* texto, float x, float y, int tamanho, Color cor);

} // namespace Util
