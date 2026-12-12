#include "CarrinhoComum.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>







CarrinhoComum::CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens)
    : Carrinho(codigo, cliente), limiteItens(limiteItens > 0 ? limiteItens : 1) {}
int CarrinhoComum::getLimiteItens() const {
    return limiteItens;
}
bool CarrinhoComum::adicionarItem(const std::string& nome, double preco, int qtd) {
    if (qtd <= 0 || preco < 0.0) {
        registrarHistorico("Tentativa invalida de adicionar '" + nome + "' (quantidade ou preco invalido).");
        return false;
    }
    if (totalUnidades() + qtd > limiteItens) {
        std::ostringstream oss;
        oss << "Limite excedido ao tentar adicionar '" << nome << "' (x" << qtd
            << "). Limite do Carrinho Comum: " << limiteItens << " unidades.";
        registrarHistorico(oss.str());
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
        << std::fixed << std::setprecision(2) << valorAdicionado << " [Carrinho Comum].";
    registrarHistorico(oss.str());
    return true;
}
void CarrinhoComum::exibirCarrinho() const {
    std::cout << "\n====================================\n";
    std::cout << "CARRINHO COMUM | Codigo: " << codigo << "\n";
    std::cout << "Cliente: " << cliente << "\n";
    std::cout << "Ocupacao: " << totalUnidades() << " / " << limiteItens << " itens\n";
    std::cout << "--------------------------------------\n";
    if (itens.empty()) {
        std::cout << "(Carrinho vazio)\n";
    } else {
        for (const auto& desc : itens) {
            std::cout << " - " << desc << "\n";
        }
    }
    std::cout << "-----------------------------------\n";
    std::cout << "Total atual: R$ " << std::fixed << std::setprecision(2) << total << "\n";
    std::cout << "=======================================\n";
}




