//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_DEPOSITO_H
#define TP_MARS_FACTORY_DEPOSITO_H

#include "Terreno.h"
#include "../Items/Item.h"

class Deposito : public Terreno {
private:
    Item* materiaPrima;
    int quantidade;
public:
    // Construtor recebe o item
    Deposito(Item* item, int qtd) : materiaPrima(item), quantidade(qtd) {}
    ~Deposito() override {
        delete materiaPrima;
    }
    Item* clonarMateriaPrima() const {
        if (quantidade <= 0 || materiaPrima == nullptr) return nullptr;
        return materiaPrima->clone();
    }
    char getCaracter() const override {
        if (quantidade <= 0) return ' ';
        if (materiaPrima == nullptr) return '?';
        if (materiaPrima->getCaracter() == 'f') return '%';
        if (materiaPrima->getCaracter() == 'S') return '$';
        if (materiaPrima->getCaracter() == 'g') return '~';
        return '?';
    }
    bool aceitaMaquina() const override { return true; }
    int getQuantidade() const { return quantidade; }
    void extrair() { if (quantidade > 0) quantidade--; }
    string getDescricao() const override {
        if (quantidade <= 0 || materiaPrima == nullptr) return "Solo";
        std::string tipo = "Desconhecido";
        if (materiaPrima->getCaracter() == 'f') tipo = "Minerio de Ferro";
        else if (materiaPrima->getCaracter() == 'S') tipo = "Silicio Bruto";
        else if (materiaPrima->getCaracter() == 'g') tipo = "Gelo";
        return "Deposito de " + tipo + " (" + std::to_string(quantidade) + " unidades)";
    }
};
#endif //TP_MARS_FACTORY_DEPOSITO_H