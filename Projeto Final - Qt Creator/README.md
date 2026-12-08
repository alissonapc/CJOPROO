# CJOPROO – Sistema de Gestão de Academia

Projeto final da disciplina de **Programação Orientada a Objetos** do curso de Tecnologia em Análise e Desenvolvimento de Sistemas do **IFSP – Campus Campos do Jordão**.

**Autor:** Alisson Paulo Costa de Oliveira (CJ3034372)

O sistema é uma aplicação desktop em **C++ com Qt 6 (Qt Widgets)**. Ele permite cadastrar alunos e instrutores, escolher planos de pagamento com cálculo automático do valor e montar fichas de treino. Os dados ficam gravados em JSON.

## Funcionalidades

- Cadastro, edição, exclusão e busca de **alunos** e **instrutores**
- Planos **Mensal**, **Trimestral** (10% de desconto) e **Anual** (20% de desconto)
- **Ficha de treino** com instrutor responsável e exercícios (séries e repetições)
- Validação de campos obrigatórios e de CPF repetido
- Resumo dos planos com o faturamento mensal estimado
- Gravação automática em `academia.json`

## Conceitos de POO aplicados

| Conceito | Onde aparece |
|---|---|
| Abstração | Classes abstratas `Pessoa` e `Plano` (métodos virtuais puros) |
| Herança | `Aluno` e `Instrutor` herdam de `Pessoa`; os três planos herdam de `Plano` |
| Polimorfismo | `calcularValor()`, `getNome()`, `getMeses()`, `exibirInfo()` e `toJson()` |
| Encapsulamento | Atributos privados/protegidos, acessados por getters e setters |
| Composição | `Aluno` → `FichaTreino` → `Exercicio` |
| Agregação | `Academia` gerencia as listas de alunos e instrutores |

## Estrutura

```
CJOPROO/
├── GestaoAcademia.pro          arquivo de projeto (qmake)
├── main.cpp
├── recursos.qrc                ícone do sistema
├── modelos/                    classes de domínio (sem dependência da interface)
│   ├── pessoa.h/.cpp
│   ├── aluno.h/.cpp
│   ├── instrutor.h/.cpp
│   ├── plano.h/.cpp
│   ├── exercicio.h/.cpp
│   ├── fichatreino.h/.cpp
│   └── academia.h/.cpp
├── telas/                      janelas (.ui feitas no Qt Designer + código)
│   ├── mainwindow.*
│   ├── dialogaluno.*
│   ├── dialoginstrutor.*
│   └── dialogficha.*
├── assets/icone.png
├── dados/academia.json         dados de exemplo
└── Projeto Final - Qt Creator.pdf
```

## Como executar

1. Instale o **Qt 6** com o **Qt Creator** e o kit **MinGW 64-bit** (https://www.qt.io/download).
2. No Qt Creator, abra o arquivo `GestaoAcademia.pro`, escolha o kit e clique em **Configure Project**.
3. Clique em **Executar** (Ctrl+R).

O programa grava os dados em `academia.json`, na mesma pasta do executável. Para começar com os dados de exemplo, copie `dados/academia.json` para essa pasta (normalmente a pasta `build-...` que o Qt Creator cria).
