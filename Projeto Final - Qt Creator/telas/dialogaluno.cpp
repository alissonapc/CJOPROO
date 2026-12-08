/**
 * @file dialogaluno.cpp
 * @brief Implementação do formulário de aluno.
 */
#include "dialogaluno.h"
#include "ui_dialogaluno.h"
#include <QLocale>
#include <QMessageBox>
#include <QPushButton>
#include <memory>

DialogAluno::DialogAluno(Academia &academia, Aluno *aluno, QWidget *parent)
    : QDialog(parent), ui(new Ui::DialogAluno), academia(academia), aluno(aluno)
{
    ui->setupUi(this);
    ui->botoes->button(QDialogButtonBox::Save)->setText("Salvar");
    ui->botoes->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    ui->labelObrigatorio->setStyleSheet("color: gray;");
    ui->labelValor->setStyleSheet("font-weight: bold; color: #1b5e20;");

    // Preenche a lista de planos e a data de hoje
    ui->comboPlano->addItems(Plano::tiposDisponiveis());
    ui->editData->setDate(QDate::currentDate());

    // Se for edição, carrega os dados atuais nos campos
    if (aluno) {
        setWindowTitle("Editar aluno");
        ui->editNome->setText(aluno->getNome());
        ui->editCpf->setText(aluno->getCpf());
        ui->editTelefone->setText(aluno->getTelefone());
        ui->editData->setDate(aluno->getDataMatricula());
        if (aluno->getPlano())
            ui->comboPlano->setCurrentText(aluno->getPlano()->getNome());
    }

    // Sinais e slots: mudar o plano recalcula o valor; Salvar valida
    connect(ui->comboPlano, &QComboBox::currentTextChanged, this, &DialogAluno::atualizarValor);
    connect(ui->botoes, &QDialogButtonBox::accepted, this, &DialogAluno::salvar);
    connect(ui->botoes, &QDialogButtonBox::rejected, this, &QDialog::reject);

    atualizarValor();
}

DialogAluno::~DialogAluno()
{
    delete ui;
}

Aluno *DialogAluno::getAluno() const
{
    return aluno;
}

void DialogAluno::atualizarValor()
{
    // Cria um plano temporário só para calcular o valor (polimorfismo)
    std::unique_ptr<Plano> plano(Plano::criar(ui->comboPlano->currentText()));
    QLocale br(QLocale::Portuguese, QLocale::Brazil);
    QString texto = br.toCurrencyString(plano->calcularValor(), "R$");
    if (plano->getMeses() > 1)
        texto += QString("  (equivale a %1 por mês)")
                     .arg(br.toCurrencyString(plano->valorPorMes(), "R$"));
    ui->labelValor->setText(texto);
}

void DialogAluno::salvar()
{
    const QString nome = ui->editNome->text().trimmed();
    const QString cpf = ui->editCpf->text();
    const QString telefone = Pessoa::telefoneCompleto(ui->editTelefone->text()) ? ui->editTelefone->text() : "";

    // ---- Validação dos campos obrigatórios ----
    QStringList erros;
    if (nome.isEmpty())
        erros << "Informe o nome do aluno.";
    if (!Pessoa::cpfCompleto(cpf))
        erros << "Informe um CPF completo.";
    else if (academia.cpfEmUso(cpf, aluno ? aluno->getId() : -1))
        erros << "Este CPF já está cadastrado.";

    if (!erros.isEmpty()) {
        QMessageBox::warning(this, "Campos inválidos", erros.join("\n"));
        return; // não fecha o formulário
    }

    Plano *plano = Plano::criar(ui->comboPlano->currentText());

    if (aluno) {
        // Edição: altera o objeto existente
        aluno->setNome(nome);
        aluno->setCpf(cpf);
        aluno->setTelefone(telefone);
        aluno->setDataMatricula(ui->editData->date());
        aluno->setPlano(plano);
    } else {
        // Novo cadastro: cria o objeto com um id gerado pela academia
        aluno = new Aluno(academia.gerarId(), nome, cpf, telefone, ui->editData->date(), plano);
    }
    accept();
}
