/**
 * @file Farol.cpp
 * @brief Implementação da classe Farol.
 */
#include "Farol.h"

#include "Config.h"
#include "Utilitarios.h"

#include <cmath>

Farol::Farol(Vector2 posicaoBase, int numero, float combustivelInicial)
    : ObjetoJogo(posicaoBase),
      numero(numero),
      combustivel(combustivelInicial),
      taxaConsumo(Config::CONSUMO_BASE),
      anguloFeixe(Util::Aleatorio(0.0f, 2.0f * PI)),
      tempoAnimacao(0.0f),
      efeitoReabastecer(0.0f),
      efeitoRaio(0.0f)
{
}

void Farol::Atualizar(float dt)
{
    tempoAnimacao += dt;

    // Enquanto houver combustível, a lâmpada queima óleo e o feixe gira.
    if (EstaAceso()) {
        combustivel -= taxaConsumo * dt;
        if (combustivel < 0.0f) combustivel = 0.0f;
        anguloFeixe += VELOCIDADE_ROTACAO * dt;
    }

    if (efeitoReabastecer > 0.0f) efeitoReabastecer -= dt;
    if (efeitoRaio > 0.0f)        efeitoRaio -= dt;
}

bool Farol::EstaCheio() const
{
    return combustivel >= Config::COMBUSTIVEL_MAXIMO - 1.0f;
}

Vector2 Farol::GetPosicaoLampada() const
{
    return { posicao.x, posicao.y - ALTURA_TORRE - 12.0f };
}

void Farol::Reabastecer(float quantidade)
{
    combustivel += quantidade;
    if (combustivel > Config::COMBUSTIVEL_MAXIMO) combustivel = Config::COMBUSTIVEL_MAXIMO;
    efeitoReabastecer = 0.6f;
}

void Farol::SofrerRaio(float dano)
{
    combustivel -= dano;
    if (combustivel < 0.0f) combustivel = 0.0f;
    efeitoRaio = 0.8f;
}

void Farol::Desenhar() const
{
    const float x = posicao.x;
    const float base = posicao.y;

    // Sombra no chão
    DrawEllipse(static_cast<int>(x), static_cast<int>(base), 30, 8, Fade(BLACK, 0.35f));

    // Torre: faixas vermelhas e brancas que afinam em direção ao topo.
    const int   faixas       = 5;
    const float alturaFaixa  = ALTURA_TORRE / faixas;
    const float larguraBase  = 38.0f;
    const float larguraTopo  = 24.0f;
    for (int i = 0; i < faixas; i++) {
        const float yBaixo = base - i * alturaFaixa;
        const float yCima  = yBaixo - alturaFaixa;
        const float lb = larguraBase + (larguraTopo - larguraBase) * (static_cast<float>(i) / faixas);
        const float lc = larguraBase + (larguraTopo - larguraBase) * (static_cast<float>(i + 1) / faixas);
        const Color cor = (i % 2 == 0) ? Color{200, 45, 45, 255} : Color{235, 235, 225, 255};
        Util::Quadrilatero({x - lb / 2, yBaixo}, {x + lb / 2, yBaixo},
                           {x + lc / 2, yCima},  {x - lc / 2, yCima}, cor);
    }

    // Porta
    DrawRectangle(static_cast<int>(x - 6), static_cast<int>(base - 20), 12, 20, Color{70, 45, 30, 255});

    // Varanda (galeria) no topo da torre
    const float topo = base - ALTURA_TORRE;
    DrawRectangle(static_cast<int>(x - 18), static_cast<int>(topo - 4), 36, 6, Color{40, 40, 45, 255});

    // Sala da lâmpada (vidro): amarela se acesa, cinza se apagada.
    const Color vidro = EstaAceso() ? Color{255, 230, 120, 255} : Color{70, 75, 85, 255};
    DrawRectangle(static_cast<int>(x - 10), static_cast<int>(topo - 22), 20, 18, vidro);
    DrawRectangleLines(static_cast<int>(x - 10), static_cast<int>(topo - 22), 20, 18, Color{40, 40, 45, 255});

    // Telhado
    Util::Triangulo({x - 14, topo - 22}, {x + 14, topo - 22}, {x, topo - 38}, Color{160, 35, 35, 255});

    // Animação do raio: torre fica azulada por um instante.
    if (efeitoRaio > 0.0f) {
        DrawRectangle(static_cast<int>(x - 20), static_cast<int>(topo - 40), 40, static_cast<int>(ALTURA_TORRE + 40),
                      Fade(SKYBLUE, efeitoRaio * 0.6f));
    }
}

void Farol::DesenharLuz() const
{
    if (!EstaAceso()) return;

    const Vector2 lampada = GetPosicaoLampada();

    // A intensidade cai um pouco quando o combustível está acabando.
    const float forca = (combustivel < Config::NIVEL_ALERTA) ? 0.55f : 1.0f;

    // Brilho ao redor da lâmpada
    DrawCircleGradient(static_cast<int>(lampada.x), static_cast<int>(lampada.y), 70.0f,
                       Fade(Color{255, 230, 150, 255}, 0.55f * forca), BLANK);

    // Feixe giratório: três camadas de triângulos, da mais larga (fraca) à mais fina (forte).
    const float aberturas[3] = {0.22f, 0.14f, 0.07f};
    const float alfas[3]     = {0.10f, 0.12f, 0.16f};
    for (int i = 0; i < 3; i++) {
        const float a1 = anguloFeixe - aberturas[i];
        const float a2 = anguloFeixe + aberturas[i];
        const Vector2 p1 = {lampada.x + std::cos(a1) * ALCANCE_FEIXE, lampada.y + std::sin(a1) * ALCANCE_FEIXE};
        const Vector2 p2 = {lampada.x + std::cos(a2) * ALCANCE_FEIXE, lampada.y + std::sin(a2) * ALCANCE_FEIXE};
        Util::Triangulo(lampada, p1, p2, Fade(Color{255, 240, 180, 255}, alfas[i] * forca));
    }

    // Anel de luz ao reabastecer
    if (efeitoReabastecer > 0.0f) {
        const float raio = 20.0f + (0.6f - efeitoReabastecer) * 120.0f;
        DrawCircleLines(static_cast<int>(lampada.x), static_cast<int>(lampada.y), raio,
                        Fade(YELLOW, efeitoReabastecer));
    }
}

void Farol::DesenharIndicadores() const
{
    const Vector2 lampada = GetPosicaoLampada();
    const float largura = 50.0f;
    const float xBarra  = lampada.x - largura / 2.0f;
    const float yBarra  = lampada.y - 42.0f;

    // Barra de combustível com cor de acordo com o nível
    const float proporcao = combustivel / Config::COMBUSTIVEL_MAXIMO;
    Color cor = GREEN;
    if (proporcao < 0.25f)      cor = RED;
    else if (proporcao < 0.5f)  cor = ORANGE;

    DrawRectangle(static_cast<int>(xBarra), static_cast<int>(yBarra), static_cast<int>(largura), 7, Fade(BLACK, 0.7f));
    DrawRectangle(static_cast<int>(xBarra), static_cast<int>(yBarra), static_cast<int>(largura * proporcao), 7, cor);
    DrawRectangleLines(static_cast<int>(xBarra), static_cast<int>(yBarra), static_cast<int>(largura), 7, Fade(WHITE, 0.6f));

    // Nome do farol na base
    Util::TextoCentralizado(TextFormat("Farol %d", numero), posicao.x, posicao.y + 6, 14, Fade(RAYWHITE, 0.8f));

    // Alerta piscando quando o combustível está acabando ou acabou
    const bool piscar = std::fmod(tempoAnimacao, 0.6f) < 0.3f;
    if (!EstaAceso()) {
        Util::TextoCentralizado("APAGADO!", lampada.x, yBarra - 20, 16, piscar ? RED : MAROON);
    } else if (combustivel < Config::NIVEL_ALERTA && piscar) {
        Util::TextoCentralizado("!", lampada.x, yBarra - 26, 24, ORANGE);
    }
}
