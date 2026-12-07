// Finance_Manager.cpp : Este arquivo contém a função 'main'. A execução do programa começa e termina ali.

#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string>
#include <cctype>

// Definição do tipo de transação
enum class TipoTransacao {
	RECEITA,
	DESPESA
};
// Estrutura para armazenar informações de uma transação
struct Transacao {
	int ID{};
    std::string data;
	std::string descricao;
	TipoTransacao tipo;
	std::string categoria;
	std::int64_t valor{}; 
};
// Função para validar a data no formato "YYYY-MM-DD"
bool validarData(const std::string& data) {
	if (data.empty() || data.size() != 10 || data[4] != '-' || data[7] != '-') {
		return false;
	}
	for (size_t i = 0; i < data.size(); ++i) {
		if (i == 4 || i == 7) {
			continue;
		}
		if (!std::isdigit(static_cast<unsigned char>(data[i]))) {
			return false;
		}
	}
	int ano = std::stoi(data.substr(0, 4));
	int mes = std::stoi(data.substr(5, 2));
	int dia = std::stoi(data.substr(8, 2));
	if (ano < 1900 || ano > 2100 || mes < 1 || mes > 12 || dia < 1 || dia > 31) {
		return false;
	} 
	bool ehBissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
	int diasNoMes = 0;
	switch (mes) {
	case 1: case 3: case 5: case 7: case 8: case 10: case 12:
		diasNoMes = 31;
		break;
	case 4: case 6: case 9: case 11:
		diasNoMes = 30;
		break;
	case 2:
		diasNoMes = ehBissexto ? 29 : 28;
		break;
	default:
		return false;
	}
	return dia <= diasNoMes;
}
// Função para validar os dados de uma transação
bool validarTransacao(const Transacao& transacao) {
	if (transacao.ID <= 0) {
		return false;
	}
	if (!validarData(transacao.data)) {
		return false;
	}
	if (transacao.descricao.empty()) {
		return false;
	}
	if (transacao.categoria.empty()) {
		return false;
	}
	if (transacao.valor <= 0) {
		return false;
	}
	return true;
}

void exibirTransacao(const Transacao& transacao) {
	std::cout << "=== Relatorio da Transacao ===\n";
	std::cout << "ID: " << transacao.ID << "\n";
	std::cout << "Data: " << transacao.data << "\n";
	std::cout << "Descricao: " << transacao.descricao << "\n";
	std::cout << "Tipo: " << (transacao.tipo == TipoTransacao::RECEITA ? "Receita" : "Despesa") << "\n";
	std::cout << "Categoria: " << transacao.categoria << "\n";
	std::int64_t reais = transacao.valor / 100;
	std::int64_t centavos = transacao.valor % 100;
	std::cout << "Valor: R$ " << reais << "," << std::setw(2) << std::setfill('0') << centavos << "\n";
	std::cout << "=== Fim do Relatorio ===\n";
}

int main()
{
    std::cout << "=== PERSONAL FINANCE MANAGER ===\n";
	//Criando uma transação de exemplo
	Transacao transacao;
	transacao.ID = 1;
	transacao.data = "2000-02-29";
	transacao.descricao = "Salario";
	transacao.tipo = TipoTransacao::RECEITA;	
	transacao.categoria = "Trabalho";
	transacao.valor = 1000000;

	// Validando a transação
	if (!validarTransacao(transacao)) {
		std::cerr << "Erro: Transacao invalida.\n";
		return 1;
	}
	exibirTransacao(transacao);

	return 0;
}

