/**
 * @file Jogo.cpp
 * @brief Implementação da classe Jogo (regras, estados e desenho da tela).
 */
#include "Jogo.h"

#include "Config.h"
#include "Utilitarios.h"

#include <algorithm>
#include <cmath>
#include <fstream>

namespace {
    const char* ARQUIVO_RECORDE = "recorde.txt";

    // Posições x dos quatro faróis ao longo da costa
    constexpr float X_FAROIS[4] = {170.0f, 490.0f, 810.0f, 1110.0f};
}

// ===================================================================
// Construção / destruição
// ===================================================================

Jogo::Jogo()
    : estado(EstadoJogo::MENU),
      sair(false),
      noite(1),
      tempoNoite(0.0f),
      pontos(0),
      recorde(0),
      naviosSalvos(0),
      naufragios(0),
      bonusAmanhecer(0),
      novoRecorde(false),
      tempoTotal(0.0f),
      proximoNavio(1.0f),
      proximoBarril(Config::INTERVALO_BARRIS),
      faroleiro({640.0f, 600.0f}),
      deposito({640.0f, 680.0f})
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);  // suaviza as bordas dos desenhos
    InitWindow(Config::LARGURA_TELA, Config::ALTURA_TELA, "Faroleiro");
    SetTargetFPS(Config::FPS);
    SetExitKey(KEY_NULL);  // ESC é tratado manualmente (pausa / sair)

    CarregarRecorde();
    CriarCenario();
    clima.Reiniciar(0.6f);
}

Jogo::~Jogo()
{
    CloseWindow();
}

void Jogo::CriarCenario()
{
    // Quatro faróis espalhados pela costa
    farois.clear();
    for (int i = 0; i < 4; i++) {
        farois.emplace_back(Vector2{X_FAROIS[i], Config::BASE_FAROIS}, i + 1, Config::COMBUSTIVEL_MAXIMO);
    }

    // Rochas: cada uma fica em uma rota de navios e pertence a um farol.
    // A distribuição garante que toda rota passe por rochas de faróis diferentes.
    const float r0 = Config::ROTAS_MAR[0];
    const float r1 = Config::ROTAS_MAR[1];
    const float r2 = Config::ROTAS_MAR[2];
    rochas.clear();
    rochas.emplace_back(Vector2{140.0f,  r2}, 0);
    rochas.emplace_back(Vector2{240.0f,  r0}, 0);
    rochas.emplace_back(Vector2{460.0f,  r1}, 1);
    rochas.emplace_back(Vector2{560.0f,  r2}, 1);
    rochas.emplace_back(Vector2{780.0f,  r0}, 2);
    rochas.emplace_back(Vector2{870.0f,  r2}, 2);
    rochas.emplace_back(Vector2{1080.0f, r1}, 3);
    rochas.emplace_back(Vector2{1170.0f, r0}, 3);
}

void Jogo::NovoJogo()
{
    pontos = 0;
    naviosSalvos = 0;
    naufragios = 0;
    novoRecorde = false;
    IniciarNoite(1);
}

void Jogo::IniciarNoite(int numeroNoite)
{
    noite = numeroNoite;
    tempoNoite = 0.0f;
    navios.clear();
    barris.clear();
    mensagens.clear();

    // Cada farol começa com uma quantidade diferente de combustível
    for (size_t i = 0; i < farois.size(); i++) {
        const float inicial = Util::Aleatorio(55.0f, 100.0f);
        farois[i] = Farol({X_FAROIS[i], Config::BASE_FAROIS}, static_cast<int>(i) + 1, inicial);
    }

    faroleiro.Reiniciar({640.0f, 600.0f});

    // A tempestade fica mais forte a cada noite
    const float tempestade = std::min(1.0f, 0.5f + 0.2f * (noite - 1));
    clima.Reiniciar(tempestade);

    proximoNavio = 2.0f;
    proximoBarril = Config::INTERVALO_BARRIS;
    estado = EstadoJogo::JOGANDO;

    AdicionarMensagem(TextFormat("Noite %d - mantenha os faróis acesos até o amanhecer!", noite), RAYWHITE);
}

// ===================================================================
// Laço principal
// ===================================================================

void Jogo::Executar()
{
    while (!WindowShouldClose() && !sair) {
        // Limita o dt para evitar "saltos" se a janela travar por um instante
        const float dt = std::min(GetFrameTime(), 0.05f);
        Atualizar(dt);

        BeginDrawing();
        Desenhar();
        EndDrawing();
    }
}

void Jogo::Atualizar(float dt)
{
    tempoTotal += dt;

    switch (estado) {
    case EstadoJogo::MENU:
        // No menu o cenário fica "vivo" ao fundo: faróis sempre cheios e navios passando.
        for (Farol& f : farois) { f.Encher(); f.Atualizar(dt); }
        for (Rocha& r : rochas) r.Atualizar(dt);
        clima.Atualizar(dt, 0.4f);
        clima.ConsumirRaio();
        proximoNavio -= dt;
        if (proximoNavio <= 0.0f) { GerarNavio(); proximoNavio = Util::Aleatorio(2.5f, 4.5f); }
        for (auto& n : navios) n->Atualizar(dt);
        VerificarNavios();
        deposito.Atualizar(dt);

        if (IsKeyPressed(KEY_ENTER)) NovoJogo();
        if (IsKeyPressed(KEY_ESCAPE)) sair = true;
        break;

    case EstadoJogo::JOGANDO:
        AtualizarJogando(dt);
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) estado = EstadoJogo::PAUSADO;
        break;

    case EstadoJogo::PAUSADO:
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) estado = EstadoJogo::JOGANDO;
        if (IsKeyPressed(KEY_M)) { navios.clear(); estado = EstadoJogo::MENU; }
        break;

    case EstadoJogo::AMANHECEU:
        if (IsKeyPressed(KEY_ENTER)) IniciarNoite(noite + 1);
        if (IsKeyPressed(KEY_M)) { navios.clear(); estado = EstadoJogo::MENU; }
        break;

    case EstadoJogo::FIM_DE_JOGO:
        // Os navios naufragados terminam de afundar ao fundo
        for (auto& n : navios) n->Atualizar(dt);
        if (IsKeyPressed(KEY_ENTER)) NovoJogo();
        if (IsKeyPressed(KEY_M)) { navios.clear(); estado = EstadoJogo::MENU; }
        break;
    }

    // Remove navios que já saíram da tela ou afundaram
    navios.erase(std::remove_if(navios.begin(), navios.end(),
                                [](const std::unique_ptr<Navio>& n) { return !n->EstaAtivo(); }),
                 navios.end());
}

void Jogo::AtualizarJogando(float dt)
{
    tempoNoite += dt;

    // --- Clima e consumo dos faróis ---
    clima.Atualizar(dt, ProgressoNoite());
    const float taxa = Config::CONSUMO_BASE * (1.0f + Config::EFEITO_TEMPESTADE * clima.GetIntensidade()) * MultiplicadorDificuldade();
    for (Farol& f : farois) {
        f.DefinirTaxaConsumo(taxa);
        f.Atualizar(dt);
    }
    TratarRaio();

    // --- Objetos ---
    faroleiro.Atualizar(dt);
    deposito.Atualizar(dt);
    for (Rocha& r : rochas) r.Atualizar(dt);
    for (auto& n : navios) n->Atualizar(dt);
    for (BarrilOleo& b : barris) b.Atualizar(dt);

    // --- Surgimento de navios e barris ---
    proximoNavio -= dt;
    if (proximoNavio <= 0.0f) {
        GerarNavio();
        const float base = std::max(Config::INTERVALO_MINIMO_NAVIOS,
                                    Config::INTERVALO_NAVIOS * std::pow(0.85f, static_cast<float>(noite - 1)));
        proximoNavio = base * Util::Aleatorio(0.7f, 1.3f);
    }

    proximoBarril -= dt;
    if (proximoBarril <= 0.0f) {
        GerarBarril();
        proximoBarril = Config::INTERVALO_BARRIS * Util::Aleatorio(0.7f, 1.3f);
    }

    // --- Regras ---
    TratarInteracao();
    VerificarNavios();
    AtualizarMensagens(dt);

    barris.erase(std::remove_if(barris.begin(), barris.end(),
                                [](const BarrilOleo& b) { return !b.EstaAtivo(); }),
                 barris.end());

    // --- Fim da noite / fim de jogo ---
    if (naufragios >= Config::NAUFRAGIOS_MAXIMOS) {
        EncerrarJogo();
    } else if (tempoNoite >= Config::DURACAO_NOITE) {
        EncerrarNoite();
    }
}

void Jogo::AtualizarMensagens(float dt)
{
    for (Mensagem& m : mensagens) m.tempo -= dt;
    mensagens.erase(std::remove_if(mensagens.begin(), mensagens.end(),
                                   [](const Mensagem& m) { return m.tempo <= 0.0f; }),
                    mensagens.end());
}

// ===================================================================
// Regras do jogo
// ===================================================================

void Jogo::TratarInteracao()
{
    // Barris na praia são coletados automaticamente ao encostar
    for (BarrilOleo& b : barris) {
        if (b.EstaAtivo() && !faroleiro.OleoCheio() &&
            Util::Distancia(b.GetPosicao(), faroleiro.GetPosicao()) < 30.0f) {
            faroleiro.ReceberOleo(1);
            b.Desativar();
            pontos += 5;
            AdicionarMensagem("Você pegou um barril trazido pela maré! +1 galão", YELLOW);
        }
    }

    if (!IsKeyPressed(KEY_E) && !IsKeyPressed(KEY_SPACE)) return;

    // Prioridade 1: reabastecer um farol próximo
    if (Farol* farol = FarolProximo()) {
        if (farol->EstaCheio()) {
            AdicionarMensagem(TextFormat("O Farol %d já está cheio.", farol->GetNumero()), LIGHTGRAY);
        } else if (!faroleiro.TemOleo()) {
            AdicionarMensagem("Sem óleo! Vá até o depósito ou pegue um barril.", ORANGE);
        } else {
            const bool estavaApagado = !farol->EstaAceso();
            faroleiro.UsarOleo();
            farol->Reabastecer(Config::QUANTIDADE_REABASTECER);
            pontos += 10;
            if (estavaApagado) {
                AdicionarMensagem(TextFormat("Farol %d aceso novamente!", farol->GetNumero()), GREEN);
            }
        }
        return;
    }

    // Prioridade 2: pegar óleo no depósito
    if (PertoDoDeposito()) {
        if (faroleiro.OleoCheio()) {
            AdicionarMensagem("Você já está carregando o máximo de óleo.", LIGHTGRAY);
        } else {
            faroleiro.EncherOleo();
            AdicionarMensagem("Galões de óleo cheios!", SKYBLUE);
        }
    }
}

void Jogo::VerificarNavios()
{
    for (auto& navio : navios) {
        // Navio atravessou o mapa em segurança (ele já foi marcado como inativo
        // no Atualizar; será removido do vetor logo depois desta verificação)
        if (navio->SaiuEmSeguranca()) {
            if (estado == EstadoJogo::JOGANDO) {
                pontos += navio->GetPontos();
                naviosSalvos++;
                AdicionarMensagem(TextFormat("%s passou em segurança! +%d", navio->GetNome(), navio->GetPontos()),
                                  Color{120, 230, 140, 255});
            }
            continue;
        }

        if (!navio->EstaAtivo() || navio->EstaNaufragado()) continue;

        const Vector2 posNavio = navio->GetPosicao();

        for (const Rocha& rocha : rochas) {
            const Vector2 posRocha = rocha.GetPosicao();
            const Farol&  farol    = farois[rocha.GetIndiceFarol()];

            // Só interessam as rochas que estão na rota deste navio
            const bool naRota = std::fabs(posRocha.y - navio->GetYRota()) < 5.0f;
            // Distância até a rocha, medida no sentido em que o navio navega
            const float aFrente = (posRocha.x - posNavio.x) * navio->GetDirecao();

            // Se o farol estiver aceso, o navio enxerga a rocha e desvia
            if (naRota && !navio->EstaDesviando() && aFrente > 0.0f &&
                aFrente < Config::DISTANCIA_ALERTA && farol.EstaAceso()) {
                navio->IniciarDesvio(&rocha, posRocha.y - Config::DESVIO_NAVIO);
            }

            // Depois de passar pela rocha, o navio volta para a rota
            if (navio->GetRochaDesviada() == &rocha && aFrente < -40.0f) {
                navio->RetornarRota();
            }

            // Colisão: naufrágio!
            if (Util::Distancia(posNavio, posRocha) < rocha.GetRaio() + navio->GetRaioColisao()) {
                navio->Naufragar();
                if (estado == EstadoJogo::JOGANDO) {
                    naufragios++;
                    AdicionarMensagem(TextFormat("NAUFRÁGIO! O %s bateu nas rochas do Farol %d.",
                                                 navio->GetNome(), farol.GetNumero()), RED);
                }
                break;
            }
        }
    }
}

void Jogo::GerarNavio()
{
    const int rota    = GetRandomValue(0, Config::QUANTIDADE_ROTAS - 1);
    const int direcao = (GetRandomValue(0, 1) == 0) ? 1 : -1;
    const float y = Config::ROTAS_MAR[rota];
    const float x = (direcao > 0) ? -70.0f : Config::LARGURA_TELA + 70.0f;

    // Evita navios sobrepostos: nada de dois navios em sentidos opostos na
    // mesma rota, nem um navio nascendo em cima de outro.
    for (const auto& n : navios) {
        if (n->EstaNaufragado() || std::fabs(n->GetYRota() - y) > 1.0f) continue;
        if (n->GetDirecao() != direcao) { proximoNavio = 0.5f; return; }
        if (std::fabs(n->GetPosicao().x - x) < 240.0f) { proximoNavio = 0.5f; return; }
    }

    // Sorteia o tipo de navio (polimorfismo: todos são guardados como Navio)
    const int sorteio = GetRandomValue(1, 100);
    if (sorteio <= 45) {
        navios.push_back(std::make_unique<BarcoPesca>(Vector2{x, y}, direcao));
    } else if (sorteio <= 80) {
        navios.push_back(std::make_unique<Veleiro>(Vector2{x, y}, direcao));
    } else {
        navios.push_back(std::make_unique<Cargueiro>(Vector2{x, y}, direcao));
    }
}

void Jogo::GerarBarril()
{
    // Tenta algumas posições até achar uma longe do depósito e dos faróis
    for (int tentativa = 0; tentativa < 15; tentativa++) {
        const Vector2 p = {Util::Aleatorio(50.0f, Config::LARGURA_TELA - 50.0f),
                           Util::Aleatorio(Config::LINHA_COSTA + 45.0f, Config::ALTURA_TELA - 20.0f)};
        bool livre = Util::Distancia(p, deposito.GetPosicao()) > 120.0f;
        for (const Farol& f : farois) {
            if (Util::Distancia(p, f.GetPosicao()) < 60.0f) livre = false;
        }
        if (livre) {
            barris.emplace_back(p);
            AdicionarMensagem("A maré trouxe um barril de óleo para a praia!", YELLOW);
            return;
        }
    }
}

void Jogo::TratarRaio()
{
    if (!clima.ConsumirRaio()) return;

    // Escolhe um farol aceso para ser atingido
    std::vector<int> acesos;
    for (size_t i = 0; i < farois.size(); i++) {
        if (farois[i].EstaAceso()) acesos.push_back(static_cast<int>(i));
    }

    if (acesos.empty()) {
        clima.DefinirAlvoRaio({Util::Aleatorio(100.0f, 1180.0f), Config::LINHA_COSTA - 20.0f});
        return;
    }

    Farol& alvo = farois[acesos[GetRandomValue(0, static_cast<int>(acesos.size()) - 1)]];
    alvo.SofrerRaio(Config::DANO_RAIO);
    clima.DefinirAlvoRaio(alvo.GetPosicaoLampada());
    AdicionarMensagem(TextFormat("Um raio atingiu o Farol %d e derramou óleo!", alvo.GetNumero()), SKYBLUE);
}

void Jogo::EncerrarNoite()
{
    // Bônus pelos faróis que chegaram acesos ao amanhecer
    bonusAmanhecer = 0;
    for (const Farol& f : farois) {
        if (f.EstaAceso()) bonusAmanhecer += 50 + static_cast<int>(f.GetCombustivel() / 2.0f);
    }
    bonusAmanhecer += 100 * noite;  // bônus por sobreviver à noite
    pontos += bonusAmanhecer;

    if (pontos > recorde) {
        recorde = pontos;
        novoRecorde = true;
        SalvarRecorde();
    }
    estado = EstadoJogo::AMANHECEU;
}

void Jogo::EncerrarJogo()
{
    if (pontos > recorde) {
        recorde = pontos;
        novoRecorde = true;
        SalvarRecorde();
    }
    estado = EstadoJogo::FIM_DE_JOGO;
}

// ===================================================================
// Consultas
// ===================================================================

float Jogo::ProgressoNoite() const
{
    return std::min(1.0f, tempoNoite / Config::DURACAO_NOITE);
}

float Jogo::MultiplicadorDificuldade() const
{
    return 1.0f + 0.15f * static_cast<float>(noite - 1);
}

Farol* Jogo::FarolProximo()
{
    for (Farol& f : farois) {
        if (Util::Distancia(f.GetPosicao(), faroleiro.GetPosicao()) < Config::RAIO_INTERACAO) return &f;
    }
    return nullptr;
}

bool Jogo::PertoDoDeposito() const
{
    return Util::Distancia(deposito.GetPosicao(), faroleiro.GetPosicao()) < Config::RAIO_INTERACAO + 20.0f;
}

std::string Jogo::TextoInteracao() const
{
    for (const Farol& f : farois) {
        if (Util::Distancia(f.GetPosicao(), faroleiro.GetPosicao()) < Config::RAIO_INTERACAO) {
            if (f.EstaCheio()) return TextFormat("Farol %d cheio", f.GetNumero());
            if (!faroleiro.TemOleo()) return "Sem óleo!";
            return TextFormat("[E] Reabastecer Farol %d", f.GetNumero());
        }
    }
    if (PertoDoDeposito()) {
        return faroleiro.OleoCheio() ? "Galões cheios" : "[E] Pegar óleo";
    }
    return "";
}

// ===================================================================
// Desenho
// ===================================================================

void Jogo::Desenhar() const
{
    ClearBackground(BLACK);

    DesenharCenario();
    DesenharObjetos();
    DesenharLuzes();
    clima.Desenhar();

    switch (estado) {
    case EstadoJogo::MENU:
        DesenharMenu();
        break;
    case EstadoJogo::JOGANDO:
        DesenharHUD();
        DesenharMensagens();
        break;
    case EstadoJogo::PAUSADO:
        DesenharHUD();
        DesenharPausa();
        break;
    case EstadoJogo::AMANHECEU:
        DesenharHUD();
        DesenharAmanheceu();
        break;
    case EstadoJogo::FIM_DE_JOGO:
        DesenharHUD();
        DesenharFimDeJogo();
        break;
    }
}

void Jogo::DesenharCenario() const
{
    const int largura = Config::LARGURA_TELA;
    const int costa   = static_cast<int>(Config::LINHA_COSTA);
    const int grama   = static_cast<int>(Config::INICIO_GRAMA);

    // Mar com degradê
    DrawRectangleGradientV(0, 0, largura, costa, Color{10, 25, 60, 255}, Color{25, 60, 100, 255});

    // Ondas animadas
    for (int linha = 0; linha < 11; linha++) {
        const float y = 30.0f + linha * 38.0f;
        for (int coluna = 0; coluna < 24; coluna++) {
            const float x = coluna * 60.0f + (linha % 2) * 30.0f + std::sin(tempoTotal * 0.8f + linha) * 12.0f;
            DrawLineEx({x, y}, {x + 18.0f, y - 3.0f}, 2.0f, Fade(Color{120, 160, 210, 255}, 0.25f));
        }
    }

    // Areia e grama
    DrawRectangle(0, costa, largura, grama - costa, Color{200, 180, 130, 255});
    DrawRectangleGradientV(0, grama, largura, Config::ALTURA_TELA - grama,
                           Color{60, 110, 55, 255}, Color{40, 85, 40, 255});

    // Espuma da arrebentação
    for (int x = 0; x < largura; x += 8) {
        const float y = Config::LINHA_COSTA + std::sin(x * 0.05f + tempoTotal * 2.0f) * 3.0f;
        DrawCircle(x, static_cast<int>(y), 4.0f, Fade(RAYWHITE, 0.6f));
    }

    // Tufos de grama em posições fixas (pseudoaleatórias)
    for (int i = 0; i < 60; i++) {
        const int x = (i * 97) % largura;
        const int y = grama + 15 + (i * 53) % (Config::ALTURA_TELA - grama - 20);
        DrawLine(x, y, x - 3, y - 7, Color{90, 150, 70, 255});
        DrawLine(x, y, x + 3, y - 8, Color{90, 150, 70, 255});
    }

    // Trilhas de terra entre o depósito e os faróis
    for (const Farol& f : farois) {
        const Vector2 a = deposito.GetPosicao();
        const Vector2 b = f.GetPosicao();
        DrawLineEx({a.x, a.y - 10.0f}, {b.x, b.y + 4.0f}, 10.0f, Fade(Color{150, 120, 80, 255}, 0.35f));
    }
}

void Jogo::DesenharObjetos() const
{
    // Objetos do mar
    for (const Rocha& r : rochas) r.Desenhar();
    for (const auto& n : navios) n->Desenhar();

    // Objetos da terra: ordenados pelo y para dar sensação de profundidade.
    // Todos são tratados como ObjetoJogo* (polimorfismo).
    std::vector<const ObjetoJogo*> terra;
    for (const Farol& f : farois) terra.push_back(&f);
    for (const BarrilOleo& b : barris) terra.push_back(&b);
    terra.push_back(&deposito);
    if (estado != EstadoJogo::MENU) terra.push_back(&faroleiro);

    std::sort(terra.begin(), terra.end(), [](const ObjetoJogo* a, const ObjetoJogo* b) {
        return a->GetPosicao().y < b->GetPosicao().y;
    });
    for (const ObjetoJogo* objeto : terra) objeto->Desenhar();
}

void Jogo::DesenharLuzes() const
{
    // 1) Escuridão da noite: mais escura à meia-noite, clareia ao amanhecer
    float escuridao = 0.6f;
    float amanhecer = 0.0f;
    if (estado != EstadoJogo::MENU) {
        const float p = ProgressoNoite();
        escuridao = 0.62f + 0.18f * std::sin(p * PI);
        if (p > 0.9f) {
            amanhecer = (p - 0.9f) / 0.1f;
            escuridao -= 0.35f * amanhecer;
        }
    }
    DrawRectangle(0, 0, Config::LARGURA_TELA, Config::ALTURA_TELA, Fade(Color{0, 5, 20, 255}, escuridao));

    if (amanhecer > 0.0f) {
        DrawRectangleGradientV(0, 0, Config::LARGURA_TELA, 260,
                               Fade(Color{255, 140, 80, 255}, 0.35f * amanhecer), BLANK);
    }

    // 2) Luzes somadas por cima (blend aditivo = efeito de brilho)
    BeginBlendMode(BLEND_ADDITIVE);
    for (const Farol& f : farois) f.DesenharLuz();
    for (const auto& n : navios) n->DesenharLuzes();
    deposito.DesenharLuz();
    if (estado != EstadoJogo::MENU) faroleiro.DesenharLuz();
    EndBlendMode();

    // 3) Indicadores dos faróis por cima de tudo (para ficarem legíveis)
    if (estado != EstadoJogo::MENU) {
        for (const Farol& f : farois) f.DesenharIndicadores();

        const std::string texto = TextoInteracao();
        if (!texto.empty() && estado == EstadoJogo::JOGANDO) {
            const Vector2 p = faroleiro.GetPosicao();
            const int larguraTexto = MeasureText(texto.c_str(), 16);
            DrawRectangle(static_cast<int>(p.x) - larguraTexto / 2 - 6, static_cast<int>(p.y) - 80,
                          larguraTexto + 12, 22, Fade(BLACK, 0.6f));
            Util::TextoCentralizado(texto.c_str(), p.x, p.y - 77, 16, YELLOW);
        }
    }
}

void Jogo::DesenharHUD() const
{
    DrawRectangle(0, 0, Config::LARGURA_TELA, 40, Fade(BLACK, 0.65f));

    // Noite e relógio (18:00 -> 06:00)
    const float horas = 18.0f + 12.0f * ProgressoNoite();
    const int h = static_cast<int>(horas) % 24;
    const int m = (static_cast<int>((horas - std::floor(horas)) * 60.0f) / 5) * 5;
    Util::TextoComSombra(TextFormat("NOITE %d", noite), 16, 10, 20, RAYWHITE);
    Util::TextoComSombra(TextFormat("%02d:%02d", h, m), 130, 10, 20, Color{255, 220, 140, 255});

    Util::TextoComSombra(TextFormat("Pontos: %d", pontos), 230, 10, 20, RAYWHITE);
    Util::TextoComSombra(TextFormat("Salvos: %d", naviosSalvos), 420, 10, 20, Color{120, 230, 140, 255});

    // Naufrágios: um quadrado por naufrágio permitido
    Util::TextoComSombra("Naufrágios:", 570, 10, 20, RAYWHITE);
    for (int i = 0; i < Config::NAUFRAGIOS_MAXIMOS; i++) {
        const int x = 700 + i * 24;
        if (i < naufragios) {
            DrawRectangle(x, 11, 18, 18, RED);
            DrawLine(x + 3, 14, x + 15, 26, WHITE);
            DrawLine(x + 15, 14, x + 3, 26, WHITE);
        } else {
            DrawRectangleLines(x, 11, 18, 18, Fade(RAYWHITE, 0.7f));
        }
    }

    // Óleo carregado
    Util::TextoComSombra("Óleo:", 800, 10, 20, RAYWHITE);
    for (int i = 0; i < faroleiro.GetCapacidade(); i++) {
        const int x = 862 + i * 20;
        if (i < faroleiro.GetOleo()) DrawRectangle(x, 11, 14, 18, Color{200, 70, 40, 255});
        else                         DrawRectangleLines(x, 11, 14, 18, Fade(RAYWHITE, 0.6f));
    }

    // Intensidade da tempestade
    Util::TextoComSombra("Tempestade", 950, 10, 20, RAYWHITE);
    const float intensidade = clima.GetIntensidade();
    DrawRectangle(1085, 13, 175, 14, Fade(DARKGRAY, 0.8f));
    DrawRectangle(1085, 13, static_cast<int>(175 * intensidade), 14,
                  intensidade > 0.7f ? Color{180, 80, 255, 255} : SKYBLUE);
    DrawRectangleLines(1085, 13, 175, 14, Fade(RAYWHITE, 0.6f));
}

void Jogo::DesenharMensagens() const
{
    // Mostra no máximo as 4 mensagens mais recentes
    const size_t inicio = (mensagens.size() > 4) ? mensagens.size() - 4 : 0;
    float y = 52.0f;
    for (size_t i = inicio; i < mensagens.size(); i++) {
        const Mensagem& msg = mensagens[i];
        const float alfa = std::min(1.0f, msg.tempo);  // some suavemente no último segundo
        const int largura = MeasureText(msg.texto.c_str(), 20);
        DrawRectangle(Config::LARGURA_TELA / 2 - largura / 2 - 10, static_cast<int>(y) - 4,
                      largura + 20, 28, Fade(BLACK, 0.55f * alfa));
        Util::TextoCentralizado(msg.texto.c_str(), Config::LARGURA_TELA / 2.0f, y, 20, Fade(msg.cor, alfa));
        y += 32.0f;
    }
}

void Jogo::DesenharPainel(float largura, float altura) const
{
    const float x = (Config::LARGURA_TELA - largura) / 2.0f;
    const float y = (Config::ALTURA_TELA - altura) / 2.0f;
    DrawRectangleRounded({x, y, largura, altura}, 0.08f, 8, Fade(Color{5, 10, 30, 255}, 0.88f));
    DrawRectangleRoundedLinesEx({x, y, largura, altura}, 0.08f, 8, 2.0f, Fade(Color{255, 220, 140, 255}, 0.8f));
}

void Jogo::DesenharMenu() const
{
    const float cx = Config::LARGURA_TELA / 2.0f;
    DesenharPainel(720, 470);

    Util::TextoCentralizado("FAROLEIRO", cx, 150, 72, Color{255, 220, 120, 255});
    Util::TextoCentralizado("Mantenha os faróis acesos e guie os navios em segurança",
                            cx, 232, 20, RAYWHITE);

    const char* linhas[] = {
        "Setas / WASD  -  andar pela costa",
        "E / Espaço  -  reabastecer farol ou pegar óleo no depósito",
        "Barris trazidos pela maré dão 1 galão extra",
        "Farol apagado = os navios não enxergam as rochas!",
        "P / ESC  -  pausar",
    };
    float y = 285.0f;
    for (const char* linha : linhas) {
        Util::TextoCentralizado(linha, cx, y, 20, LIGHTGRAY);
        y += 30.0f;
    }

    // Texto piscando
    if (std::fmod(tempoTotal, 1.0f) < 0.65f) {
        Util::TextoCentralizado("Pressione ENTER para começar", cx, 460, 26, YELLOW);
    }
    Util::TextoCentralizado(TextFormat("Recorde: %d", recorde), cx, 505, 20, Color{255, 220, 140, 255});
    Util::TextoCentralizado("ESC - sair", cx, 535, 16, GRAY);
}

void Jogo::DesenharPausa() const
{
    const float cx = Config::LARGURA_TELA / 2.0f;
    DesenharPainel(460, 220);
    Util::TextoCentralizado("PAUSADO", cx, 275, 48, YELLOW);
    Util::TextoCentralizado("P / ESC - continuar", cx, 345, 22, RAYWHITE);
    Util::TextoCentralizado("M - voltar ao menu", cx, 380, 22, LIGHTGRAY);
}

void Jogo::DesenharAmanheceu() const
{
    const float cx = Config::LARGURA_TELA / 2.0f;
    DesenharPainel(620, 360);
    Util::TextoCentralizado("AMANHECEU!", cx, 205, 56, Color{255, 190, 110, 255});
    Util::TextoCentralizado(TextFormat("Você sobreviveu à noite %d", noite), cx, 275, 24, RAYWHITE);
    Util::TextoCentralizado(TextFormat("Navios salvos: %d", naviosSalvos), cx, 320, 22, Color{120, 230, 140, 255});
    Util::TextoCentralizado(TextFormat("Bônus do amanhecer: +%d", bonusAmanhecer), cx, 352, 22, YELLOW);
    Util::TextoCentralizado(TextFormat("Pontuação: %d", pontos), cx, 384, 22, RAYWHITE);
    if (novoRecorde) Util::TextoCentralizado("NOVO RECORDE!", cx, 418, 22, GOLD);
    Util::TextoCentralizado("ENTER - próxima noite (mais difícil)    M - menu", cx, 470, 20, LIGHTGRAY);
}

void Jogo::DesenharFimDeJogo() const
{
    const float cx = Config::LARGURA_TELA / 2.0f;
    DesenharPainel(620, 340);
    Util::TextoCentralizado("FIM DE JOGO", cx, 215, 56, RED);
    Util::TextoCentralizado("Naufrágios demais... a capitania cassou sua licença!", cx, 285, 20, RAYWHITE);
    Util::TextoCentralizado(TextFormat("Chegou até a noite %d  |  Navios salvos: %d", noite, naviosSalvos),
                            cx, 325, 22, LIGHTGRAY);
    Util::TextoCentralizado(TextFormat("Pontuação final: %d", pontos), cx, 362, 26, YELLOW);
    if (novoRecorde) Util::TextoCentralizado("NOVO RECORDE!", cx, 400, 22, GOLD);
    else             Util::TextoCentralizado(TextFormat("Recorde: %d", recorde), cx, 400, 20, Color{255, 220, 140, 255});
    Util::TextoCentralizado("ENTER - jogar novamente    M - menu", cx, 450, 20, LIGHTGRAY);
}

// ===================================================================
// Utilidades
// ===================================================================

void Jogo::AdicionarMensagem(const std::string& texto, Color cor)
{
    mensagens.push_back({texto, cor, 3.5f});
}

void Jogo::CarregarRecorde()
{
    std::ifstream arquivo(ARQUIVO_RECORDE);
    if (!(arquivo >> recorde)) recorde = 0;
}

void Jogo::SalvarRecorde() const
{
    std::ofstream arquivo(ARQUIVO_RECORDE);
    if (arquivo) arquivo << recorde;
}
