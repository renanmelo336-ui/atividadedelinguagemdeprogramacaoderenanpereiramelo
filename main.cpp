#include "Carrinho.hpp"
#include "CarrinhoComum.hpp"
#include "CarrinhoPremium.hpp"
#include "IDesconto.hpp"
#include "IOperacoesCarrinho.hpp"
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>










namespace {
void limparBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
int lerInteiro(const std::string& mensagem) {
    int valor;
    while (true) {
        std::cout << mensagem;
        if (std::cin >> valor) {
            limparBuffer();
            return valor;
        }
        std::cout << "Entrada invalida. Digite um numero inteiro.\n";
        limparBuffer();
    }
}
double lerDouble(const std::string& mensagem) {
    double valor;
    while (true) {
        std::cout << mensagem;
        if (std::cin >> valor) {
            limparBuffer();
            return valor;
        }
        std::cout << "Entrada invalida. Digite um numero valido.\n";
        limparBuffer();
    }
}
std::string lerLinha(const std::string& mensagem) {
    std::string texto;
    std::cout << mensagem;
    std::getline(std::cin, texto);
    return texto;
}
void listarCarrinhos(const std::vector<std::unique_ptr<Carrinho>>& carrinhos) {
    if (carrinhos.empty()) {
        std::cout << "Nenhum carrinho cadastrado ainda.\n";
        return;
    }
    std::cout << "\nCarrinhos cadastrados:\n";
    for (size_t i = 0; i < carrinhos.size(); ++i) {
        const CarrinhoComum* comum = dynamic_cast<const CarrinhoComum*>(carrinhos[i].get());
        std::string tipo = (comum != nullptr) ? "Comum" : "Premium";
        std::cout << "  [" << i << "] Codigo: " << carrinhos[i]->getCodigo()
                  << " | Cliente: " << carrinhos[i]->getCliente()
                  << " | Tipo: " << tipo << "\n";
    }
}
} 



int main() {
    std::vector<std::unique_ptr<Carrinho>> carrinhos;
    int indiceAtivo = -1;
    int opcao = -1;
    do {
        std::cout << "\n============== MENU LOJA VIRTUAU ===========\n";
        if (indiceAtivo >= 0 && indiceAtivo < static_cast<int>(carrinhos.size())) {
            std::cout << "Carrinho ativo: [" << indiceAtivo << "] "
                      << carrinhos[indiceAtivo]->getCodigo() << " - "
                      << carrinhos[indiceAtivo]->getCliente() << "\n";
        } else {
            std::cout << "Carrinho ativo: Nenhum\n";
        }
        std::cout << "------------------------------------------\n";
        std::cout << "1. Cadastrar carrinho ou Premium\n";
        std::cout << "2. Selecionar carrinho ativo\n";
        std::cout << "3. Adicionar produto ao carrinho\n";
        std::cout << "4. Remover produto do carrinho\n";
        std::cout << "5. Consultar total do carrinho\n";
        std::cout << "6. Aplicar desconto Carrinho Premium\n";
        std::cout << "7. Exibir detalhes do carrinho\n";
        std::cout << "8. Exibir historico de transacoes\n";
        std::cout << "0. Sair\n";
        std::cout << "===================================================\n";
        opcao = lerInteiro("Escolha uma opcao: ");
        if (opcao == 1) {
            int tipo = lerInteiro("Tipo de carrinho 1 - Comum | 2 - Premium: ");
            std::string codigo = lerLinha("Código do carrinho: ");
            std::string cliente = lerLinha("Nome do cliente: ");
            if (tipo == 1) {
                int limite = lerInteiro("Limite maximo de itens: ");
                carrinhos.push_back(std::make_unique<CarrinhoComum>(codigo, cliente, limite));
                indiceAtivo = static_cast<int>(carrinhos.size()) - 1;
                std::cout << "Carrinho Comum cadastrado e selecionado.\n";
            } else if (tipo == 2) {
                double taxaPct = lerDouble("Taxa de desconto em % (ex.: 15 para 15%): ");
                carrinhos.push_back(std::make_unique<CarrinhoPremium>(codigo, cliente, taxaPct / 100.0));
                indiceAtivo = static_cast<int>(carrinhos.size()) - 1;
                std::cout << "Carrinho Premium cadastrado e selecionado.\n";
            } else {
                std::cout << "Tipo de carrinho invalido.\n";
            }
            continue;
        }
        if (opcao == 2) {
            listarCarrinhos(carrinhos);
            if (!carrinhos.empty()) {
                int idx = lerInteiro("Informe o indice do carrinho: ");
                if (idx >= 0 && idx < static_cast<int>(carrinhos.size())) {
                    indiceAtivo = idx;
                    std::cout << "Carrinho ativo alterado.\n";
                } else {
                    std::cout << "Indice fora do intervalo.\n";
                }
            }
            continue;
        }
        if (opcao == 0) {
            std::cout << "Encerrando o sistema...\n";
            break;
        }
        if (indiceAtivo < 0 || indiceAtivo >= static_cast<int>(carrinhos.size())) {
            std::cout << "Cadastre ou selecione um carrinho antes de executar esta operacao.\n";
            continue;
        }
        IOperacoesCarrinho* operacoes = carrinhos[indiceAtivo].get();
        switch (opcao) {
            case 3: {
                std::string nome = lerLinha("Nome do produto: ");
                double preco = lerDouble("Preco unitario (R$): ");
                int qtd = lerInteiro("Quantidade: ");
                if (operacoes->adicionarItem(nome, preco, qtd)) {
                    std::cout << "Item adicionado com sucesso.\n";
                } else {
                    std::cout << "Nao foi possivel adicionar o item (verifique limite ou dados).\n";
                }
                break;
            }
            case 4: {
                std::string nome = lerLinha("Nome do produto a remover: ");
                if (operacoes->removerItem(nome)) {
                    std::cout << "Item removido com sucesso.\n";
                } else {
                    std::cout << "Produto nao encontrado no carrinho.\n";
                }
                break;
            }
            case 5: {
                std::cout << "Total atual do carrinho: R$ "
                          << std::fixed << std::setprecision(2)
                          << operacoes->consultarTotal() << "\n";
                break;
            }
            case 6: {
                IDesconto* descontavel = dynamic_cast<IDesconto*>(carrinhos[indiceAtivo].get());
                if (descontavel != nullptr) {
                    descontavel->aplicarDesconto();
                    std::cout << "Desconto aplicado. Novo total: R$ "
                              << std::fixed << std::setprecision(2)
                              << operacoes->consultarTotal() << "\n";
                } else {
                    std::cout << "Operacao nao permitida: o desconto e exclusivo do Carrinho Premium.\n";
                }
                break;
            }
            case 7: {
                operacoes->exibirCarrinho();
                break;
            }
            case 8: {
                carrinhos[indiceAtivo]->exibirHistorico();
                break;
            }
            default:
                std::cout << "Opcao invalida.\n";
                break;
        }
    } while (opcao != 0);
    return 0;
}



