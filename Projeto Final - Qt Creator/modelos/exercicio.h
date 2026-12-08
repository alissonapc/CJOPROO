/**
 * @file exercicio.h
 * @brief Classe Exercicio: um item da ficha de treino.
 */
#ifndef EXERCICIO_H
#define EXERCICIO_H

#include <QString>
#include <QJsonObject>

class Exercicio
{
private:
    QString nome;   ///< Nome do exercício (ex.: Supino reto)
    int series;     ///< Quantidade de séries
    int repeticoes; ///< Repetições por série

public:
    Exercicio(const QString &nome = "", int series = 3, int repeticoes = 10);

    QString getNome() const;
    int getSeries() const;
    int getRepeticoes() const;

    void setNome(const QString &valor);
    void setSeries(int valor);
    void setRepeticoes(int valor);

    /// Texto no formato "3 x 12"
    QString resumo() const;

    QJsonObject toJson() const;
    static Exercicio fromJson(const QJsonObject &obj);
};

#endif // EXERCICIO_H
