/**
 * @file Utilitarios.cpp
 * @brief Implementação das funções auxiliares.
 */
#include "Utilitarios.h"

#include <cmath>

namespace Util {

float Aleatorio(float min, float max)
{
    // GetRandomValue trabalha com inteiros; usamos 10000 passos para ter precisão.
    const float t = static_cast<float>(GetRandomValue(0, 10000)) / 10000.0f;
    return min + (max - min) * t;
}

float Distancia(Vector2 a, Vector2 b)
{
    const float dx = a.x - b.x;
    const float dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

void Triangulo(Vector2 a, Vector2 b, Vector2 c, Color cor)
{
    // Produto vetorial: o sinal indica o sentido (horário/anti-horário).
    const float cruz = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (cruz < 0.0f) {
        DrawTriangle(a, b, c, cor);
    } else {
        DrawTriangle(a, c, b, cor);
    }
}

void Quadrilatero(Vector2 a, Vector2 b, Vector2 c, Vector2 d, Color cor)
{
    Triangulo(a, b, c, cor);
    Triangulo(a, c, d, cor);
}

void TextoCentralizado(const char* texto, float x, float y, int tamanho, Color cor)
{
    const int largura = MeasureText(texto, tamanho);
    DrawText(texto, static_cast<int>(x) - largura / 2, static_cast<int>(y), tamanho, cor);
}

void TextoComSombra(const char* texto, float x, float y, int tamanho, Color cor)
{
    DrawText(texto, static_cast<int>(x) + 2, static_cast<int>(y) + 2, tamanho, Fade(BLACK, 0.7f));
    DrawText(texto, static_cast<int>(x), static_cast<int>(y), tamanho, cor);
}

} // namespace Util
