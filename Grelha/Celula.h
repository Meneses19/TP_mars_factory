//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_GRELHA_H
#define TP_MARS_FACTORY_GRELHA_H

#include "Terreno.h"
#include "../Maquinas/Maquina.h"

class Celula {
private:
    int linha;
    int coluna;
    Terreno* terreno;
    Maquina* maquina;
public:
    Celula(int l, int c, Terreno* t = nullptr)
        : linha(l), coluna(c), terreno(t), maquina(nullptr) {}
    ~Celula() {
        delete terreno;
        delete maquina;
    }
    Celula(const Celula&) = delete;
    Celula& operator=(const Celula&) = delete;

    Terreno* getTerreno() const { return terreno; }
    Maquina* getMaquina() const { return maquina; }

    void setTerreno(Terreno* t) {
        if (terreno != nullptr) delete terreno;
        terreno = t;
    }
    bool colocarMaquina(Maquina* m) {
        if (maquina != nullptr) return false;
        if (terreno != nullptr && !terreno->aceitaMaquina()) return false;
        maquina = m;
        return true;
    }
    char getCaracterParaEcra() const {
        if (maquina != nullptr) {
            return maquina->getCaracter();
        }
        if (terreno != nullptr) {
            return terreno->getCaracter();
        }
        return ' ';
    }
    Maquina* removerMaquina() {
        Maquina* temp = maquina;
        maquina = nullptr;
        return temp;
    }
};
#endif //TP_MARS_FACTORY_GRELHA_H