/**
 * @file academia.h
 * @brief Classe Academia: gerencia alunos e instrutores e grava os dados.
 *
 * A Academia mantém uma agregação com alunos e instrutores: guarda as
 * listas, gera os identificadores e concentra as operações de cadastro,
 * remoção, busca e persistência em JSON.
 */
#ifndef ACADEMIA_H
#define ACADEMIA_H

#include <QList>
#include <QString>
#include "aluno.h"
#include "instrutor.h"

class Academia
{
private:
    QList<Aluno *> alunos;
    QList<Instrutor *> instrutores;
    int proximoId = 1; ///< Próximo identificador livre

public:
    Academia() = default;
    ~Academia();

    // A academia é dona dos objetos, então a cópia é proibida
    Academia(const Academia &) = delete;
    Academia &operator=(const Academia &) = delete;

    /// Gera um novo id único para alunos e instrutores
    int gerarId();

    // ---- Alunos ----
    void cadastrarAluno(Aluno *aluno);
    bool removerAluno(int id);
    Aluno *buscarAluno(int id) const;
    QList<Aluno *> buscarAlunosPorNome(const QString &trecho) const;
    const QList<Aluno *> &getAlunos() const;

    // ---- Instrutores ----
    void cadastrarInstrutor(Instrutor *instrutor);
    bool removerInstrutor(int id);
    Instrutor *buscarInstrutor(int id) const;
    QList<Instrutor *> buscarInstrutoresPorNome(const QString &trecho) const;
    const QList<Instrutor *> &getInstrutores() const;

    /// Verifica se o CPF já pertence a outra pessoa (ignora o id informado)
    bool cpfEmUso(const QString &cpf, int ignorarId = -1) const;

    /// Soma do valor mensal equivalente de todos os planos
    double faturamentoMensalEstimado() const;

    // ---- Persistência ----
    bool salvarJson(const QString &caminho) const;
    bool carregarJson(const QString &caminho);

    /// Apaga todos os dados da memória
    void limpar();
};

#endif // ACADEMIA_H
