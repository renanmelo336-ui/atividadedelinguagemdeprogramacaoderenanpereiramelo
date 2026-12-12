#ifndef CARRINHO_PREMIUM_HPP
#define CARRINHO_PREMIUM_HPP
#include "Carrinho.hpp"
#include "IDesconto.hpp"
#include <string>









class CarrinhoPremium : public Carrinho, public IDesconto {
private:
    double taxaDesconto;
public:
    CarrinhoPremium(const std::string& codigo, const std::string& cliente, double taxaDesconto);
    double getTaxaDesconto() const;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override;
    void exibirCarrinho() const override;
    void aplicarDesconto() override;
};
#endif 





