/**
 * @file instrutor.cpp
 * @brief Implementação da classe Instrutor.
 */
#include "instrutor.h"

// O construtor repassa os dados comuns para o construtor de Pessoa
Instrutor::Instrutor(int id, const QString &nome, const QString &cpf, const QString &telefone,
                     const QString &cref, const QString &especialidade)
    : Pessoa(id, nome, cpf, telefone), cref(cref), especialidade(especialidade)
{
}

QString Instrutor::getCref() const { return cref; }
QString Instrutor::getEspecialidade() const { return especialidade; }
void Instrutor::setCref(const QString &valor) { cref = valor.trimmed(); }
void Instrutor::setEspecialidade(const QString &valor) { especialidade = valor.trimmed(); }

QString Instrutor::exibirInfo() const
{
    return QString("Instrutor: %1 | CREF: %2 | %3").arg(nome, cref, especialidade);
}

// Reaproveita o JSON da classe base e acrescenta os campos próprios
QJsonObject Instrutor::toJson() const
{
    QJsonObject obj = Pessoa::toJson();
    obj["cref"] = cref;
    obj["especialidade"] = especialidade;
    return obj;
}

Instrutor *Instrutor::fromJson(const QJsonObject &obj)
{
    return new Instrutor(obj["id"].toInt(), obj["nome"].toString(), obj["cpf"].toString(),
                         obj["telefone"].toString(), obj["cref"].toString(),
                         obj["especialidade"].toString());
}
