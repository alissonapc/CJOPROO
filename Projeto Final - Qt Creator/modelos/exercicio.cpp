/**
 * @file exercicio.cpp
 * @brief Implementação da classe Exercicio.
 */
#include "exercicio.h"

Exercicio::Exercicio(const QString &nome, int series, int repeticoes)
    : nome(nome), series(series), repeticoes(repeticoes)
{
}

QString Exercicio::getNome() const { return nome; }
int Exercicio::getSeries() const { return series; }
int Exercicio::getRepeticoes() const { return repeticoes; }

void Exercicio::setNome(const QString &valor) { nome = valor.trimmed(); }
// Garante que séries e repetições sejam sempre positivas
void Exercicio::setSeries(int valor) { series = valor > 0 ? valor : 1; }
void Exercicio::setRepeticoes(int valor) { repeticoes = valor > 0 ? valor : 1; }

QString Exercicio::resumo() const
{
    return QString("%1 x %2").arg(series).arg(repeticoes);
}

QJsonObject Exercicio::toJson() const
{
    QJsonObject obj;
    obj["nome"] = nome;
    obj["series"] = series;
    obj["repeticoes"] = repeticoes;
    return obj;
}

Exercicio Exercicio::fromJson(const QJsonObject &obj)
{
    return Exercicio(obj["nome"].toString(),
                     obj["series"].toInt(3),
                     obj["repeticoes"].toInt(10));
}
