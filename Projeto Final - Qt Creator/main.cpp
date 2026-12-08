/**
 * @file main.cpp
 * @brief Ponto de entrada do Sistema de Gestão de Academia.
 *
 * Projeto Final - Programação Orientada a Objetos (CJOPROO)
 * Autor: Alisson Paulo Costa de Oliveira - IFSP Campus Campos do Jordão
 */
#include <QApplication>
#include <QDir>
#include <QIcon>
#include <QLocale>
#include "telas/mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("Gestão de Academia");
    QApplication::setWindowIcon(QIcon(":/assets/icone.png"));
    QLocale::setDefault(QLocale(QLocale::Portuguese, QLocale::Brazil));

    // Os dados ficam no arquivo academia.json, na mesma pasta do executável
    const QString arquivo = QDir(QCoreApplication::applicationDirPath()).filePath("academia.json");

    MainWindow janela(arquivo);
    janela.show();
    return app.exec();
}
