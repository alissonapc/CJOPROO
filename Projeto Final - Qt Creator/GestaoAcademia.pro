# Projeto Final - Programação Orientada a Objetos (CJOPROO)
# Sistema de Gestão de Academia - C++ / Qt Widgets

QT       += core gui widgets
CONFIG   += c++17
TARGET    = GestaoAcademia
TEMPLATE  = app

SOURCES += \
    main.cpp \
    modelos/pessoa.cpp \
    modelos/aluno.cpp \
    modelos/instrutor.cpp \
    modelos/plano.cpp \
    modelos/exercicio.cpp \
    modelos/fichatreino.cpp \
    modelos/academia.cpp \
    telas/mainwindow.cpp \
    telas/dialogaluno.cpp \
    telas/dialoginstrutor.cpp \
    telas/dialogficha.cpp

HEADERS += \
    modelos/pessoa.h \
    modelos/aluno.h \
    modelos/instrutor.h \
    modelos/plano.h \
    modelos/exercicio.h \
    modelos/fichatreino.h \
    modelos/academia.h \
    telas/mainwindow.h \
    telas/dialogaluno.h \
    telas/dialoginstrutor.h \
    telas/dialogficha.h

FORMS += \
    telas/mainwindow.ui \
    telas/dialogaluno.ui \
    telas/dialoginstrutor.ui \
    telas/dialogficha.ui

RESOURCES += recursos.qrc
