/**
 * @file instrutor.h
 * @brief Classe Instrutor, derivada de Pessoa.
 */
#ifndef INSTRUTOR_H
#define INSTRUTOR_H

#include "pessoa.h"

class Instrutor : public Pessoa
{
private:
    QString cref;          ///< Registro no Conselho Regional de Educação Física
    QString especialidade; ///< Área de atuação (musculação, funcional etc.)

public:
    Instrutor(int id, const QString &nome, const QString &cpf, const QString &telefone,
              const QString &cref, const QString &especialidade);

    QString getCref() const;
    QString getEspecialidade() const;
    void setCref(const QString &valor);
    void setEspecialidade(const QString &valor);

    /// Sobrescreve o método de Pessoa (polimorfismo)
    QString exibirInfo() const override;

    QJsonObject toJson() const override;
    static Instrutor *fromJson(const QJsonObject &obj);
};

#endif // INSTRUTOR_H
