/**
 * @file dialogaluno.h
 * @brief Formulário de cadastro e edição de aluno.
 */
#ifndef DIALOGALUNO_H
#define DIALOGALUNO_H

#include <QDialog>
#include "../modelos/academia.h"

namespace Ui { class DialogAluno; }

class DialogAluno : public QDialog
{
    Q_OBJECT

public:
    /**
     * @param academia Usada para gerar o id e checar CPF repetido.
     * @param aluno    Aluno a editar; nulo para um novo cadastro.
     */
    DialogAluno(Academia &academia, Aluno *aluno = nullptr, QWidget *parent = nullptr);
    ~DialogAluno() override;

    /// Aluno criado ou editado (válido depois de o diálogo ser aceito)
    Aluno *getAluno() const;

private slots:
    void atualizarValor(); ///< Recalcula o valor quando o plano muda
    void salvar();         ///< Valida os campos e grava os dados

private:
    Ui::DialogAluno *ui;
    Academia &academia;
    Aluno *aluno; ///< nulo até salvar um aluno novo
};

#endif // DIALOGALUNO_H
