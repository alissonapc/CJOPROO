/**
 * @file fichatreino.h
 * @brief Classe FichaTreino: lista de exercícios de um aluno.
 *
 * A ficha é composta por exercícios (composição) e aponta para o
 * instrutor responsável (associação).
 */
#ifndef FICHATREINO_H
#define FICHATREINO_H

#include <QList>
#include "exercicio.h"
#include "instrutor.h"

class FichaTreino
{
private:
    Instrutor *responsavel = nullptr; ///< Instrutor que montou a ficha (pode ser nulo)
    QList<Exercicio> exercicios;      ///< Exercícios da ficha

public:
    FichaTreino() = default;

    Instrutor *getResponsavel() const;
    void setResponsavel(Instrutor *instrutor);

    const QList<Exercicio> &getExercicios() const;
    void adicionarExercicio(const Exercicio &exercicio);
    void removerExercicio(int indice);
    void limpar();
    int quantidade() const;

    /// Salva a ficha; o instrutor é gravado apenas pelo id
    QJsonObject toJson() const;
    /// Lê os exercícios; o id do instrutor é devolvido para ser resolvido depois
    void fromJson(const QJsonObject &obj, int &idInstrutor);
};

#endif // FICHATREINO_H
