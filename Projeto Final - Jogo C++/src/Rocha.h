/**
 * @file Rocha.h
 * @brief Rochas no mar. Cada rocha é vigiada por um farol: se o farol
 *        estiver apagado, os navios não a enxergam e podem naufragar.
 */
#pragma once

#include "ObjetoJogo.h"

class Rocha : public ObjetoJogo {
public:
    /**
     * @param posicao     centro da rocha
     * @param indiceFarol índice (no vetor de faróis) do farol que ilumina esta rocha
     */
    Rocha(Vector2 posicao, int indiceFarol);

    void Atualizar(float dt) override;
    void Desenhar() const override;

    int   GetIndiceFarol() const { return indiceFarol; }
    float GetRaio()        const { return RAIO; }

private:
    static constexpr float RAIO = 20.0f;

    int   indiceFarol;
    float tempoEspuma;  ///< controla a animação da espuma ao redor da rocha
};
