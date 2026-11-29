# Sistema de Caixa Eletrônico (C++17)

Simulação de um sistema bancário de terminal desenvolvido em C++ para a disciplina de Linguagem de Programação I (Avaliação III), aplicando conceitos de Programação Orientada a Objetos (POO), gerenciamento seguro de memória e validação de entradas.

## Funcionalidades

* **Cadastro de Contas:** Criação de **Conta Corrente** (com limite de cheque especial) e **Conta Poupança** (com taxa de juros), impedindo números de conta duplicados.
* **Depósitos e Saques:** Operações financeiras respeitando regras específicas de cada tipo de conta (uso de cheque especial na corrente e trava de saldo na poupança).
* **Rendimento de Poupança:** Cálculo e aplicação de juros sobre o saldo atual exclusivo para contas poupança.
* **Consultas e Listagem:** Exibição detalhada dos dados da conta, limite disponível e listagem geral das contas cadastradas.
* **Histórico de Transações:** Registro cronológico de todas as operações realizadas e tentativas recusadas por conta.
* **Precisão e Validação:** Normalização de centavos para evitar imprecisões de ponto flutuante (IEEE-754) e tratamento de entradas inválidas no terminal (aceitando `,` ou `.` nos valores monetários).

## Estrutura do Projeto

* `Gabriel_levi_AVIII_LP1.cpp` — Código-fonte completo contendo as classes (`Conta`, `ContaCorrente`, `ContaPoupanca`), funções auxiliares de entrada/validação e o menu interativo.

## Pré-requisitos

* Compilador C++ com suporte ao padrão **C++17** ou superior (ex.: `g++`, `clang++` ou MSVC).

## Como Compilar e Executar

1. Clone o repositório e acesse a pasta do projeto:
   ```bash
   git clone <url-do-seu-repositorio>
   cd <nome-da-pasta>
   ```

2. Compile o arquivo exigindo o padrão C++17:
   ```bash
   g++ -std=c++17 -Wall -Wextra Gabriel_levi_AVIII_LP1.cpp -o caixa_eletronico
   ```

3. Execute o programa:
   * **Linux / macOS:**
     ```bash
     ./caixa_eletronico
     ```
   * **Windows (CMD / PowerShell):**
     ```powershell
     caixa_eletronico.exe
     ```

## Conceitos Aplicados

* **Abstração e Encapsulamento:** Classe base abstrata `Conta` protegendo atributos sensíveis como saldo e histórico.
* **Herança e Polimorfismo:** Especialização em `ContaCorrente` e `ContaPoupanca` com sobrescrita (`override`) dos métodos `sacar()` e `exibirDados()`, além de uso de `dynamic_cast` para operações exclusivas da poupança.
* **Gerenciamento de Memória:** Uso de ponteiros inteligentes (`std::unique_ptr`) em `std::vector` para evitar vazamentos de memória.
