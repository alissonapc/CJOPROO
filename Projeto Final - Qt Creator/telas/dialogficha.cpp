/**
 * @file dialogficha.cpp
 * @brief Implementação da tela de ficha de treino.
 */
#include "dialogficha.h"
#include "ui_dialogficha.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>

DialogFicha::DialogFicha(const Academia &academia, Aluno &aluno, QWidget *parent)
    : QDialog(parent), ui(new Ui::DialogFicha), academia(academia), aluno(aluno),
      copia(aluno.getFicha())
{
    ui->setupUi(this);
    ui->botoes->button(QDialogButtonBox::Save)->setText("Salvar");
    ui->botoes->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    ui->labelAluno->setText(QString("<b>Aluno:</b> %1 &nbsp;&nbsp; <b>Plano:</b> %2")
                                .arg(aluno.getNome(),
                                     aluno.getPlano() ? aluno.getPlano()->getNome() : "-"));

    // Lista de instrutores; o id fica guardado como dado de cada item
    ui->comboInstrutor->addItem("(nenhum)", -1);
    for (Instrutor *i : academia.getInstrutores())
        ui->comboInstrutor->addItem(QString("%1 (%2)").arg(i->getNome(), i->getEspecialidade()),
                                    i->getId());
    if (copia.getResponsavel()) {
        int indice = ui->comboInstrutor->findData(copia.getResponsavel()->getId());
        ui->comboInstrutor->setCurrentIndex(qMax(0, indice));
    }

    // Configuração da tabela de exercícios
    ui->tabelaExercicios->setColumnCount(3);
    ui->tabelaExercicios->setHorizontalHeaderLabels({"Exercício", "Séries", "Repetições"});
    ui->tabelaExercicios->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->tabelaExercicios->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tabelaExercicios->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tabelaExercicios->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tabelaExercicios->verticalHeader()->setVisible(false);
    ui->tabelaExercicios->setAlternatingRowColors(true);

    connect(ui->btnAdicionar, &QPushButton::clicked, this, &DialogFicha::adicionarExercicio);
    connect(ui->editExercicio, &QLineEdit::returnPressed, this, &DialogFicha::adicionarExercicio);
    connect(ui->btnRemover, &QPushButton::clicked, this, &DialogFicha::removerExercicio);
    connect(ui->botoes, &QDialogButtonBox::accepted, this, &DialogFicha::salvar);
    connect(ui->botoes, &QDialogButtonBox::rejected, this, &QDialog::reject);

    atualizarTabela();
}

DialogFicha::~DialogFicha()
{
    delete ui;
}

void DialogFicha::atualizarTabela()
{
    const QList<Exercicio> &lista = copia.getExercicios();
    ui->tabelaExercicios->setRowCount(lista.size());
    for (int linha = 0; linha < lista.size(); ++linha) {
        const Exercicio &e = lista[linha];
        ui->tabelaExercicios->setItem(linha, 0, new QTableWidgetItem(e.getNome()));
        auto *series = new QTableWidgetItem(QString::number(e.getSeries()));
        auto *reps = new QTableWidgetItem(QString::number(e.getRepeticoes()));
        series->setTextAlignment(Qt::AlignCenter);
        reps->setTextAlignment(Qt::AlignCenter);
        ui->tabelaExercicios->setItem(linha, 1, series);
        ui->tabelaExercicios->setItem(linha, 2, reps);
    }
}

void DialogFicha::adicionarExercicio()
{
    const QString nome = ui->editExercicio->text().trimmed();
    if (nome.isEmpty()) {
        QMessageBox::warning(this, "Campo vazio", "Digite o nome do exercício.");
        return;
    }
    copia.adicionarExercicio(Exercicio(nome, ui->spinSeries->value(), ui->spinRepeticoes->value()));
    ui->editExercicio->clear();
    ui->editExercicio->setFocus();
    atualizarTabela();
}

void DialogFicha::removerExercicio()
{
    int linha = ui->tabelaExercicios->currentRow();
    if (linha < 0) {
        QMessageBox::information(this, "Remover", "Selecione um exercício na tabela.");
        return;
    }
    copia.removerExercicio(linha);
    atualizarTabela();
}

void DialogFicha::salvar()
{
    // Associa o instrutor escolhido e copia a ficha para o aluno
    int idInstrutor = ui->comboInstrutor->currentData().toInt();
    copia.setResponsavel(academia.buscarInstrutor(idInstrutor));
    aluno.getFicha() = copia;
    accept();
}
