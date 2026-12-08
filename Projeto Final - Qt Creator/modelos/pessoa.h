/**
 * @file pessoa.h
 * @brief Declaração da classe abstrata Pessoa.
 *
 * Pessoa reúne os dados comuns a todas as pessoas cadastradas na academia
 * (alunos e instrutores). Por ter um método virtual puro, ela não pode ser
 * instanciada diretamente: serve apenas como base para a herança.
 */
#ifndef PESSOA_H
#define PESSOA_H

#include <QString>
#include <QJsonObject>

class Pessoa
{
protected:
    int id;            ///< Identificador único gerado pela classe Academia
    QString nome;      ///< Nome completo
    QString cpf;       ///< CPF no formato 000.000.000-00
    QString telefone;  ///< Telefone no formato (00) 00000-0000

public:
    Pessoa(int id, const QString &nome, const QString &cpf, const QString &telefone);
    virtual ~Pessoa() = default;

    // ---- Getters (encapsulamento: os atributos só são lidos por métodos) ----
    int getId() const;
    QString getNome() const;
    QString getCpf() const;
    QString getTelefone() const;

    // ---- Setters ----
    void setNome(const QString &valor);
    void setCpf(const QString &valor);
    void setTelefone(const QString &valor);

    /**
     * @brief Retorna um texto resumido com os dados da pessoa.
     * Método virtual puro: cada classe derivada decide o que exibir
     * (exemplo de polimorfismo).
     */
    virtual QString exibirInfo() const = 0;

    /// Converte os dados comuns para JSON (as classes filhas complementam).
    virtual QJsonObject toJson() const;

    /// Retorna apenas os dígitos de um texto (remove pontos, traços etc.)
    static QString somenteDigitos(const QString &texto);
    /// CPF completo: 11 dígitos
    static bool cpfCompleto(const QString &cpf);
    /// Telefone completo: 10 ou 11 dígitos com DDD
    static bool telefoneCompleto(const QString &telefone);
};

#endif // PESSOA_H
