/**
 * @file dialoginstrutor.h
 * @brief Formulário de cadastro e edição de instrutor.
 */
#ifndef DIALOGINSTRUTOR_H
#define DIALOGINSTRUTOR_H

#include <QDialog>
#include "../modelos/academia.h"

namespace Ui { class DialogInstrutor; }

class DialogInstrutor : public QDialog
{
    Q_OBJECT

public:
    DialogInstrutor(Academia &academia, Instrutor *instrutor = nullptr, QWidget *parent = nullptr);
    ~DialogInstrutor() override;

    /// Instrutor criado ou editado (válido depois de o diálogo ser aceito)
    Instrutor *getInstrutor() const;

private slots:
    void salvar(); ///< Valida os campos e grava os dados

private:
    Ui::DialogInstrutor *ui;
    Academia &academia;
    Instrutor *instrutor;
};

#endif // DIALOGINSTRUTOR_H
