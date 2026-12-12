#include "Carrinho.hpp"
#include <iomanip>
#include <iostream>
#include <sstream>
Carrinho::Carrinho(const std::string& codigo, const std::string& cliente)
    : codigo(codigo), cliente(cliente), total(0.0) {
    registrarHistorico("Carrinho criado para o cliente '" + cliente + "' (Codigo: " + codigo + ").");
}
void Carrinho::registrarHistorico(const std::string& evento) {
    historico.push_back(evento);
}
void Carrinho::sincronizarListaItens() {
    itens.clear();
    for (const auto& prod : catalogoItens) {
        std::ostringstream oss;
        oss << prod.nome << " (x" << prod.quantidade << ", R$ "
            << std::fixed << std::setprecision(2) << prod.precoUnitario << " un.)";
        itens.push_back(oss.str());
    }
}
int Carrinho::totalUnidades() const {
    int soma = 0;
    for (const auto& prod : catalogoItens) {
        soma += prod.quantidade;
    }
    return soma;
}
std::string Carrinho::getCodigo() const {
    return codigo;
}
std::string Carrinho::getCliente() const {
    return cliente;
}
const std::vector<std::string>& Carrinho::getHistorico() const {
    return historico;
}
bool Carrinho::removerItem(const std::string& nome) {
    for (auto it = catalogoItens.begin(); it != catalogoItens.end(); ++it) {
        if (it->nome == nome) {
            double valorRemovido = it->precoUnitario * it->quantidade;
            total -= valorRemovido;
            if (total < 0.0) {
                total = 0.0;
            }
            catalogoItens.erase(it);
            sincronizarListaItens();
            std::ostringstream oss;
            oss << "Removido item '" << nome << "' (-R$ "
                << std::fixed << std::setprecision(2) << valorRemovido << ").";
            registrarHistorico(oss.str());
            return true;
        }
    }
    registrarHistorico("Falha ao remover item '" + nome + "' (nao encontrado no carrinho).");
    return false;
}
double Carrinho::consultarTotal() const {
    return total;
}
void Carrinho::exibirHistorico() const {
    std::cout << "\n--- Historico de Transacoes [" << codigo << " - " << cliente << "] ---\n";
    if (historico.empty()) {
        std::cout << "Nenhuma transacao registrada.\n";
        return;
    }
    for (size_t i = 0; i < historico.size(); ++i) {
        std::cout << (i + 1) << ". " << historico[i] << "\n";
    }
}
















