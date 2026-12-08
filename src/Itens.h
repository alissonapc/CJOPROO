/**
 * @file Itens.h
 * @brief Objetos de apoio do cenário: o depósito de óleo e os barris
 *        trazidos pela maré.
 */
#pragma once

#include "ObjetoJogo.h"

/// Casa do faroleiro / depósito: enche todos os galões do jogador.
class Deposito : public ObjetoJogo {
public:
    explicit Deposito(Vector2 posicaoBase);
    void Atualizar(float dt) override;
    void Desenhar() const override;
    void DesenharLuz() const;  ///< janelas iluminadas
private:
    float tempo;
};

/// Barril que aparece na praia por um tempo limitado; vale 1 galão.
class BarrilOleo : public ObjetoJogo {
public:
    explicit BarrilOleo(Vector2 posicao);
    void Atualizar(float dt) override;
    void Desenhar() const override;
private:
    float tempoRestante;
};
