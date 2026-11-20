//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_SOLO_H
#define TP_MARS_FACTORY_SOLO_H


#include "Terreno.h"

class Solo : public Terreno {
public:
    Solo() = default;
    ~Solo() override = default;
    char getCaracter() const override { return ' '; }
    bool aceitaMaquina() const override { return true; }
    string getDescricao() const override { return "Solo"; }
};
#endif //TP_MARS_FACTORY_SOLO_H