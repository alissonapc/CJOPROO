/**
 * @file dialoginstrutor.cpp
 * @brief Implementação do formulário de instrutor.
 */
#include "dialoginstrutor.h"
#include "ui_dialoginstrutor.h"
#include <QMessageBox>
#include <QPushButton>

DialogInstrutor::DialogInstrutor(Academia &academia, Instrutor *instrutor, QWidget *parent)
    : QDialog(parent), ui(new Ui::DialogInstrutor), academia(academia), instrutor(instrutor)
{
    ui->setupUi(this);
    ui->botoes->button(QDialogButtonBox::Save)->setText("Salvar");
    ui->botoes->button(QDialogButtonBox::Cancel)->setText("Cancelar");
    ui->labelObrigatorio->setStyleSheet("color: gray;");

    // Sugestões de especialidade (o campo também aceita texto livre)
    ui->comboEspecialidade->addItems({"Musculação", "Funcional", "Pilates", "Crossfit",
                                      "Spinning", "Alongamento"});

    if (instrutor) {
        setWindowTitle("Editar instrutor");
        ui->editNome->setText(instrutor->getNome());
        ui->editCpf->setText(instrutor->getCpf());
        ui->editTelefone->setText(instrutor->getTelefone());
        ui->editCref->setText(instrutor->getCref());
        ui->comboEspecialidade->setCurrentText(instrutor->getEspecialidade());
    }

    connect(ui->botoes, &QDialogButtonBox::accepted, this, &DialogInstrutor::salvar);
    connect(ui->botoes, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

DialogInstrutor::~DialogInstrutor()
{
    delete ui;
}

Instrutor *DialogInstrutor::getInstrutor() const
{
    return instrutor;
}

void DialogInstrutor::salvar()
{
    const QString nome = ui->editNome->text().trimmed();
    const QString cpf = ui->editCpf->text();
    const QString telefone = Pessoa::telefoneCompleto(ui->editTelefone->text()) ? ui->editTelefone->text() : "";
    const QString cref = ui->editCref->text().trimmed();
    const QString especialidade = ui->comboEspecialidade->currentText().trimmed();

    // ---- Validação ----
    QStringList erros;
    if (nome.isEmpty())
        erros << "Informe o nome do instrutor.";
    if (!Pessoa::cpfCompleto(cpf))
        erros << "Informe um CPF completo.";
    else if (academia.cpfEmUso(cpf, instrutor ? instrutor->getId() : -1))
        erros << "Este CPF já está cadastrado.";
    if (cref.isEmpty())
        erros << "Informe o registro no CREF.";

    if (!erros.isEmpty()) {
        QMessageBox::warning(this, "Campos inválidos", erros.join("\n"));
        return;
    }

    if (instrutor) {
        instrutor->setNome(nome);
        instrutor->setCpf(cpf);
        instrutor->setTelefone(telefone);
        instrutor->setCref(cref);
        instrutor->setEspecialidade(especialidade);
    } else {
        instrutor = new Instrutor(academia.gerarId(), nome, cpf, telefone, cref, especialidade);
    }
    accept();
}
