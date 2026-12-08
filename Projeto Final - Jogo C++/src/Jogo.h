/**
 * @file Jogo.h
 * @brief Classe principal: cria a janela, guarda todos os objetos,
 *        controla os estados (menu, jogando, pausa...) e aplica as regras.
 *
 * Relações entre classes:
 *  - Composição: o Jogo "possui" o Faroleiro, o Deposito, o Clima,
 *    os Faróis, as Rochas, os Navios e os Barris.
 *  - Polimorfismo: os navios são guardados como std::unique_ptr<Navio>,
 *    e os objetos da terra são desenhados por meio de ObjetoJogo*.
 */
#pragma once

#include "Clima.h"
#include "Farol.h"
#include "Faroleiro.h"
#include "Itens.h"
#include "Navio.h"
#include "Rocha.h"

#include <memory>
#include <string>
#include <vector>

/// Estados possíveis do jogo (máquina de estados).
enum class EstadoJogo {
    MENU,
    JOGANDO,
    PAUSADO,
    AMANHECEU,   ///< noite concluída com sucesso
    FIM_DE_JOGO  ///< naufrágios demais
};

class Jogo {
public:
    Jogo();
    ~Jogo();

    /// Laço principal do jogo: roda até o jogador fechar a janela.
    void Executar();

private:
    /// Mensagem temporária exibida no topo da tela.
    struct Mensagem {
        std::string texto;
        Color       cor;
        float       tempo;
    };

    // ----- Estado geral -----
    EstadoJogo estado;
    bool       sair;
    int        noite;          ///< número da noite atual (1, 2, 3...)
    float      tempoNoite;     ///< segundos decorridos na noite atual
    int        pontos;
    int        recorde;
    int        naviosSalvos;
    int        naufragios;
    int        bonusAmanhecer;
    bool       novoRecorde;
    float      tempoTotal;     ///< tempo desde que o programa abriu (animações do cenário)

    // ----- Temporizadores -----
    float proximoNavio;
    float proximoBarril;

    // ----- Objetos do jogo -----
    Faroleiro                           faroleiro;
    Deposito                            deposito;
    Clima                               clima;
    std::vector<Farol>                  farois;
    std::vector<Rocha>                  rochas;
    std::vector<std::unique_ptr<Navio>> navios;
    std::vector<BarrilOleo>             barris;
    std::vector<Mensagem>               mensagens;

    // ----- Preparação -----
    void CriarCenario();
    void NovoJogo();
    void IniciarNoite(int numeroNoite);

    // ----- Atualização -----
    void Atualizar(float dt);
    void AtualizarJogando(float dt);
    void AtualizarMensagens(float dt);
    void TratarInteracao();
    void VerificarNavios();
    void GerarNavio();
    void GerarBarril();
    void TratarRaio();
    void EncerrarNoite();
    void EncerrarJogo();

    // ----- Consultas -----
    float  ProgressoNoite() const;        ///< 0 a 1
    float  MultiplicadorDificuldade() const;
    Farol* FarolProximo();
    bool   PertoDoDeposito() const;
    std::string TextoInteracao() const;

    // ----- Desenho -----
    void Desenhar() const;
    void DesenharCenario() const;
    void DesenharObjetos() const;
    void DesenharLuzes() const;
    void DesenharHUD() const;
    void DesenharMensagens() const;
    void DesenharMenu() const;
    void DesenharPausa() const;
    void DesenharAmanheceu() const;
    void DesenharFimDeJogo() const;
    void DesenharPainel(float largura, float altura) const;

    // ----- Utilidades -----
    void AdicionarMensagem(const std::string& texto, Color cor);
    void CarregarRecorde();
    void SalvarRecorde() const;
};
