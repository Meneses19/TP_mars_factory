//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_GRELHA_H
#define TP_MARS_FACTORY_GRELHA_H

#include "Terreno.h"
#include "../Maquinas/Maquina.h"

using namespace std;
class Celula {
private:
    int linha;
    int coluna;
    Terreno* terreno;
    Maquina* maquina;
public:
    Celula(int l, int c, Terreno* t = nullptr)
        : linha(l), coluna(c), terreno(t), maquina(nullptr) {}
    Celula(const Celula& outro)
        : linha(outro.linha),
          coluna(outro.coluna),
          terreno(outro.terreno != nullptr ? outro.terreno->clone() : nullptr),
          maquina(outro.maquina != nullptr ? outro.maquina->clone() : nullptr) {}
    Celula& operator=(const Celula&) = delete;
    ~Celula() {
        delete terreno;
        delete maquina;
    }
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
#endif // TP_MARS_FACTORY_GRELHA_H