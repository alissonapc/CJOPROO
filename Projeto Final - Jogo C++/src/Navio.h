/**
 * @file Navio.h
 * @brief Hierarquia de navios.
 *
 * Navio é uma classe abstrata com o comportamento comum (navegar,
 * desviar de rochas, naufragar). As classes filhas BarcoPesca, Veleiro
 * e Cargueiro definem velocidade, pontuação, tamanho e aparência.
 * O Jogo guarda todos em um vetor de ponteiros para Navio e chama
 * Desenhar() sem saber qual é o tipo concreto (polimorfismo).
 */
#pragma once

#include "ObjetoJogo.h"

class Rocha;

class Navio : public ObjetoJogo {
public:
    /**
     * @param posicao      posição inicial (fora da tela)
     * @param direcao      +1 navega para a direita, -1 para a esquerda
     * @param velocidade   velocidade horizontal (pixels/s)
     * @param pontos       pontos ganhos quando atravessa em segurança
     * @param raioColisao  raio usado na colisão com as rochas
     * @param comprimento  comprimento do casco (para desenhar luzes)
     */
    Navio(Vector2 posicao, int direcao, float velocidade, int pontos,
          float raioColisao, float comprimento);

    void Atualizar(float dt) override;

    /// Método "modelo": calcula balanço/afundamento e delega o casco à classe filha.
    void Desenhar() const override;

    /// Desenha as luzes de navegação (chamado com blend aditivo).
    void DesenharLuzes() const;

    /// Retorna o nome do tipo de navio (cada classe filha define o seu).
    virtual const char* GetNome() const = 0;

    void IniciarDesvio(const Rocha* rocha, float novoY);
    void RetornarRota();
    void Naufragar();

    bool         EstaNaufragado()   const { return naufragado; }
    bool         SaiuEmSeguranca()  const { return saiuEmSeguranca; }
    bool         EstaDesviando()    const { return rochaDesviada != nullptr; }
    const Rocha* GetRochaDesviada() const { return rochaDesviada; }
    float        GetYRota()         const { return yRota; }
    int          GetDirecao()       const { return direcao; }
    int          GetPontos()        const { return pontos; }
    float        GetRaioColisao()   const { return raioColisao; }

protected:
    /**
     * Desenha o casco do navio. Cada tipo de navio implementa à sua maneira.
     * @param centro posição já com o balanço das ondas
     * @param alfa   transparência (diminui enquanto o navio afunda)
     */
    virtual void DesenharCasco(Vector2 centro, float alfa) const = 0;

    /// Converte uma coordenada local (relativa ao navio) para a tela,
    /// espelhando no eixo x quando o navio navega para a esquerda.
    Vector2 Local(Vector2 centro, float dx, float dy) const;

private:
    static constexpr float DURACAO_NAUFRAGIO = 2.5f;

    int          direcao;
    float        velocidade;
    int          pontos;
    float        raioColisao;
    float        comprimento;
    float        yRota;            ///< y da rota original
    float        yAlvo;            ///< y para onde o navio está manobrando
    const Rocha* rochaDesviada;    ///< rocha que está sendo contornada (ou nullptr)
    bool         naufragado;
    bool         saiuEmSeguranca;
    float        tempoNaufragio;
    float        tempo;
};

// -------------------------------------------------------------------
// Tipos concretos de navio
// -------------------------------------------------------------------

/// Pequeno e rápido; vale poucos pontos.
class BarcoPesca : public Navio {
public:
    BarcoPesca(Vector2 posicao, int direcao);
    const char* GetNome() const override { return "Barco de pesca"; }
protected:
    void DesenharCasco(Vector2 centro, float alfa) const override;
};

/// Velocidade média; vale pontos médios.
class Veleiro : public Navio {
public:
    Veleiro(Vector2 posicao, int direcao);
    const char* GetNome() const override { return "Veleiro"; }
protected:
    void DesenharCasco(Vector2 centro, float alfa) const override;
};

/// Grande e lento (fica mais tempo em perigo); vale muitos pontos.
class Cargueiro : public Navio {
public:
    Cargueiro(Vector2 posicao, int direcao);
    const char* GetNome() const override { return "Cargueiro"; }
protected:
    void DesenharCasco(Vector2 centro, float alfa) const override;
};
