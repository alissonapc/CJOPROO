/**
 * @file pessoa.cpp
 * @brief Implementação da classe abstrata Pessoa.
 */
#include "pessoa.h"

// Construtor: inicializa todos os atributos comuns
Pessoa::Pessoa(int id, const QString &nome, const QString &cpf, const QString &telefone)
    : id(id), nome(nome), cpf(cpf), telefone(telefone)
{
}

int Pessoa::getId() const { return id; }
QString Pessoa::getNome() const { return nome; }
QString Pessoa::getCpf() const { return cpf; }
QString Pessoa::getTelefone() const { return telefone; }

void Pessoa::setNome(const QString &valor) { nome = valor.trimmed(); }
void Pessoa::setCpf(const QString &valor) { cpf = valor; }
void Pessoa::setTelefone(const QString &valor) { telefone = valor; }

// Grava os atributos comuns em um objeto JSON
QJsonObject Pessoa::toJson() const
{
    QJsonObject obj;
    obj["id"] = id;
    obj["nome"] = nome;
    obj["cpf"] = cpf;
    obj["telefone"] = telefone;
    return obj;
}

QString Pessoa::somenteDigitos(const QString &texto)
{
    QString digitos;
    for (const QChar &c : texto)
        if (c.isDigit())
            digitos.append(c);
    return digitos;
}

bool Pessoa::cpfCompleto(const QString &cpf)
{
    return somenteDigitos(cpf).size() == 11;
}

bool Pessoa::telefoneCompleto(const QString &telefone)
{
    const int n = somenteDigitos(telefone).size();
    return n == 10 || n == 11;
}
