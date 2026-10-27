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
};
#endif //TP_MARS_FACTORY_DEPOSITO_H