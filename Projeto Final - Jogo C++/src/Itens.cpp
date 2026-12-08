/**
 * @file Itens.cpp
 * @brief Implementação do Deposito e do BarrilOleo.
 */
#include "Itens.h"

#include "Config.h"
#include "Utilitarios.h"

#include <cmath>

// ===================================================================
// Depósito
// ===================================================================

Deposito::Deposito(Vector2 posicaoBase)
    : ObjetoJogo(posicaoBase), tempo(0.0f)
{
}

void Deposito::Atualizar(float dt)
{
    tempo += dt;
}

void Deposito::Desenhar() const
{
    const float x = posicao.x;
    const float y = posicao.y;  // base da casa

    DrawEllipse(static_cast<int>(x), static_cast<int>(y), 52, 9, Fade(BLACK, 0.3f));

    // Paredes, telhado e porta
    DrawRectangle(static_cast<int>(x - 42), static_cast<int>(y - 46), 84, 46, Color{150, 120, 90, 255});
    Util::Triangulo({x - 50, y - 46}, {x + 50, y - 46}, {x, y - 80}, Color{110, 50, 40, 255});
    DrawRectangle(static_cast<int>(x - 9), static_cast<int>(y - 28), 18, 28, Color{80, 50, 30, 255});

    // Janelas
    DrawRectangle(static_cast<int>(x - 34), static_cast<int>(y - 36), 16, 12, Color{255, 210, 120, 255});
    DrawRectangle(static_cast<int>(x + 18), static_cast<int>(y - 36), 16, 12, Color{255, 210, 120, 255});

    // Barris empilhados ao lado
    for (int i = 0; i < 3; i++) {
        const float bx = x + 50 + (i % 2) * 14;
        const float by = y - 12 - (i / 2) * 14;
        DrawRectangle(static_cast<int>(bx), static_cast<int>(by), 12, 13, Color{160, 55, 35, 255});
        DrawLine(static_cast<int>(bx), static_cast<int>(by + 4), static_cast<int>(bx + 12), static_cast<int>(by + 4), Color{90, 30, 20, 255});
    }

    // Placa
    DrawRectangle(static_cast<int>(x - 30), static_cast<int>(y - 62), 60, 12, Color{220, 200, 150, 255});
    Util::TextoCentralizado("OLEO", x, y - 61, 10, Color{60, 40, 20, 255});
}

void Deposito::DesenharLuz() const
{
    const float pulso = 0.25f + 0.05f * std::sin(tempo * 3.0f);
    DrawCircleGradient(static_cast<int>(posicao.x - 26), static_cast<int>(posicao.y - 30), 45.0f,
                       Fade(Color{255, 200, 120, 255}, pulso), BLANK);
    DrawCircleGradient(static_cast<int>(posicao.x + 26), static_cast<int>(posicao.y - 30), 45.0f,
                       Fade(Color{255, 200, 120, 255}, pulso), BLANK);
}

// ===================================================================
// Barril de óleo
// ===================================================================

BarrilOleo::BarrilOleo(Vector2 posicao)
    : ObjetoJogo(posicao), tempoRestante(Config::DURACAO_BARRIL)
{
}

void BarrilOleo::Atualizar(float dt)
{
    tempoRestante -= dt;
    if (tempoRestante <= 0.0f) ativo = false;
}

void BarrilOleo::Desenhar() const
{
    // Nos últimos 4 segundos o barril pisca, avisando que vai sumir
    if (tempoRestante < 4.0f && std::fmod(tempoRestante, 0.4f) < 0.2f) return;

    const int x = static_cast<int>(posicao.x);
    const int y = static_cast<int>(posicao.y);
    DrawEllipse(x, y, 10, 3, Fade(BLACK, 0.35f));
    DrawRectangle(x - 8, y - 20, 16, 20, Color{175, 60, 35, 255});
    DrawRectangle(x - 8, y - 15, 16, 2, Color{100, 35, 20, 255});
    DrawRectangle(x - 8, y - 6, 16, 2, Color{100, 35, 20, 255});
    DrawEllipse(x, y - 20, 8, 3, Color{200, 80, 50, 255});

    // Seta indicativa flutuando
    const float flutua = std::sin(tempoRestante * 5.0f) * 3.0f;
    Util::Triangulo({posicao.x - 5, posicao.y - 34 + flutua}, {posicao.x + 5, posicao.y - 34 + flutua},
                    {posicao.x, posicao.y - 27 + flutua}, YELLOW);
}
