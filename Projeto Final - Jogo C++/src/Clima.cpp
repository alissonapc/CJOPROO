/**
 * @file Clima.cpp
 * @brief Implementação da classe Clima.
 */
#include "Clima.h"

#include "Config.h"
#include "Utilitarios.h"

#include <cmath>

Clima::Clima()
    : intensidade(0.0f),
      intensidadeMaxima(0.5f),
      tempo(0.0f),
      proximoRaio(10.0f),
      clarao(0.0f),
      raioPendente(false)
{
    gotas.resize(MAXIMO_GOTAS);
    for (Gota& g : gotas) ReposicionarGota(g, true);
}

void Clima::Reiniciar(float novaIntensidadeMaxima)
{
    intensidadeMaxima = novaIntensidadeMaxima;
    intensidade = 0.0f;
    tempo = 0.0f;
    proximoRaio = Util::Aleatorio(12.0f, 20.0f);
    clarao = 0.0f;
    raioPendente = false;
    pontosRaio.clear();
}

void Clima::ReposicionarGota(Gota& gota, bool alturaAleatoria)
{
    gota.posicao.x   = Util::Aleatorio(-100.0f, static_cast<float>(Config::LARGURA_TELA));
    gota.posicao.y   = alturaAleatoria ? Util::Aleatorio(-50.0f, static_cast<float>(Config::ALTURA_TELA))
                                       : Util::Aleatorio(-60.0f, -10.0f);
    gota.velocidade  = Util::Aleatorio(500.0f, 800.0f);
    gota.comprimento = Util::Aleatorio(8.0f, 16.0f);
}

void Clima::Atualizar(float dt, float progressoNoite)
{
    tempo += dt;

    // A tempestade cresce até o meio da noite e diminui perto do amanhecer,
    // com uma pequena oscilação para não ficar previsível.
    const float curva = std::sin(progressoNoite * PI);
    const float oscilacao = 0.1f * std::sin(tempo * 0.7f);
    intensidade = intensidadeMaxima * (0.25f + 0.75f * curva) + oscilacao;
    if (intensidade < 0.0f) intensidade = 0.0f;
    if (intensidade > 1.0f) intensidade = 1.0f;

    // Chuva: as gotas caem na diagonal (vento) e voltam ao topo
    for (Gota& g : gotas) {
        g.posicao.y += g.velocidade * dt;
        g.posicao.x += g.velocidade * 0.25f * dt;
        if (g.posicao.y > Config::ALTURA_TELA) ReposicionarGota(g, false);
    }

    // Raios só acontecem quando a tempestade está forte
    if (intensidade > 0.4f) {
        proximoRaio -= dt;
        if (proximoRaio <= 0.0f) {
            raioPendente = true;
            clarao = 1.0f;
            proximoRaio = Util::Aleatorio(8.0f, 16.0f) / intensidade;
        }
    }

    if (clarao > 0.0f) {
        clarao -= dt * 2.5f;
        if (clarao <= 0.0f) {
            clarao = 0.0f;
            pontosRaio.clear();
        }
    }
}

bool Clima::ConsumirRaio()
{
    if (!raioPendente) return false;
    raioPendente = false;
    return true;
}

void Clima::DefinirAlvoRaio(Vector2 alvo)
{
    pontosRaio.clear();
    Vector2 atual = {alvo.x + Util::Aleatorio(-80.0f, 80.0f), 0.0f};
    pontosRaio.push_back(atual);
    const int segmentos = 9;
    for (int i = 1; i < segmentos; i++) {
        const float t = static_cast<float>(i) / segmentos;
        Vector2 p = {atual.x + (alvo.x - atual.x) * t + Util::Aleatorio(-25.0f, 25.0f), alvo.y * t};
        pontosRaio.push_back(p);
    }
    pontosRaio.push_back(alvo);
}

void Clima::Desenhar() const
{
    // Quantidade de gotas visíveis proporcional à intensidade
    const int visiveis = static_cast<int>(MAXIMO_GOTAS * intensidade);
    for (int i = 0; i < visiveis; i++) {
        const Gota& g = gotas[i];
        const Vector2 fim = {g.posicao.x + g.comprimento * 0.25f, g.posicao.y + g.comprimento};
        DrawLineV(g.posicao, fim, Fade(Color{170, 190, 230, 255}, 0.45f));
    }

    // Raio em zigue-zague
    if (clarao > 0.0f && pontosRaio.size() > 1) {
        for (size_t i = 1; i < pontosRaio.size(); i++) {
            DrawLineEx(pontosRaio[i - 1], pontosRaio[i], 5.0f, Fade(SKYBLUE, clarao * 0.6f));
            DrawLineEx(pontosRaio[i - 1], pontosRaio[i], 2.0f, Fade(WHITE, clarao));
        }
    }

    // Clarão que ilumina a tela inteira
    if (clarao > 0.0f) {
        DrawRectangle(0, 0, Config::LARGURA_TELA, Config::ALTURA_TELA, Fade(WHITE, clarao * 0.35f));
    }
}
