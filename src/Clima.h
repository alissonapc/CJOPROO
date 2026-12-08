/**
 * @file Clima.h
 * @brief Controla a tempestade: chuva, intensidade e raios.
 *
 * Quanto mais forte a tempestade, mais rápido os faróis gastam
 * combustível. Raios podem atingir um farol e roubar parte do óleo.
 */
#pragma once

#include "raylib.h"

#include <vector>

class Clima {
public:
    Clima();

    /// Prepara uma nova noite. @param intensidadeMaxima pico da tempestade (0 a 1).
    void Reiniciar(float intensidadeMaxima);

    /// @param progressoNoite 0 (início) a 1 (amanhecer)
    void Atualizar(float dt, float progressoNoite);

    /// Desenha a chuva, o raio e o clarão.
    void Desenhar() const;

    /// Retorna true (uma única vez) quando um raio acabou de cair.
    bool ConsumirRaio();

    /// Gera o desenho em zigue-zague do raio até o alvo.
    void DefinirAlvoRaio(Vector2 alvo);

    float GetIntensidade() const { return intensidade; }

private:
    struct Gota {
        Vector2 posicao;
        float   velocidade;
        float   comprimento;
    };

    static constexpr int MAXIMO_GOTAS = 450;

    std::vector<Gota>    gotas;
    std::vector<Vector2> pontosRaio;  ///< pontos do zigue-zague do raio
    float intensidade;
    float intensidadeMaxima;
    float tempo;
    float proximoRaio;    ///< segundos até o próximo raio
    float clarao;         ///< intensidade do clarão branco (0 a 1)
    bool  raioPendente;

    void ReposicionarGota(Gota& gota, bool alturaAleatoria);
};
