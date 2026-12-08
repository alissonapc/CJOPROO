/**
 * @file plano.h
 * @brief Hierarquia de planos de pagamento da academia.
 *
 * Plano é uma classe abstrata. Cada tipo de plano (mensal, trimestral e
 * anual) calcula o seu valor de forma diferente, sobrescrevendo o método
 * virtual calcularValor(). Esse é o principal exemplo de polimorfismo do
 * sistema: quem usa um Plano* não precisa saber qual é o tipo concreto.
 */
#ifndef PLANO_H
#define PLANO_H

#include <QString>
#include <QStringList>

/// Valor da mensalidade de referência usado em todos os planos (R$)
constexpr double VALOR_BASE_PADRAO = 120.0;

class Plano
{
protected:
    double valorBase; ///< Valor mensal de referência

public:
    explicit Plano(double valor);
    virtual ~Plano() = default;

    double getValorBase() const;

    /// Valor total cobrado pelo período do plano (virtual puro)
    virtual double calcularValor() const = 0;
    /// Nome do plano exibido na tela (virtual puro)
    virtual QString getNome() const = 0;
    /// Quantidade de meses cobertos pelo plano (virtual puro)
    virtual int getMeses() const = 0;

    /// Valor equivalente por mês, útil para comparar os planos
    double valorPorMes() const;

    /**
     * @brief Fábrica: cria o plano concreto a partir do nome.
     * @return Ponteiro para um novo objeto (quem chama passa a ser o dono).
     */
    static Plano *criar(const QString &nome, double valorBase = VALOR_BASE_PADRAO);

    /// Lista com os nomes de todos os planos disponíveis
    static QStringList tiposDisponiveis();
};

// ---------------------------------------------------------------------------
// Plano mensal: paga o valor base, sem desconto
// ---------------------------------------------------------------------------
class PlanoMensal : public Plano
{
public:
    explicit PlanoMensal(double valor) : Plano(valor) {}
    double calcularValor() const override;
    QString getNome() const override { return "Mensal"; }
    int getMeses() const override { return 1; }
};

// ---------------------------------------------------------------------------
// Plano trimestral: 3 meses com 10% de desconto
// ---------------------------------------------------------------------------
class PlanoTrimestral : public Plano
{
public:
    explicit PlanoTrimestral(double valor) : Plano(valor) {}
    double calcularValor() const override;
    QString getNome() const override { return "Trimestral"; }
    int getMeses() const override { return 3; }
};

// ---------------------------------------------------------------------------
// Plano anual: 12 meses com 20% de desconto
// ---------------------------------------------------------------------------
class PlanoAnual : public Plano
{
public:
    explicit PlanoAnual(double valor) : Plano(valor) {}
    double calcularValor() const override;
    QString getNome() const override { return "Anual"; }
    int getMeses() const override { return 12; }
};

#endif // PLANO_H
