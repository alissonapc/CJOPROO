/**
 * @file mainwindow.h
 * @brief Janela principal do sistema.
 *
 * A janela apenas exibe os dados e repassa as ações do usuário para a
 * classe Academia, que concentra as regras de negócio.
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../modelos/academia.h"

namespace Ui { class MainWindow; }

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /// @param arquivoDados Caminho do arquivo JSON onde os dados são gravados
    explicit MainWindow(const QString &arquivoDados, QWidget *parent = nullptr);
    ~MainWindow() override;

    Academia &getAcademia(); ///< Acesso à academia (usado para testes)
    void atualizarTudo();    ///< Redesenha todas as tabelas

private slots:
    // ---- Alunos ----
    void novoAluno();
    void editarAluno();
    void excluirAluno();
    void abrirFicha();
    void atualizarTabelaAlunos();
    // ---- Instrutores ----
    void novoInstrutor();
    void editarInstrutor();
    void excluirInstrutor();
    void atualizarTabelaInstrutores();

private:
    void configurarTabelas();
    void atualizarPlanos();
    void atualizarStatus();
    void salvar();                       ///< Grava o JSON após cada alteração
    int idSelecionado(class QTableWidget *tabela) const;
    bool confirmar(const QString &titulo, const QString &texto);

    Ui::MainWindow *ui;
    Academia academia;
    QString arquivoDados;
};

#endif // MAINWINDOW_H
