/**
 * @file aluno.h
 * @brief Classe Aluno, derivada de Pessoa.
 *
 * O aluno possui um plano (associação com a hierarquia Plano) e uma
 * ficha de treino (composição: a ficha existe apenas junto com o aluno).
 */
#ifndef ALUNO_H
#define ALUNO_H

#include <QDate>
#include "pessoa.h"
#include "plano.h"
#include "fichatreino.h"

class Aluno : public Pessoa
{
private:
    QDate dataMatricula;     ///< Data em que o aluno se matriculou
    Plano *plano = nullptr;  ///< Plano contratado (o aluno é dono do objeto)
    FichaTreino ficha;       ///< Ficha de treino do aluno

public:
    Aluno(int id, const QString &nome, const QString &cpf, const QString &telefone,
          const QDate &dataMatricula, Plano *plano);
    ~Aluno() override;

    // O aluno é dono do ponteiro de plano, então a cópia é proibida
    Aluno(const Aluno &) = delete;
    Aluno &operator=(const Aluno &) = delete;

    QDate getDataMatricula() const;
    void setDataMatricula(const QDate &data);

    Plano *getPlano() const;
    /// Troca o plano, liberando o anterior
    void setPlano(Plano *novoPlano);

    FichaTreino &getFicha();
    const FichaTreino &getFicha() const;

    /// Sobrescreve o método de Pessoa (polimorfismo)
    QString exibirInfo() const override;

    QJsonObject toJson() const override;
    /// Cria o aluno a partir do JSON; devolve o id do instrutor da ficha
    static Aluno *fromJson(const QJsonObject &obj, int &idInstrutorFicha);
};

#endif // ALUNO_H
