# Faroleiro

Jogo 2D desenvolvido em **C++** com a biblioteca **[Raylib](https://www.raylib.com)**, aplicando conceitos de **Programação Orientada a Objetos**.

Projeto Final da disciplina de Programação Orientada a Objetos (CJOPROO) — Tecnologia em Análise e Desenvolvimento de Sistemas.

## A história

Numa costa conhecida pelas rochas traiçoeiras, um velho faroleiro é responsável por quatro faróis. Toda noite uma tempestade se aproxima e os navios precisam atravessar a região. Se um farol se apagar, as embarcações não enxergam as rochas e naufragam. O faroleiro precisa correr pela praia carregando galões de óleo para manter todas as luzes acesas até o amanhecer.

## Como jogar

| Tecla | Ação |
|---|---|
| Setas / WASD | Andar pela costa |
| E / Espaço | Reabastecer o farol próximo ou pegar óleo no depósito |
| P / ESC | Pausar |
| ENTER | Começar / próxima noite |
| F12 | Captura de tela (recurso nativo da Raylib) |

- Cada farol gasta combustível o tempo todo; quanto mais forte a tempestade, mais rápido ele gasta.
- O faroleiro carrega até **3 galões**. Cada galão adiciona 50% de combustível a um farol.
- O **depósito** (casa no centro) enche todos os galões. **Barris** trazidos pela maré dão 1 galão extra.
- **Raios** podem atingir um farol e derramar parte do óleo.
- Com o farol aceso, os navios enxergam as rochas e **desviam**. Com o farol apagado, eles **naufragam**.
- **3 naufrágios** = fim de jogo. Sobreviva até as **06:00** para passar de noite. Cada noite é mais difícil.

### Pontuação
| Evento | Pontos |
|---|---|
| Barco de pesca passa em segurança | 50 |
| Veleiro passa em segurança | 80 |
| Cargueiro passa em segurança | 150 |
| Reabastecer um farol | 10 |
| Bônus do amanhecer | 50 por farol aceso + combustível restante + 100 × noite |

O recorde é salvo no arquivo `recorde.txt`.

## Estrutura de classes (POO)

```
ObjetoJogo (abstrata)            ← posição, ativo, Atualizar() e Desenhar() virtuais puros
├── Farol                        ← combustível, feixe giratório, raios
├── Rocha                        ← obstáculo vigiado por um farol
├── Faroleiro                    ← jogador (entrada do teclado, galões de óleo)
├── Deposito                     ← enche os galões
├── BarrilOleo                   ← item temporário na praia
└── Navio (abstrata)             ← navegar, desviar, naufragar
    ├── BarcoPesca               ← rápido, 50 pts
    ├── Veleiro                  ← médio, 80 pts
    └── Cargueiro                ← lento e grande, 150 pts

Clima                            ← chuva, intensidade da tempestade e raios
Jogo                             ← janela, estados (menu, jogando, pausa...), regras
```

Conceitos aplicados:
- **Abstração e herança**: `ObjetoJogo` e `Navio` são classes abstratas com métodos virtuais puros.
- **Polimorfismo**: os navios são guardados em `std::vector<std::unique_ptr<Navio>>`, e cada tipo desenha o próprio casco (`DesenharCasco`). Os objetos da terra são ordenados e desenhados por meio de ponteiros `ObjetoJogo*`.
- **Encapsulamento**: atributos privados/protegidos com métodos de acesso (`GetCombustivel`, `Reabastecer`...).
- **Composição**: a classe `Jogo` possui o faroleiro, faróis, rochas, navios, barris e o clima.
- **Máquina de estados**: `enum class EstadoJogo` (MENU, JOGANDO, PAUSADO, AMANHECEU, FIM_DE_JOGO).

Todos os valores de balanceamento ficam em `src/Config.h`.

## Como compilar

### Windows (recomendado)
1. Instale a Raylib com o instalador oficial (https://raysan5.itch.io/raylib). Ele instala em `C:\raylib` e já inclui o compilador **w64devkit**.
2. Dê dois cliques em **`build.bat`**: ele compila e abre o jogo.

Ou, pelo terminal do w64devkit: `make` e depois `make run`.

### Linux
Com a Raylib instalada no sistema: `make run`

## Assets

Todos os gráficos são desenhados com as primitivas da Raylib (retângulos, círculos, triângulos e gradientes), então o jogo não depende de arquivos de imagem externos.
