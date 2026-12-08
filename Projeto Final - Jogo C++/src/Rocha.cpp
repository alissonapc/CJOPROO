/**
 * @file Rocha.cpp
 * @brief Implementação da classe Rocha.
 */
#include "Rocha.h"

#include "Utilitarios.h"

#include <cmath>

Rocha::Rocha(Vector2 posicao, int indiceFarol)
    : ObjetoJogo(posicao),
      indiceFarol(indiceFarol),
      tempoEspuma(Util::Aleatorio(0.0f, 3.0f))
{
}

void Rocha::Atualizar(float dt)
{
    tempoEspuma += dt;
}

void Rocha::Desenhar() const
{
    const int x = static_cast<int>(posicao.x);
    const int y = static_cast<int>(posicao.y);

    // Espuma: anel branco que "respira" com as ondas
    const float onda = 3.0f * std::sin(tempoEspuma * 2.0f);
    DrawCircleLines(x, y, RAIO + 6.0f + onda, Fade(RAYWHITE, 0.45f));
    DrawCircleLines(x, y, RAIO + 11.0f + onda, Fade(RAYWHITE, 0.2f));

    // Pedras sobrepostas (cinza escuro com destaque claro)
    DrawCircle(x - 8, y + 3, 12, Color{70, 70, 75, 255});
    DrawCircle(x + 9, y + 4, 10, Color{60, 60, 66, 255});
    DrawCircle(x, y - 4, 14, Color{85, 85, 92, 255});
    DrawCircle(x - 3, y - 9, 5, Color{120, 120, 128, 255});
}
