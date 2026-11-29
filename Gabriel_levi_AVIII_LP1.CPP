#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <iomanip>
#include <sstream>
#include <limits>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <stdexcept>

using namespace std;

const double VALOR_MAXIMO = 1000000000000.0; 

double normalizarCentavos(double valor)
{
    if (!isfinite(valor))
    {
        return valor;
    }

    double resultado = round(valor * 100.0) / 100.0;

    if (resultado == 0.0)
    {
        return 0.0;
    }

    return resultado;
}

string formatarNumero(double valor)
{
    ostringstream saida;
    saida << fixed << setprecision(2) << valor;
    return saida.str();
}

string formatarValor(double valor)
{
    return "R$ " + formatarNumero(valor);
}

bool formatoDecimalValido(const string& entrada)
{
    if (entrada.empty())
    {
        return false;
    }

    size_t i = 0;
    if (entrada[i] == '+' || entrada[i] == '-')
    {
        i++;
    }

    if (i == entrada.size())
    {
        return false;
    }

    size_t digitosAntes = 0;
    while (i < entrada.size() && isdigit(static_cast<unsigned char>(entrada[i])))
    {
        digitosAntes++;
        i++;
    }

    if (digitosAntes == 0)
    {
        return false;
    }

    if (i == entrada.size())
    {
        return true;
    }

    if (entrada[i] != '.' && entrada[i] != ',')
    {
        return false;
    }

    i++;
    size_t digitosDepois = 0;

    while (i < entrada.size() && isdigit(static_cast<unsigned char>(entrada[i])))
    {
        digitosDepois++;
        i++;
    }

    return i == entrada.size() && digitosDepois >= 1 && digitosDepois <= 2;
}

string removerEspacos(const string& texto)
{
    size_t inicio = texto.find_first_not_of(" \t\n\r");
    if (inicio == string::npos)
    {
        return "";
    }

    size_t fim = texto.find_last_not_of(" \t\n\r");
    return texto.substr(inicio, fim - inicio + 1);
}

bool lerTexto(const string& mensagem, string& valor)
{
    while (true)
    {
        cout << mensagem;

        if (!getline(cin, valor))
        {
            return false;
        }

        valor = removerEspacos(valor);

        if (!valor.empty())
        {
            return true;
        }

        cout << "Entrada invalida. O campo nao pode ficar vazio.\n";
    }
}

bool lerInteiro(const string& mensagem, int minimo, int maximo, int& valor)
{
    while (true)
    {
        string entrada;
        cout << mensagem;

        if (!getline(cin, entrada))
        {
            return false;
        }

        entrada = removerEspacos(entrada);

        try
        {
            size_t posicao = 0;
            int numero = stoi(entrada, &posicao);

            if (posicao != entrada.size())
            {
                throw invalid_argument("caracteres extras");
            }

            if (numero < minimo || numero > maximo)
            {
                cout << "Opcao invalida. Digite um numero entre "
                     << minimo << " e " << maximo << ".\n";
                continue;
            }

            valor = numero;
            return true;
        }
        catch (const out_of_range&)
        {
            cout << "Opcao invalida. Digite um numero entre "
                 << minimo << " e " << maximo << ".\n";
        }
        catch (const invalid_argument&)
        {
            cout << "Entrada invalida. Digite apenas um numero inteiro (0-7).\n";
        }
    }
}

bool lerDouble(const string& mensagem, double minimo, double maximo, double& valor)
{
    while (true)
    {
        string entrada;
        cout << mensagem;

        if (!getline(cin, entrada))
        {
            return false;
        }

        entrada = removerEspacos(entrada);

        if (!formatoDecimalValido(entrada))
        {
            cout << "Entrada invalida. Digite um numero com ate duas casas decimais.\n";
            continue;
        }

        replace(entrada.begin(), entrada.end(), ',', '.');

        try
        {
            size_t posicao = 0;
            double numero = stod(entrada, &posicao);

            if (posicao != entrada.size() || !isfinite(numero))
            {
                cout << "Entrada invalida. Digite um valor numerico.\n";
                continue;
            }

            if (numero == 0.0)
            {
                numero = 0.0;
            }

            if (numero < minimo || numero > maximo)
            {
                cout << "Valor fora do limite permitido. Digite um valor entre "
                     << formatarNumero(minimo) << " e "
                     << formatarNumero(maximo) << ".\n";
                continue;
            }

            valor = normalizarCentavos(numero);
            return true;
        }
        catch (const exception&)
        {
            cout << "Entrada invalida. Digite um valor numerico.\n";
        }
    }
}

class Conta
{
private:
    string numero;
    string titular;
    double saldo;
    vector<string> historico;

    friend bool aplicarJurosPoupanca(vector<unique_ptr<Conta>>& contas);

protected:
    void registrarTransacao(const string& descricao)
    {
        historico.push_back(descricao);
    }

    double obterSaldoInterno() const
    {
        return saldo;
    }

    void definirSaldo(double novoSaldo)
    {
        saldo = normalizarCentavos(novoSaldo);
    }

public:
    Conta(const string& numero, const string& titular, double saldoInicial)
        : numero(numero), titular(titular), saldo(normalizarCentavos(saldoInicial))
    {
        registrarTransacao("Conta criada com saldo inicial de " + formatarValor(saldo) + ".");
    }

    virtual ~Conta() {}

    string consultarNumero() const
    {
        return numero;
    }

    string consultarTitular() const
    {
        return titular;
    }

    void depositar(double valor)
    {
        valor = normalizarCentavos(valor);

        if (!isfinite(valor) || valor <= 0)
        {
            registrarTransacao("Deposito recusado: valor invalido.");
            cout << "Deposito nao realizado. O valor deve ser maior que zero.\n";
            return;
        }

        double novoSaldo = normalizarCentavos(saldo + valor);

        if (!isfinite(novoSaldo) || novoSaldo > VALOR_MAXIMO)
        {
            registrarTransacao("Deposito recusado: limite maximo de saldo seria ultrapassado.");
            cout << "Deposito nao realizado. O saldo ultrapassaria o limite do sistema.\n";
            return;
        }

        definirSaldo(novoSaldo);
        registrarTransacao("Deposito de " + formatarValor(valor) +
                            ". Saldo atual: " + formatarValor(saldo) + ".");
        cout << "Deposito realizado com sucesso!\n";
    }

    double consultarSaldo()
    {
        registrarTransacao("Consulta de saldo. Saldo atual: " + formatarValor(saldo) + ".");
        return saldo;
    }

    virtual bool sacar(double valor) = 0;
    virtual void exibirDados() const = 0;

    void exibirHistorico() const
    {
        cout << "\nHistorico da conta " << numero << " - " << titular << "\n";
        cout << "------------------------------------------------------------\n";

        if (historico.empty())
        {
            cout << "Nenhuma transacao registrada.\n";
            return;
        }

        for (size_t i = 0; i < historico.size(); i++)
        {
            cout << i + 1 << ". " << historico[i] << "\n";
        }
    }
};

class ContaCorrente : public Conta
{
private:
    double limiteChequeEspecial;

public:
    ContaCorrente(const string& numero, const string& titular,
                  double saldoInicial, double limiteChequeEspecial)
        : Conta(numero, titular, saldoInicial),
          limiteChequeEspecial(normalizarCentavos(limiteChequeEspecial))
    {
        registrarTransacao("Limite de cheque especial definido em " +
                           formatarValor(limiteChequeEspecial) + ".");
    }

    bool sacar(double valor) override
    {
        valor = normalizarCentavos(valor);

        if (!isfinite(valor) || valor <= 0)
        {
            registrarTransacao("Saque recusado: valor invalido.");
            cout << "Saque nao realizado. O valor deve ser maior que zero.\n";
            return false;
        }

        double saldoAtual = obterSaldoInterno();
        double valorDisponivel = saldoAtual + limiteChequeEspecial;

        // A pequena tolerancia neutraliza residuos de representacao IEEE-754.
        if (valor > valorDisponivel + 1e-9)
        {
            registrarTransacao("Saque de " + formatarValor(valor) +
                               " recusado: saldo e limite insuficientes.");
            cout << "Saque nao realizado. Saldo e limite de cheque especial insuficientes.\n";
            return false;
        }

        definirSaldo(saldoAtual - valor);
        registrarTransacao("Saque de " + formatarValor(valor) +
                           " realizado. Saldo atual: " +
                           formatarValor(obterSaldoInterno()) + ".");
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void exibirDados() const override
    {
        double saldoAtual = obterSaldoInterno();
        double limiteDisponivel = limiteChequeEspecial;

        if (saldoAtual < 0)
        {
            limiteDisponivel += saldoAtual;
        }

        cout << "\n========== CONTA CORRENTE ==========\n";
        cout << "Numero: " << consultarNumero() << "\n";
        cout << "Titular: " << consultarTitular() << "\n";
        cout << "Saldo: " << formatarValor(saldoAtual) << "\n";
        cout << "Limite do cheque especial: " << formatarValor(limiteChequeEspecial) << "\n";
        cout << "Limite disponivel: " << formatarValor(max(0.0, limiteDisponivel)) << "\n";
        cout << "====================================\n";
    }
};

class ContaPoupanca : public Conta
{
private:
    double taxaJuros;

public:
    ContaPoupanca(const string& numero, const string& titular,
                  double saldoInicial, double taxaJuros)
        : Conta(numero, titular, saldoInicial), taxaJuros(normalizarCentavos(taxaJuros))
    {
        registrarTransacao("Taxa de juros definida em " +
                           formatarNumero(taxaJuros) + "%.");
    }

    bool sacar(double valor) override
    {
        valor = normalizarCentavos(valor);

        if (!isfinite(valor) || valor <= 0)
        {
            registrarTransacao("Saque recusado: valor invalido.");
            cout << "Saque nao realizado. O valor deve ser maior que zero.\n";
            return false;
        }

        double saldoAtual = obterSaldoInterno();

        if (valor > saldoAtual + 1e-9)
        {
            registrarTransacao("Saque de " + formatarValor(valor) +
                               " recusado: saldo insuficiente.");
            cout << "Saque nao realizado. A poupanca permite sacar apenas o saldo disponivel.\n";
            return false;
        }

        definirSaldo(saldoAtual - valor);
        registrarTransacao("Saque de " + formatarValor(valor) +
                           " realizado. Saldo atual: " +
                           formatarValor(obterSaldoInterno()) + ".");
        cout << "Saque realizado com sucesso!\n";
        return true;
    }

    void aplicarJuros()
    {
        double saldoAtual = obterSaldoInterno();

        if (saldoAtual <= 0.0)
        {
            registrarTransacao("Aplicacao de juros recusada: saldo deve ser maior que zero.");
            cout << "Juros nao aplicados. O saldo precisa ser maior que zero.\n";
            return;
        }

        double rendimentoBruto = saldoAtual * (taxaJuros / 100.0);
        if (!isfinite(rendimentoBruto))
        {
            registrarTransacao("Aplicacao de juros recusada: rendimento invalido.");
            cout << "Juros nao aplicados. O rendimento calculado e invalido.\n";
            return;
        }

        double rendimento = normalizarCentavos(rendimentoBruto);

        if (rendimento < 0.01)
        {
            registrarTransacao("Aplicacao de juros recusada: rendimento inferior a R$ 0.01.");
            cout << "Juros nao aplicados. O rendimento minimo deve ser R$ 0.01.\n";
            return;
        }

        double novoSaldo = normalizarCentavos(saldoAtual + rendimento);
        if (!isfinite(novoSaldo) || novoSaldo > VALOR_MAXIMO)
        {
            registrarTransacao("Aplicacao de juros recusada: limite maximo de saldo seria ultrapassado.");
            cout << "Juros nao aplicados. O saldo ultrapassaria o limite do sistema.\n";
            return;
        }

        definirSaldo(novoSaldo);

        registrarTransacao("Juros aplicados (" + formatarNumero(taxaJuros) + "%). Rendimento: " + formatarValor(rendimento) + ". Saldo atual: " + formatarValor(obterSaldoInterno()) + ".");

        cout << "Juros aplicados com sucesso! Rendimento: "
             << formatarValor(rendimento) << "\n";
    }

    void exibirDados() const override
    {
        cout << "\n========== CONTA POUPANCA =========\n";
        cout << "Numero: " << consultarNumero() << "\n";
        cout << "Titular: " << consultarTitular() << "\n";
        cout << "Saldo: " << formatarValor(obterSaldoInterno()) << "\n";
        cout << "Taxa de juros: " << formatarNumero(taxaJuros) << "%\n";
        cout << "====================================\n";
    }
};

bool verificarContasCadastradas(const vector<unique_ptr<Conta>>& contas)
{
    if (contas.empty())
    {
        cout << "\nNenhuma conta cadastrada.\n";
        return false;
    }

    return true;
}

int buscarConta(const vector<unique_ptr<Conta>>& contas, const string& numero)
{
    for (size_t i = 0; i < contas.size(); i++)
    {
        if (contas[i]->consultarNumero() == numero)
        {
            return static_cast<int>(i);
        }
    }

    return -1;
}

bool solicitarConta(const vector<unique_ptr<Conta>>& contas, int& indice)
{
    string numero;

    if (!lerTexto("Digite o numero da conta: ", numero))
    {
        return false;
    }

    indice = buscarConta(contas, numero);

    if (indice == -1)
    {
        cout << "Conta nao encontrada.\n";
    }

    return true;
}

bool cadastrarConta(vector<unique_ptr<Conta>>& contas)
{
    int tipo;
    string numero;
    string titular;
    double saldoInicial;

    cout << "\n========== CADASTRAR CONTA =========\n";
    cout << "1 - Conta Corrente\n";
    cout << "2 - Conta Poupanca\n";

    if (!lerInteiro("Escolha o tipo de conta: ", 1, 2, tipo))
    {
        return false;
    }

    while (true)
    {
        cout << "Numero da conta (ou CANCELAR para desistir): ";

        if (!getline(cin, numero))
        {
            return false;
        }

        numero = removerEspacos(numero);

        if (numero == "CANCELAR" || numero == "cancelar" || numero == "Cancelar")
        {
            cout << "Cadastro cancelado.\n";
            return true;
        }

        if (numero.empty())
        {
            cout << "Entrada invalida. O numero da conta nao pode ficar vazio.\n";
            continue;
        }

        if (buscarConta(contas, numero) != -1)
        {
            cout << "Ja existe uma conta cadastrada com esse numero. Informe outro numero ou digite CANCELAR.\n";
            continue;
        }

        break;
    }

    if (!lerTexto("Nome do titular: ", titular))
    {
        return false;
    }

    if (!lerDouble("Saldo inicial (R$): ", 0.0, VALOR_MAXIMO, saldoInicial))
    {
        return false;
    }

    if (tipo == 1)
    {
        double limite;

        if (!lerDouble("Limite do cheque especial (R$): ", 0.0, VALOR_MAXIMO, limite))
        {
            return false;
        }

        contas.push_back(make_unique<ContaCorrente>(numero, titular, saldoInicial, limite));
        cout << "Conta Corrente cadastrada com sucesso!\n";
    }
    else
    {
        double taxa;

        if (!lerDouble("Taxa de juros (%): ", 0.0, 100.0, taxa))
        {
            return false;
        }

        contas.push_back(make_unique<ContaPoupanca>(numero, titular, saldoInicial, taxa));
        cout << "Conta Poupanca cadastrada com sucesso!\n";
    }

    return true;
}

bool realizarDeposito(vector<unique_ptr<Conta>>& contas)
{
    if (!verificarContasCadastradas(contas))
    {
        return true;
    }

    int indice;
    double valor;

    if (!solicitarConta(contas, indice))
    {
        return false;
    }

    if (indice == -1)
    {
        return true;
    }

    if (!lerDouble("Valor do deposito (R$): ", 0.01, VALOR_MAXIMO, valor))
    {
        return false;
    }

    contas[indice]->depositar(valor);
    return true;
}

bool realizarSaque(vector<unique_ptr<Conta>>& contas)
{
    if (!verificarContasCadastradas(contas))
    {
        return true;
    }

    int indice;
    double valor;

    if (!solicitarConta(contas, indice))
    {
        return false;
    }

    if (indice == -1)
    {
        return true;
    }

    if (!lerDouble("Valor do saque (R$): ", 0.01, VALOR_MAXIMO, valor))
    {
        return false;
    }

    contas[indice]->sacar(valor);
    return true;
}

bool consultarConta(vector<unique_ptr<Conta>>& contas)
{
    if (!verificarContasCadastradas(contas))
    {
        return true;
    }

    int indice;

    if (!solicitarConta(contas, indice))
    {
        return false;
    }

    if (indice == -1)
    {
        return true;
    }

    cout << "Saldo atual: " << formatarValor(contas[indice]->consultarSaldo()) << "\n";
    contas[indice]->exibirDados();
    return true;
}

bool aplicarJurosPoupanca(vector<unique_ptr<Conta>>& contas)
{
    if (!verificarContasCadastradas(contas))
    {
        return true;
    }

    int indice;

    if (!solicitarConta(contas, indice))
    {
        return false;
    }

    if (indice == -1)
    {
        return true;
    }

    ContaPoupanca* poupanca = dynamic_cast<ContaPoupanca*>(contas[indice].get());

    if (poupanca == nullptr)
    {
        contas[indice]->registrarTransacao(
            "Aplicacao de juros recusada: operacao exclusiva de ContaPoupanca.");
        cout << "Esta operacao so pode ser realizada em uma Conta Poupanca.\n";
        return true;
    }

    poupanca->aplicarJuros();
    return true;
}

void listarContas(const vector<unique_ptr<Conta>>& contas)
{
    if (contas.empty())
    {
        cout << "\nNenhuma conta cadastrada.\n";
        return;
    }

    cout << "\n============== CONTAS CADASTRADAS ==============\n";

    for (size_t i = 0; i < contas.size(); i++)
    {
        contas[i]->exibirDados();
    }
}

bool exibirHistoricoConta(const vector<unique_ptr<Conta>>& contas)
{
    if (!verificarContasCadastradas(contas))
    {
        return true;
    }

    int indice;

    if (!solicitarConta(contas, indice))
    {
        return false;
    }

    if (indice == -1)
    {
        return true;
    }

    contas[indice]->exibirHistorico();
    return true;
}

void exibirMenu()
{
    cout << "\n=============== CAIXA ELETRONICO ===============\n";
    cout << "1 - Cadastrar conta\n";
    cout << "2 - Realizar deposito\n";
    cout << "3 - Realizar saque\n";
    cout << "4 - Consultar saldo e dados da conta\n";
    cout << "5 - Aplicar juros na poupanca\n";
    cout << "6 - Listar todas as contas\n";
    cout << "7 - Consultar historico de transacoes\n";
    cout << "0 - Sair\n";
    cout << "================================================\n";
}

int main()
{
    vector<unique_ptr<Conta>> contas;
    bool continuar = true;

    cout << "Bem-vindo ao sistema de Caixa Eletronico!\n";

    bool usuarioSolicitouSair = false;

    while (continuar)
    {
        int opcao;
        exibirMenu();

        if (!lerInteiro("Escolha uma opcao: ", 0, 7, opcao))
        {
            cout << "\nEntrada encerrada. Sistema finalizado com seguranca.\n";
            break;
        }

        switch (opcao)
        {
            case 1:
                continuar = cadastrarConta(contas);
                break;

            case 2:
                continuar = realizarDeposito(contas);
                break;

            case 3:
                continuar = realizarSaque(contas);
                break;

            case 4:
                continuar = consultarConta(contas);
                break;

            case 5:
                continuar = aplicarJurosPoupanca(contas);
                break;

            case 6:
                listarContas(contas);
                break;

            case 7:
                continuar = exibirHistoricoConta(contas);
                break;

            case 0:
                continuar = false;
                usuarioSolicitouSair = true;
                cout << "Obrigado por utilizar o caixa eletronico. Ate logo!\n";
                break;
        }

        if (!continuar && !usuarioSolicitouSair)
        {
            cout << "\nEntrada encerrada. Sistema finalizado com seguranca.\n";
        }
    }

    return 0;
}
