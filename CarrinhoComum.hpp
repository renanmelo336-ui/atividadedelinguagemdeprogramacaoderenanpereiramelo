#ifndef CARRINHO_COMUM_HPP
#define CARRINHO_COMUM_HPP
#include "Carrinho.hpp"
#include <string>






class CarrinhoComum : public Carrinho {
private:
    int limiteItens;
public:
    CarrinhoComum(const std::string& codigo, const std::string& cliente, int limiteItens);
    int getLimiteItens() const;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
     void exibirCarrinho() const override;
};
#endif 















