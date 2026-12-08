/**
 * @file Config.h
 * @brief Constantes de configuração do jogo Faroleiro.
 *
 * Todos os valores numéricos que controlam o balanceamento do jogo
 * (velocidades, consumo de combustível, tempo da noite etc.) ficam
 * centralizados aqui. Assim é possível ajustar a dificuldade sem
 * precisar procurar números "mágicos" espalhados pelo código.
 */
#pragma once

namespace Config {

    // ---------------------------------------------------------------
    // Janela
    // ---------------------------------------------------------------
    constexpr int   LARGURA_TELA = 1280;
    constexpr int   ALTURA_TELA  = 720;
    constexpr int   FPS          = 60;

    // ---------------------------------------------------------------
    // Cenário
    // ---------------------------------------------------------------
    constexpr float LINHA_COSTA      = 440.0f;  ///< y onde o mar encontra a areia
    constexpr float INICIO_GRAMA     = 500.0f;  ///< y onde a areia vira grama
    constexpr float BASE_FAROIS      = 510.0f;  ///< y da base das torres dos faróis
    constexpr int   QUANTIDADE_ROTAS = 3;
    constexpr float ROTAS_MAR[QUANTIDADE_ROTAS] = {120.0f, 220.0f, 320.0f}; ///< rotas (y) dos navios

    // ---------------------------------------------------------------
    // Noite
    // ---------------------------------------------------------------
    constexpr float DURACAO_NOITE = 150.0f;    ///< duração real (s) de uma noite (18h -> 6h)

    // ---------------------------------------------------------------
    // Faroleiro (jogador)
    // ---------------------------------------------------------------
    constexpr float VELOCIDADE_FAROLEIRO = 230.0f;  ///< pixels por segundo
    constexpr int   CAPACIDADE_OLEO      = 3;       ///< galões que o faroleiro carrega
    constexpr float RAIO_INTERACAO       = 70.0f;   ///< distância para interagir

    // ---------------------------------------------------------------
    // Farol
    // ---------------------------------------------------------------
    constexpr float COMBUSTIVEL_MAXIMO     = 100.0f;
    constexpr float CONSUMO_BASE           = 2.6f;   ///< combustível gasto por segundo
    constexpr float QUANTIDADE_REABASTECER = 50.0f;  ///< combustível por galão
    constexpr float DANO_RAIO              = 30.0f;  ///< combustível perdido com um raio
    constexpr float EFEITO_TEMPESTADE      = 0.6f;   ///< +60% de consumo na tempestade máxima
    constexpr float NIVEL_ALERTA           = 25.0f;  ///< abaixo disso o farol pisca alerta

    // ---------------------------------------------------------------
    // Navios
    // ---------------------------------------------------------------
    constexpr float INTERVALO_NAVIOS        = 6.0f;   ///< tempo médio entre navios (noite 1)
    constexpr float INTERVALO_MINIMO_NAVIOS = 2.5f;
    constexpr float DISTANCIA_ALERTA        = 150.0f; ///< distância em que o navio enxerga a rocha
    constexpr float DESVIO_NAVIO            = 50.0f;  ///< quanto o navio sobe para desviar
    constexpr float VELOCIDADE_LATERAL      = 70.0f;  ///< velocidade da manobra de desvio
    constexpr int   NAUFRAGIOS_MAXIMOS      = 3;      ///< naufrágios permitidos antes do fim

    // ---------------------------------------------------------------
    // Barris de óleo trazidos pela maré
    // ---------------------------------------------------------------
    constexpr float INTERVALO_BARRIS = 14.0f;
    constexpr float DURACAO_BARRIL   = 18.0f;

} // namespace Config
