#include "CarrinhoPremium.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>




CarrinhoPremium::CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto)
    : Carrinho(codigo, cliente), taxaDesconto(taxaDesconto) {
    if (this->taxaDesconto < 0.0) {
        this->taxaDesconto = 0.0;
    } else if (this->taxaDesconto > 1.0) {
        this->taxaDesconto = 1.0;
    }
}
double CarrinhoPremium::getTaxaDesconto() const {
    return taxaDesconto;
}
bool CarrinhoPremium::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (qtd <= 0 || preco < 0.0) {
        registrarHistorico("Tentative invalida de adicionar '" + nome + "' (quantidade ou preco invalido).");
        return false;
    }
    bool encontrado = false;
    for (auto& prod : catalogoItens) {
        if (prod.nome == nome) {
            prod.quantidade += qtd;
            prod.precoUnitario = preco;
            encontrado = true;
            break;
        }
    }
    if (!encontrado) {
        catalogoItens.push_back({nome, preco, qtd});
    }
    double valorAdicionado = preco * qtd;
    total += valorAdicionado;
    sincronizarListaItens();
    std::ostringstream oss;
    oss << "Adicionado '" << nome << "' (x" << qtd << ") por R$ "
        << std::fixed << std::setprecision(2) << valorAdicionado << " [Carrinho Premium - sem limite].";
    registrarHistorico(oss.str());
    return true;
}
void CarrinhoPremium::exibirCarrinho() const {
    std::cout << "\n========================================\n";
    std::cout << "CARRINHO PREMIUM | Codigo: " << codigo << "\n";
    std::cout << "Cliente: " << cliente << "\n";
    std::cout << "Taxa de desconto: " << std::fixed << std::setprecision(1) << (taxaDesconto * 100.0) << "%\n";
    std::cout << "----------------------------------------\n";
    if (itens.empty()) {
        std::cout << "(Carrinho vazio)\n";
    } else {
        for (const auto& desc : itens) {
            std::cout << " - " << desc << "\n";
        }
    }
    std::cout << "----------------------------------------\n";
    std::cout << "Total atual: R$ " << std::fixed << std::setprecision(2) << total << "\n";
    std::cout << "========================================\n";
}
void CarrinhoPremium::aplicarDesconto() {
    if (total <= 0.0) {
        registrarHistorico("Aplicacao de desconto ignorada: total do carrinho e R$ 0.00.");
        return;
    }
    double valorDesconto = total * taxaDesconto;
    total -= valorDesconto;
    if (total < 0.0) {
        total = 0.0;
    }
    std::ostringstream oss;
    oss << "Desconto de " << std::fixed << std::setprecision(1) << (taxaDesconto * 100.0)
        << "% aplicado (-R$ " << std::setprecision(2) << valorDesconto
        << "). Novo total: R$ " << total << ".";
    registrarHistorico(oss.str());
}


