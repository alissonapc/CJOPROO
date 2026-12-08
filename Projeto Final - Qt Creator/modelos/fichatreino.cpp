/**
 * @file fichatreino.cpp
 * @brief Implementação da classe FichaTreino.
 */
#include "fichatreino.h"
#include <QJsonArray>

Instrutor *FichaTreino::getResponsavel() const { return responsavel; }
void FichaTreino::setResponsavel(Instrutor *instrutor) { responsavel = instrutor; }

const QList<Exercicio> &FichaTreino::getExercicios() const { return exercicios; }

void FichaTreino::adicionarExercicio(const Exercicio &exercicio)
{
    exercicios.append(exercicio);
}

// Remove só se o índice for válido
void FichaTreino::removerExercicio(int indice)
{
    if (indice >= 0 && indice < exercicios.size())
        exercicios.removeAt(indice);
}

void FichaTreino::limpar() { exercicios.clear(); }
int FichaTreino::quantidade() const { return exercicios.size(); }

QJsonObject FichaTreino::toJson() const
{
    QJsonObject obj;
    obj["idInstrutor"] = responsavel ? responsavel->getId() : -1;
    QJsonArray lista;
    for (const Exercicio &e : exercicios)
        lista.append(e.toJson());
    obj["exercicios"] = lista;
    return obj;
}

void FichaTreino::fromJson(const QJsonObject &obj, int &idInstrutor)
{
    idInstrutor = obj["idInstrutor"].toInt(-1);
    exercicios.clear();
    const QJsonArray lista = obj["exercicios"].toArray();
    for (const QJsonValue &v : lista)
        exercicios.append(Exercicio::fromJson(v.toObject()));
}
