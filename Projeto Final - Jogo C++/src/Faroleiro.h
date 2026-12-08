/**
 * @file Faroleiro.h
 * @brief O personagem controlado pelo jogador.
 *
 * O faroleiro anda pela costa, busca galões de óleo no depósito
 * (ou barris trazidos pela maré) e reabastece os faróis.
 */
#pragma once

#include "ObjetoJogo.h"

class Faroleiro : public ObjetoJogo {
public:
    explicit Faroleiro(Vector2 posicaoInicial);

    /// Lê o teclado e movimenta o personagem dentro da área de terra.
    void Atualizar(float dt) override;
    void Desenhar() const override;

    /// Brilho da lanterna (chamado com blend aditivo).
    void DesenharLuz() const;

    void Reiniciar(Vector2 posicaoInicial);

    bool TemOleo()      const { return oleo > 0; }
    bool OleoCheio()    const { return oleo >= capacidade; }
    int  GetOleo()      const { return oleo; }
    int  GetCapacidade()const { return capacidade; }

    void UsarOleo();
    void ReceberOleo(int quantidade);
    void EncherOleo() { oleo = capacidade; }

private:
    float velocidade;
    int   oleo;          ///< galões carregados
    int   capacidade;    ///< máximo de galões
    int   olhando;       ///< +1 direita, -1 esquerda
    bool  andando;
    float animacaoPasso;
};
