/**
 * @file Faroleiro.cpp
 * @brief Implementação do personagem Faroleiro.
 */
#include "Faroleiro.h"

#include "Config.h"

#include <cmath>

Faroleiro::Faroleiro(Vector2 posicaoInicial)
    : ObjetoJogo(posicaoInicial),
      velocidade(Config::VELOCIDADE_FAROLEIRO),
      oleo(Config::CAPACIDADE_OLEO),
      capacidade(Config::CAPACIDADE_OLEO),
      olhando(1),
      andando(false),
      animacaoPasso(0.0f)
{
}

void Faroleiro::Reiniciar(Vector2 posicaoInicial)
{
    posicao = posicaoInicial;
    oleo = capacidade;
    olhando = 1;
}

void Faroleiro::Atualizar(float dt)
{
    // Direção a partir das setas ou WASD
    Vector2 direcao = {0.0f, 0.0f};
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) direcao.x += 1.0f;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) direcao.x -= 1.0f;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) direcao.y += 1.0f;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) direcao.y -= 1.0f;

    andando = (direcao.x != 0.0f || direcao.y != 0.0f);
    if (andando) {
        // Normaliza para não andar mais rápido na diagonal
        const float tamanho = std::sqrt(direcao.x * direcao.x + direcao.y * direcao.y);
        posicao.x += direcao.x / tamanho * velocidade * dt;
        posicao.y += direcao.y / tamanho * velocidade * dt;
        if (direcao.x != 0.0f) olhando = (direcao.x > 0.0f) ? 1 : -1;
        animacaoPasso += dt * 10.0f;
    }

    // O faroleiro não entra no mar nem sai da tela
    const float minX = 20.0f, maxX = Config::LARGURA_TELA - 20.0f;
    const float minY = Config::LINHA_COSTA + 30.0f, maxY = Config::ALTURA_TELA - 12.0f;
    if (posicao.x < minX) posicao.x = minX;
    if (posicao.x > maxX) posicao.x = maxX;
    if (posicao.y < minY) posicao.y = minY;
    if (posicao.y > maxY) posicao.y = maxY;
}

void Faroleiro::UsarOleo()
{
    if (oleo > 0) oleo--;
}

void Faroleiro::ReceberOleo(int quantidade)
{
    oleo += quantidade;
    if (oleo > capacidade) oleo = capacidade;
}

void Faroleiro::Desenhar() const
{
    // posicao = pés do personagem
    const float x = posicao.x;
    const float y = posicao.y;
    const float passo = andando ? std::sin(animacaoPasso) * 3.0f : 0.0f;

    // Sombra
    DrawEllipse(static_cast<int>(x), static_cast<int>(y), 12, 4, Fade(BLACK, 0.35f));

    // Pernas (botas)
    DrawRectangle(static_cast<int>(x - 6), static_cast<int>(y - 10 + passo), 5, 10, Color{40, 40, 50, 255});
    DrawRectangle(static_cast<int>(x + 1), static_cast<int>(y - 10 - passo), 5, 10, Color{40, 40, 50, 255});

    // Capa de chuva amarela
    DrawRectangleRounded({x - 10, y - 32, 20, 24}, 0.4f, 4, Color{240, 200, 40, 255});
    DrawLine(static_cast<int>(x), static_cast<int>(y - 30), static_cast<int>(x), static_cast<int>(y - 10),
             Color{200, 160, 20, 255});

    // Cabeça e chapéu
    DrawCircle(static_cast<int>(x), static_cast<int>(y - 38), 7, Color{240, 200, 160, 255});
    DrawRectangle(static_cast<int>(x - 11), static_cast<int>(y - 44), 22, 4, Color{220, 180, 30, 255});
    DrawRectangle(static_cast<int>(x - 6), static_cast<int>(y - 50), 12, 7, Color{220, 180, 30, 255});
    // Olho (indica para onde está olhando)
    DrawCircle(static_cast<int>(x + 3 * olhando), static_cast<int>(y - 38), 1.5f, BLACK);

    // Lanterna na mão
    const float xm = x + 13.0f * olhando;
    DrawLine(static_cast<int>(x + 8 * olhando), static_cast<int>(y - 22), static_cast<int>(xm), static_cast<int>(y - 18), DARKGRAY);
    DrawRectangle(static_cast<int>(xm - 3), static_cast<int>(y - 18), 6, 8, Color{255, 220, 120, 255});

    // Galões nas costas (um quadradinho por galão)
    for (int i = 0; i < oleo; i++) {
        DrawRectangle(static_cast<int>(x - 12 * olhando - 3), static_cast<int>(y - 30 + i * 7), 6, 6, Color{180, 60, 40, 255});
    }
}

void Faroleiro::DesenharLuz() const
{
    const float xm = posicao.x + 13.0f * olhando;
    DrawCircleGradient(static_cast<int>(xm), static_cast<int>(posicao.y - 14), 75.0f,
                       Fade(Color{255, 220, 140, 255}, 0.35f), BLANK);
}
