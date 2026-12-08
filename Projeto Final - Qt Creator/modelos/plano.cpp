/**
 * @file plano.cpp
 * @brief Implementação dos planos de pagamento.
 */
#include "plano.h"

Plano::Plano(double valor) : valorBase(valor) {}

double Plano::getValorBase() const { return valorBase; }

// Divide o total pelo número de meses (usa os métodos virtuais)
double Plano::valorPorMes() const
{
    return calcularValor() / getMeses();
}

// Cria o objeto do tipo certo de acordo com o nome escolhido na tela
Plano *Plano::criar(const QString &nome, double valorBase)
{
    if (nome == "Trimestral")
        return new PlanoTrimestral(valorBase);
    if (nome == "Anual")
        return new PlanoAnual(valorBase);
    return new PlanoMensal(valorBase); // padrão
}

QStringList Plano::tiposDisponiveis()
{
    return {"Mensal", "Trimestral", "Anual"};
}

// ---- Cálculo de cada plano (polimorfismo) ----

double PlanoMensal::calcularValor() const
{
    return valorBase;
}

double PlanoTrimestral::calcularValor() const
{
    return valorBase * 3 * 0.9; // 10% de desconto
}

double PlanoAnual::calcularValor() const
{
    return valorBase * 12 * 0.8; // 20% de desconto
}
