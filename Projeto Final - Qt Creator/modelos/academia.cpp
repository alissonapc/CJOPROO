/**
 * @file academia.cpp
 * @brief Implementação da classe Academia.
 */
#include "academia.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QHash>

Academia::~Academia()
{
    limpar();
}

int Academia::gerarId()
{
    return proximoId++;
}

void Academia::limpar()
{
    qDeleteAll(alunos);       // libera a memória de cada aluno
    qDeleteAll(instrutores);
    alunos.clear();
    instrutores.clear();
    proximoId = 1;
}

// ============================ ALUNOS ============================

void Academia::cadastrarAluno(Aluno *aluno)
{
    if (aluno)
        alunos.append(aluno);
}

bool Academia::removerAluno(int id)
{
    for (int i = 0; i < alunos.size(); ++i) {
        if (alunos[i]->getId() == id) {
            delete alunos.takeAt(i);
            return true;
        }
    }
    return false;
}

Aluno *Academia::buscarAluno(int id) const
{
    for (Aluno *a : alunos)
        if (a->getId() == id)
            return a;
    return nullptr;
}

// Busca sem diferenciar maiúsculas e minúsculas
QList<Aluno *> Academia::buscarAlunosPorNome(const QString &trecho) const
{
    QList<Aluno *> resultado;
    for (Aluno *a : alunos)
        if (a->getNome().contains(trecho.trimmed(), Qt::CaseInsensitive))
            resultado.append(a);
    return resultado;
}

const QList<Aluno *> &Academia::getAlunos() const { return alunos; }

// ========================== INSTRUTORES ==========================

void Academia::cadastrarInstrutor(Instrutor *instrutor)
{
    if (instrutor)
        instrutores.append(instrutor);
}

bool Academia::removerInstrutor(int id)
{
    for (int i = 0; i < instrutores.size(); ++i) {
        if (instrutores[i]->getId() == id) {
            Instrutor *removido = instrutores.takeAt(i);
            // Desvincula o instrutor das fichas para não deixar ponteiro inválido
            for (Aluno *a : alunos)
                if (a->getFicha().getResponsavel() == removido)
                    a->getFicha().setResponsavel(nullptr);
            delete removido;
            return true;
        }
    }
    return false;
}

Instrutor *Academia::buscarInstrutor(int id) const
{
    for (Instrutor *i : instrutores)
        if (i->getId() == id)
            return i;
    return nullptr;
}

QList<Instrutor *> Academia::buscarInstrutoresPorNome(const QString &trecho) const
{
    QList<Instrutor *> resultado;
    for (Instrutor *i : instrutores)
        if (i->getNome().contains(trecho.trimmed(), Qt::CaseInsensitive))
            resultado.append(i);
    return resultado;
}

const QList<Instrutor *> &Academia::getInstrutores() const { return instrutores; }

// ============================ REGRAS ============================

bool Academia::cpfEmUso(const QString &cpf, int ignorarId) const
{
    for (Aluno *a : alunos)
        if (a->getId() != ignorarId && a->getCpf() == cpf)
            return true;
    for (Instrutor *i : instrutores)
        if (i->getId() != ignorarId && i->getCpf() == cpf)
            return true;
    return false;
}

double Academia::faturamentoMensalEstimado() const
{
    double total = 0.0;
    for (Aluno *a : alunos)
        if (a->getPlano())
            total += a->getPlano()->valorPorMes(); // polimorfismo
    return total;
}

// ========================= PERSISTÊNCIA =========================

bool Academia::salvarJson(const QString &caminho) const
{
    QJsonArray listaInstrutores;
    for (Instrutor *i : instrutores)
        listaInstrutores.append(i->toJson());

    QJsonArray listaAlunos;
    for (Aluno *a : alunos)
        listaAlunos.append(a->toJson());

    QJsonObject raiz;
    raiz["proximoId"] = proximoId;
    raiz["instrutores"] = listaInstrutores;
    raiz["alunos"] = listaAlunos;

    QFile arquivo(caminho);
    if (!arquivo.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    arquivo.write(QJsonDocument(raiz).toJson(QJsonDocument::Indented));
    return true;
}

bool Academia::carregarJson(const QString &caminho)
{
    QFile arquivo(caminho);
    if (!arquivo.open(QIODevice::ReadOnly))
        return false;

    QJsonParseError erro;
    QJsonDocument doc = QJsonDocument::fromJson(arquivo.readAll(), &erro);
    if (erro.error != QJsonParseError::NoError || !doc.isObject())
        return false;

    limpar();
    QJsonObject raiz = doc.object();

    // Primeiro os instrutores, porque as fichas dos alunos apontam para eles
    for (const QJsonValue &v : raiz["instrutores"].toArray())
        instrutores.append(Instrutor::fromJson(v.toObject()));

    for (const QJsonValue &v : raiz["alunos"].toArray()) {
        int idInstrutor = -1;
        Aluno *aluno = Aluno::fromJson(v.toObject(), idInstrutor);
        aluno->getFicha().setResponsavel(buscarInstrutor(idInstrutor));
        alunos.append(aluno);
    }

    // Garante que o próximo id não repita nenhum já usado
    int maior = 0;
    for (Aluno *a : alunos) maior = qMax(maior, a->getId());
    for (Instrutor *i : instrutores) maior = qMax(maior, i->getId());
    proximoId = qMax(raiz["proximoId"].toInt(1), maior + 1);
    return true;
}
