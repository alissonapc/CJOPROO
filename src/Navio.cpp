/**
 * @file Navio.cpp
 * @brief Implementação da classe Navio e dos seus tipos concretos.
 */
#include "Navio.h"

#include "Config.h"
#include "Utilitarios.h"

#include <cmath>

// ===================================================================
// Navio (classe base)
// ===================================================================

Navio::Navio(Vector2 posicao, int direcao, float velocidade, int pontos,
             float raioColisao, float comprimento)
    : ObjetoJogo(posicao),
      direcao(direcao),
      velocidade(velocidade),
      pontos(pontos),
      raioColisao(raioColisao),
      comprimento(comprimento),
      yRota(posicao.y),
      yAlvo(posicao.y),
      rochaDesviada(nullptr),
      naufragado(false),
      saiuEmSeguranca(false),
      tempoNaufragio(0.0f),
      tempo(Util::Aleatorio(0.0f, 5.0f))
{
}

void Navio::Atualizar(float dt)
{
    tempo += dt;

    // Navio naufragado: apenas afunda até sumir.
    if (naufragado) {
        tempoNaufragio += dt;
        if (tempoNaufragio >= DURACAO_NAUFRAGIO) ativo = false;
        return;
    }

    // Avança na direção da rota
    posicao.x += velocidade * direcao * dt;

    // Manobra vertical suave em direção ao y alvo (desvio ou retorno)
    const float diferenca = yAlvo - posicao.y;
    const float passo = Config::VELOCIDADE_LATERAL * dt;
    if (std::fabs(diferenca) <= passo) {
        posicao.y = yAlvo;
    } else {
        posicao.y += (diferenca > 0.0f) ? passo : -passo;
    }

    // Saiu do outro lado da tela: chegou ao destino em segurança!
    const float margem = comprimento;
    if ((direcao > 0 && posicao.x > Config::LARGURA_TELA + margem) ||
        (direcao < 0 && posicao.x < -margem)) {
        saiuEmSeguranca = true;
        ativo = false;
    }
}

void Navio::IniciarDesvio(const Rocha* rocha, float novoY)
{
    rochaDesviada = rocha;
    yAlvo = novoY;
}

void Navio::RetornarRota()
{
    rochaDesviada = nullptr;
    yAlvo = yRota;
}

void Navio::Naufragar()
{
    naufragado = true;
    tempoNaufragio = 0.0f;
}

Vector2 Navio::Local(Vector2 centro, float dx, float dy) const
{
    return { centro.x + dx * static_cast<float>(direcao), centro.y + dy };
}

void Navio::Desenhar() const
{
    // Balanço das ondas
    Vector2 centro = { posicao.x, posicao.y + std::sin(tempo * 2.2f) * 2.0f };
    float alfa = 1.0f;

    if (naufragado) {
        // Afunda: desce e fica transparente
        const float t = tempoNaufragio / DURACAO_NAUFRAGIO;
        centro.y += t * 14.0f;
        alfa = 1.0f - t;

        // Bolhas subindo
        for (int i = 0; i < 5; i++) {
            const float fase = std::fmod(tempoNaufragio * 1.5f + i * 0.37f, 1.0f);
            DrawCircleLines(static_cast<int>(posicao.x - 20 + i * 10),
                            static_cast<int>(posicao.y + 6 - fase * 30),
                            2.0f + fase * 3.0f, Fade(RAYWHITE, 1.0f - fase));
        }
    }

    // Esteira de espuma atrás do navio
    if (!naufragado) {
        for (int i = 1; i <= 4; i++) {
            const Vector2 p = Local(centro, -comprimento / 2.0f - i * 9.0f, 4.0f);
            DrawCircle(static_cast<int>(p.x), static_cast<int>(p.y), 4.0f - i * 0.7f, Fade(RAYWHITE, 0.35f - i * 0.07f));
        }
    }

    DesenharCasco(centro, alfa);  // parte específica de cada tipo (polimorfismo)
}

void Navio::DesenharLuzes() const
{
    if (naufragado) return;
    // Luz de navegação na proa
    const Vector2 proa = Local(posicao, comprimento / 2.0f, -6.0f);
    DrawCircleGradient(static_cast<int>(proa.x), static_cast<int>(proa.y), 16.0f,
                       Fade(direcao > 0 ? GREEN : RED, 0.5f), BLANK);
    // Luz da cabine
    DrawCircleGradient(static_cast<int>(posicao.x), static_cast<int>(posicao.y - 10), 22.0f,
                       Fade(Color{255, 220, 150, 255}, 0.25f), BLANK);
}

// ===================================================================
// Barco de pesca
// ===================================================================

BarcoPesca::BarcoPesca(Vector2 posicao, int direcao)
    : Navio(posicao, direcao, 105.0f, 50, 16.0f, 50.0f)
{
}

void BarcoPesca::DesenharCasco(Vector2 c, float alfa) const
{
    // Casco de madeira
    Util::Quadrilatero(Local(c, -20, -6), Local(c, 26, -6), Local(c, 18, 7), Local(c, -18, 7),
                       Fade(Color{120, 75, 40, 255}, alfa));
    Util::Quadrilatero(Local(c, -20, -6), Local(c, 26, -6), Local(c, 25, -3), Local(c, -20, -3),
                       Fade(Color{220, 200, 160, 255}, alfa));
    // Cabine
    Util::Quadrilatero(Local(c, -14, -18), Local(c, -1, -18), Local(c, -1, -6), Local(c, -14, -6),
                       Fade(Color{230, 230, 220, 255}, alfa));
    Util::Quadrilatero(Local(c, -11, -15), Local(c, -4, -15), Local(c, -4, -10), Local(c, -11, -10),
                       Fade(Color{255, 210, 120, 255}, alfa));
    // Antena e vara de pesca
    const Vector2 a1 = Local(c, -8, -18), a2 = Local(c, -8, -30);
    DrawLineEx(a1, a2, 2.0f, Fade(DARKGRAY, alfa));
    const Vector2 v1 = Local(c, 12, -6), v2 = Local(c, 28, -24);
    DrawLineEx(v1, v2, 1.5f, Fade(Color{90, 60, 30, 255}, alfa));
}

// ===================================================================
// Veleiro
// ===================================================================

Veleiro::Veleiro(Vector2 posicao, int direcao)
    : Navio(posicao, direcao, 85.0f, 80, 18.0f, 52.0f)
{
}

void Veleiro::DesenharCasco(Vector2 c, float alfa) const
{
    // Casco
    Util::Quadrilatero(Local(c, -22, -4), Local(c, 26, -4), Local(c, 18, 7), Local(c, -18, 7),
                       Fade(Color{235, 235, 240, 255}, alfa));
    Util::Quadrilatero(Local(c, -20, 3), Local(c, 21, 3), Local(c, 18, 7), Local(c, -18, 7),
                       Fade(Color{30, 60, 120, 255}, alfa));
    // Mastro
    DrawLineEx(Local(c, 0, -4), Local(c, 0, -46), 2.0f, Fade(Color{110, 80, 50, 255}, alfa));
    // Vela principal e vela de proa (bujarrona)
    Util::Triangulo(Local(c, 2, -44), Local(c, 2, -8), Local(c, 24, -8), Fade(Color{245, 240, 225, 255}, alfa));
    Util::Triangulo(Local(c, -2, -40), Local(c, -2, -8), Local(c, -18, -8), Fade(Color{220, 215, 200, 255}, alfa));
    // Bandeira
    Util::Triangulo(Local(c, 0, -46), Local(c, 0, -40), Local(c, -8, -43), Fade(RED, alfa));
}

// ===================================================================
// Cargueiro
// ===================================================================

Cargueiro::Cargueiro(Vector2 posicao, int direcao)
    : Navio(posicao, direcao, 58.0f, 150, 24.0f, 96.0f)
{
}

void Cargueiro::DesenharCasco(Vector2 c, float alfa) const
{
    // Casco de aço
    Util::Quadrilatero(Local(c, -44, -6), Local(c, 50, -6), Local(c, 40, 10), Local(c, -42, 10),
                       Fade(Color{150, 40, 40, 255}, alfa));
    Util::Quadrilatero(Local(c, -44, -6), Local(c, 50, -6), Local(c, 47, -2), Local(c, -44, -2),
                       Fade(Color{60, 60, 65, 255}, alfa));

    // Contêineres coloridos
    const Color cores[5] = {
        {40, 110, 170, 255}, {200, 140, 40, 255}, {60, 140, 80, 255},
        {170, 60, 60, 255},  {120, 120, 130, 255}
    };
    for (int i = 0; i < 5; i++) {
        const float x0 = -26.0f + i * 13.0f;
        Util::Quadrilatero(Local(c, x0, -18), Local(c, x0 + 12, -18), Local(c, x0 + 12, -6), Local(c, x0, -6),
                           Fade(cores[i], alfa));
    }
    // Ponte de comando e chaminé
    Util::Quadrilatero(Local(c, -42, -28), Local(c, -31, -28), Local(c, -31, -6), Local(c, -42, -6),
                       Fade(Color{235, 235, 230, 255}, alfa));
    Util::Quadrilatero(Local(c, -40, -25), Local(c, -33, -25), Local(c, -33, -21), Local(c, -40, -21),
                       Fade(Color{255, 210, 120, 255}, alfa));
    Util::Quadrilatero(Local(c, -39, -36), Local(c, -34, -36), Local(c, -34, -28), Local(c, -39, -28),
                       Fade(Color{30, 30, 30, 255}, alfa));
}
