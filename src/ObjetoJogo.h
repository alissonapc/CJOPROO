/**
 * @file ObjetoJogo.h
 * @brief Classe base abstrata de todos os objetos que aparecem no jogo.
 *
 * Conceitos de Orientação a Objetos aplicados:
 *  - Abstração: define o que todo objeto do jogo precisa ter
 *    (posição, estado ativo, atualizar e desenhar).
 *  - Herança: Farol, Navio, Faroleiro, Rocha, BarrilOleo e Deposito
 *    herdam desta classe.
 *  - Polimorfismo: os métodos Atualizar() e Desenhar() são virtuais
 *    puros; cada classe filha dá a sua própria implementação.
 *  - Encapsulamento: os atributos são protegidos e acessados por métodos.
 */
#pragma once

#include "raylib.h"

class ObjetoJogo {
public:
    explicit ObjetoJogo(Vector2 posicaoInicial)
        : posicao(posicaoInicial), ativo(true) {}

    /// Destrutor virtual: garante a destruição correta das classes filhas.
    virtual ~ObjetoJogo() = default;

    /// Atualiza a lógica do objeto. @param dt tempo (s) desde o último quadro.
    virtual void Atualizar(float dt) = 0;

    /// Desenha o objeto na tela.
    virtual void Desenhar() const = 0;

    Vector2 GetPosicao() const { return posicao; }
    bool    EstaAtivo()  const { return ativo; }
    void    Desativar()        { ativo = false; }

protected:
    Vector2 posicao;  ///< posição do objeto no mundo (em pixels)
    bool    ativo;    ///< objetos inativos são removidos pelo Jogo
};
