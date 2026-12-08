/**
 * @file Farol.h
 * @brief Farol: consome combustível ao longo da noite e, enquanto aceso,
 *        projeta um feixe de luz giratório que avisa os navios das rochas.
 */
#pragma once

#include "Config.h"
#include "ObjetoJogo.h"

class Farol : public ObjetoJogo {
public:
    /**
     * @param posicaoBase        ponto central da base da torre
     * @param numero             número exibido para o jogador (1, 2, 3...)
     * @param combustivelInicial quanto combustível o farol começa a noite
     */
    Farol(Vector2 posicaoBase, int numero, float combustivelInicial);

    void Atualizar(float dt) override;
    void Desenhar() const override;

    /// Desenha o brilho e o feixe de luz (chamado com blend aditivo).
    void DesenharLuz() const;

    /// Desenha a barra de combustível e alertas (por cima da escuridão).
    void DesenharIndicadores() const;

    void Reabastecer(float quantidade);
    void Encher() { combustivel = Config::COMBUSTIVEL_MAXIMO; }  ///< enche sem animação (usado no menu)
    void SofrerRaio(float dano);
    void DefinirTaxaConsumo(float taxa) { taxaConsumo = taxa; }

    bool    EstaAceso()          const { return combustivel > 0.0f; }
    bool    EstaCheio()          const;
    float   GetCombustivel()     const { return combustivel; }
    int     GetNumero()          const { return numero; }
    Vector2 GetPosicaoLampada()  const;

private:
    static constexpr float ALTURA_TORRE       = 115.0f;
    static constexpr float VELOCIDADE_ROTACAO = 1.3f;   ///< radianos por segundo
    static constexpr float ALCANCE_FEIXE      = 430.0f;

    int   numero;
    float combustivel;
    float taxaConsumo;
    float anguloFeixe;
    float tempoAnimacao;
    float efeitoReabastecer;  ///< tempo restante da animação de reabastecimento
    float efeitoRaio;         ///< tempo restante da animação de raio
};
