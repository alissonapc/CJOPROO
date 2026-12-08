/**
 * @file mainwindow.cpp
 * @brief Implementação da janela principal.
 */
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "dialogaluno.h"
#include "dialoginstrutor.h"
#include "dialogficha.h"
#include <QHeaderView>
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <memory>

namespace {
// Formata valores em reais, ex.: R$ 1.152,00
QString moeda(double valor)
{
    return QLocale(QLocale::Portuguese, QLocale::Brazil).toCurrencyString(valor, "R$");
}

// Cria uma célula somente leitura, guardando opcionalmente o id do objeto
QTableWidgetItem *celula(const QString &texto, int id = -1)
{
    auto *item = new QTableWidgetItem(texto);
    if (id >= 0)
        item->setData(Qt::UserRole, id);
    return item;
}
} // namespace

MainWindow::MainWindow(const QString &arquivoDados, QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), arquivoDados(arquivoDados)
{
    ui->setupUi(this);
    ui->labelTitulo->setStyleSheet("font-size: 18px; font-weight: bold; padding: 4px;");

    configurarTabelas();

    // ---- Ligação dos sinais aos slots ----
    connect(ui->btnNovoAluno, &QPushButton::clicked, this, &MainWindow::novoAluno);
    connect(ui->btnEditarAluno, &QPushButton::clicked, this, &MainWindow::editarAluno);
    connect(ui->btnExcluirAluno, &QPushButton::clicked, this, &MainWindow::excluirAluno);
    connect(ui->btnFichaAluno, &QPushButton::clicked, this, &MainWindow::abrirFicha);
    connect(ui->tabelaAlunos, &QTableWidget::cellDoubleClicked, this, &MainWindow::editarAluno);
    connect(ui->editBuscaAluno, &QLineEdit::textChanged, this, &MainWindow::atualizarTabelaAlunos);

    connect(ui->btnNovoInstrutor, &QPushButton::clicked, this, &MainWindow::novoInstrutor);
    connect(ui->btnEditarInstrutor, &QPushButton::clicked, this, &MainWindow::editarInstrutor);
    connect(ui->btnExcluirInstrutor, &QPushButton::clicked, this, &MainWindow::excluirInstrutor);
    connect(ui->tabelaInstrutores, &QTableWidget::cellDoubleClicked, this, &MainWindow::editarInstrutor);
    connect(ui->editBuscaInstrutor, &QLineEdit::textChanged, this, &MainWindow::atualizarTabelaInstrutores);

    // Carrega os dados gravados (se o arquivo ainda não existir, começa vazio)
    academia.carregarJson(arquivoDados);
    atualizarTudo();
}

MainWindow::~MainWindow()
{
    delete ui;
}

Academia &MainWindow::getAcademia() { return academia; }

// Define colunas e comportamento das três tabelas
void MainWindow::configurarTabelas()
{
    auto preparar = [](QTableWidget *t, const QStringList &colunas) {
        t->setColumnCount(colunas.size());
        t->setHorizontalHeaderLabels(colunas);
        t->setSelectionBehavior(QAbstractItemView::SelectRows);
        t->setSelectionMode(QAbstractItemView::SingleSelection);
        t->setEditTriggers(QAbstractItemView::NoEditTriggers);
        t->setAlternatingRowColors(true);
        t->verticalHeader()->setVisible(false);
        t->horizontalHeader()->setStretchLastSection(true);
    };
    preparar(ui->tabelaAlunos, {"Nome", "CPF", "Telefone", "Matrícula", "Plano", "Valor", "Ficha"});
    preparar(ui->tabelaInstrutores, {"Nome", "CPF", "Telefone", "CREF", "Especialidade", "Alunos"});
    preparar(ui->tabelaPlanos, {"Plano", "Duração", "Desconto", "Valor total", "Valor por mês", "Alunos"});
    ui->tabelaAlunos->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->tabelaInstrutores->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui->tabelaPlanos->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tabelaPlanos->setSelectionMode(QAbstractItemView::NoSelection);
}

void MainWindow::atualizarTudo()
{
    atualizarTabelaAlunos();
    atualizarTabelaInstrutores();
    atualizarPlanos();
    atualizarStatus();
}

// ============================ ALUNOS ============================

void MainWindow::atualizarTabelaAlunos()
{
    // Mostra apenas os alunos que combinam com o texto da busca
    const QList<Aluno *> lista = academia.buscarAlunosPorNome(ui->editBuscaAluno->text());
    QTableWidget *t = ui->tabelaAlunos;
    t->setRowCount(lista.size());
    for (int linha = 0; linha < lista.size(); ++linha) {
        const Aluno *a = lista[linha];
        const Plano *p = a->getPlano();
        t->setItem(linha, 0, celula(a->getNome(), a->getId()));
        t->setItem(linha, 1, celula(a->getCpf()));
        t->setItem(linha, 2, celula(a->getTelefone()));
        t->setItem(linha, 3, celula(a->getDataMatricula().toString("dd/MM/yyyy")));
        t->setItem(linha, 4, celula(p ? p->getNome() : "-"));
        t->setItem(linha, 5, celula(p ? moeda(p->calcularValor()) : "-")); // polimorfismo
        int qtd = a->getFicha().quantidade();
        t->setItem(linha, 6, celula(qtd ? QString("%1 exercício(s)").arg(qtd) : "Sem ficha"));
    }
    t->resizeColumnsToContents();
    t->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
}

void MainWindow::novoAluno()
{
    DialogAluno dialogo(academia, nullptr, this);
    if (dialogo.exec() == QDialog::Accepted) {
        academia.cadastrarAluno(dialogo.getAluno());
        salvar();
        atualizarTudo();
        statusBar()->showMessage("Aluno cadastrado com sucesso.", 4000);
    }
}

void MainWindow::editarAluno()
{
    Aluno *aluno = academia.buscarAluno(idSelecionado(ui->tabelaAlunos));
    if (!aluno) {
        QMessageBox::information(this, "Editar aluno", "Selecione um aluno na tabela.");
        return;
    }
    DialogAluno dialogo(academia, aluno, this);
    if (dialogo.exec() == QDialog::Accepted) {
        salvar();
        atualizarTudo();
        statusBar()->showMessage("Dados do aluno atualizados.", 4000);
    }
}

void MainWindow::excluirAluno()
{
    Aluno *aluno = academia.buscarAluno(idSelecionado(ui->tabelaAlunos));
    if (!aluno) {
        QMessageBox::information(this, "Excluir aluno", "Selecione um aluno na tabela.");
        return;
    }
    if (confirmar("Excluir aluno", QString("Deseja excluir o aluno %1?").arg(aluno->getNome()))) {
        academia.removerAluno(aluno->getId());
        salvar();
        atualizarTudo();
    }
}

void MainWindow::abrirFicha()
{
    Aluno *aluno = academia.buscarAluno(idSelecionado(ui->tabelaAlunos));
    if (!aluno) {
        QMessageBox::information(this, "Ficha de treino", "Selecione um aluno na tabela.");
        return;
    }
    DialogFicha dialogo(academia, *aluno, this);
    if (dialogo.exec() == QDialog::Accepted) {
        salvar();
        atualizarTudo();
        statusBar()->showMessage("Ficha de treino salva.", 4000);
    }
}

// ========================== INSTRUTORES ==========================

void MainWindow::atualizarTabelaInstrutores()
{
    const QList<Instrutor *> lista = academia.buscarInstrutoresPorNome(ui->editBuscaInstrutor->text());
    QTableWidget *t = ui->tabelaInstrutores;
    t->setRowCount(lista.size());
    for (int linha = 0; linha < lista.size(); ++linha) {
        const Instrutor *i = lista[linha];
        // Conta quantos alunos têm este instrutor como responsável da ficha
        int alunos = 0;
        for (const Aluno *a : academia.getAlunos())
            if (a->getFicha().getResponsavel() == i)
                ++alunos;
        t->setItem(linha, 0, celula(i->getNome(), i->getId()));
        t->setItem(linha, 1, celula(i->getCpf()));
        t->setItem(linha, 2, celula(i->getTelefone()));
        t->setItem(linha, 3, celula(i->getCref()));
        t->setItem(linha, 4, celula(i->getEspecialidade()));
        t->setItem(linha, 5, celula(QString::number(alunos)));
    }
    t->resizeColumnsToContents();
    t->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
}

void MainWindow::novoInstrutor()
{
    DialogInstrutor dialogo(academia, nullptr, this);
    if (dialogo.exec() == QDialog::Accepted) {
        academia.cadastrarInstrutor(dialogo.getInstrutor());
        salvar();
        atualizarTudo();
        statusBar()->showMessage("Instrutor cadastrado com sucesso.", 4000);
    }
}

void MainWindow::editarInstrutor()
{
    Instrutor *instrutor = academia.buscarInstrutor(idSelecionado(ui->tabelaInstrutores));
    if (!instrutor) {
        QMessageBox::information(this, "Editar instrutor", "Selecione um instrutor na tabela.");
        return;
    }
    DialogInstrutor dialogo(academia, instrutor, this);
    if (dialogo.exec() == QDialog::Accepted) {
        salvar();
        atualizarTudo();
    }
}

void MainWindow::excluirInstrutor()
{
    Instrutor *instrutor = academia.buscarInstrutor(idSelecionado(ui->tabelaInstrutores));
    if (!instrutor) {
        QMessageBox::information(this, "Excluir instrutor", "Selecione um instrutor na tabela.");
        return;
    }
    if (confirmar("Excluir instrutor",
                  QString("Deseja excluir o instrutor %1?\nAs fichas ligadas a ele ficarão sem responsável.")
                      .arg(instrutor->getNome()))) {
        academia.removerInstrutor(instrutor->getId());
        salvar();
        atualizarTudo();
    }
}

// ============================ PLANOS ============================

void MainWindow::atualizarPlanos()
{
    ui->labelPlanosInfo->setText(
        QString("Valor da mensalidade de referência: <b>%1</b>. O plano trimestral tem 10% de "
                "desconto e o anual tem 20%. Os valores abaixo são calculados pelas próprias "
                "classes de plano (polimorfismo).").arg(moeda(VALOR_BASE_PADRAO)));

    const QStringList tipos = Plano::tiposDisponiveis();
    const QStringList descontos = {"Sem desconto", "10%", "20%"};
    QTableWidget *t = ui->tabelaPlanos;
    t->setRowCount(tipos.size());
    for (int linha = 0; linha < tipos.size(); ++linha) {
        std::unique_ptr<Plano> p(Plano::criar(tipos[linha]));
        int qtd = 0;
        for (const Aluno *a : academia.getAlunos())
            if (a->getPlano() && a->getPlano()->getNome() == p->getNome())
                ++qtd;
        t->setItem(linha, 0, celula(p->getNome()));
        t->setItem(linha, 1, celula(QString("%1 %2").arg(p->getMeses()).arg(p->getMeses() > 1 ? "meses" : "mês")));
        t->setItem(linha, 2, celula(descontos.value(linha)));
        t->setItem(linha, 3, celula(moeda(p->calcularValor())));
        t->setItem(linha, 4, celula(moeda(p->valorPorMes())));
        t->setItem(linha, 5, celula(QString::number(qtd)));
    }
    ui->labelFaturamento->setText(QString("<b>Faturamento mensal estimado:</b> %1")
                                      .arg(moeda(academia.faturamentoMensalEstimado())));
}

// ============================ AUXILIARES ============================

void MainWindow::atualizarStatus()
{
    statusBar()->showMessage(QString("%1 aluno(s) e %2 instrutor(es) cadastrados")
                                 .arg(academia.getAlunos().size())
                                 .arg(academia.getInstrutores().size()));
}

void MainWindow::salvar()
{
    if (!academia.salvarJson(arquivoDados))
        QMessageBox::critical(this, "Erro", "Não foi possível salvar os dados em:\n" + arquivoDados);
}

// Lê o id guardado na primeira coluna da linha selecionada
int MainWindow::idSelecionado(QTableWidget *tabela) const
{
    int linha = tabela->currentRow();
    if (linha < 0 || !tabela->item(linha, 0))
        return -1;
    return tabela->item(linha, 0)->data(Qt::UserRole).toInt();
}

// Caixa de confirmação com botões em português
bool MainWindow::confirmar(const QString &titulo, const QString &texto)
{
    QMessageBox caixa(QMessageBox::Question, titulo, texto, QMessageBox::Yes | QMessageBox::No, this);
    caixa.button(QMessageBox::Yes)->setText("Sim");
    caixa.button(QMessageBox::No)->setText("Não");
    caixa.setDefaultButton(QMessageBox::No);
    return caixa.exec() == QMessageBox::Yes;
}
