/**
 * @file aluno.cpp
 * @brief Implementação da classe Aluno.
 */
#include "aluno.h"
#include <QLocale>

Aluno::Aluno(int id, const QString &nome, const QString &cpf, const QString &telefone,
             const QDate &dataMatricula, Plano *plano)
    : Pessoa(id, nome, cpf, telefone), dataMatricula(dataMatricula), plano(plano)
{
}

// Destrutor: libera a memória do plano
Aluno::~Aluno()
{
    delete plano;
}

QDate Aluno::getDataMatricula() const { return dataMatricula; }
void Aluno::setDataMatricula(const QDate &data) { dataMatricula = data; }

Plano *Aluno::getPlano() const { return plano; }

void Aluno::setPlano(Plano *novoPlano)
{
    if (novoPlano == plano)
        return;
    delete plano;
    plano = novoPlano;
}

FichaTreino &Aluno::getFicha() { return ficha; }
const FichaTreino &Aluno::getFicha() const { return ficha; }

QString Aluno::exibirInfo() const
{
    QLocale br(QLocale::Portuguese, QLocale::Brazil);
    QString nomePlano = plano ? plano->getNome() : "Sem plano";
    double valor = plano ? plano->calcularValor() : 0.0; // chamada polimórfica
    return QString("Aluno: %1 | Plano %2 | %3")
        .arg(nome, nomePlano, br.toCurrencyString(valor, "R$"));
}

QJsonObject Aluno::toJson() const
{
    QJsonObject obj = Pessoa::toJson();
    obj["dataMatricula"] = dataMatricula.toString(Qt::ISODate);
    obj["plano"] = plano ? plano->getNome() : "Mensal";
    obj["valorBase"] = plano ? plano->getValorBase() : VALOR_BASE_PADRAO;
    obj["ficha"] = ficha.toJson();
    return obj;
}

Aluno *Aluno::fromJson(const QJsonObject &obj, int &idInstrutorFicha)
{
    Plano *plano = Plano::criar(obj["plano"].toString(),
                                obj["valorBase"].toDouble(VALOR_BASE_PADRAO));
    auto *aluno = new Aluno(obj["id"].toInt(), obj["nome"].toString(), obj["cpf"].toString(),
                            obj["telefone"].toString(),
                            QDate::fromString(obj["dataMatricula"].toString(), Qt::ISODate),
                            plano);
    aluno->ficha.fromJson(obj["ficha"].toObject(), idInstrutorFicha);
    return aluno;
}
