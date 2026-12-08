/**
 * @file dialogficha.h
 * @brief Tela de montagem da ficha de treino de um aluno.
 *
 * As alterações são feitas em uma cópia da ficha e só passam para o aluno
 * quando o usuário clica em Salvar.
 */
#ifndef DIALOGFICHA_H
#define DIALOGFICHA_H

#include <QDialog>
#include "../modelos/academia.h"

namespace Ui { class DialogFicha; }

class DialogFicha : public QDialog
{
    Q_OBJECT

public:
    DialogFicha(const Academia &academia, Aluno &aluno, QWidget *parent = nullptr);
    ~DialogFicha() override;

private slots:
    void adicionarExercicio();
    void removerExercicio();
    void salvar();

private:
    void atualizarTabela(); ///< Redesenha a tabela a partir da cópia da ficha

    Ui::DialogFicha *ui;
    const Academia &academia;
    Aluno &aluno;
    FichaTreino copia; ///< Ficha em edição
};

#endif // DIALOGFICHA_H
