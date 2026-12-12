#ifndef CARRINHO_HPP
#define CARRINHO_HPP
#include "IOperacoesCarrinho.hpp"
#include <string>
#include <vector>




struct RegistroProduto {
    std::string nome;
    double precoUnitario;
    int quantidade;
};
class Carrinho : public IOperacoesCarrinho {
protected:
    std::string codigo;
    std::string cliente;
    double total;
    std::vector<std::string> itens;
    std::vector<RegistroProduto> catalogoItens;
private:
    std::vector<std::string> historico;
protected:
    void registrarHistorico(const std::string& evento);
    void sincronizarListaItens();
    int totalUnidades() const;

public:
    Carrinho(const std::string& codigo, const std::string& cliente);
    ~Carrinho() override = default;
    std::string getCodigo() const;
    std::string getCliente() const;
    const std::vector<std::string>& getHistorico() const;
    bool adicionarItem(const std::string& nome, double preco, int qtd) override = 0;
    bool removerItem(const std::string& nome) override;
    double consultarTotal() const override;
    void exibirCarrinho() const override = 0;
    void exibirHistorico() const;
};

#endif 











