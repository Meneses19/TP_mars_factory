//
// Created by guilh on 26/10/2026.
//

#ifndef TP_MARS_FACTORY_GELO_H
#define TP_MARS_FACTORY_GELO_H
#include "Item.h"

class Gelo : public Item {
public:
    Gelo() : Item('g') {}
    Item* transforma() override {
        return nullptr; // retorna new Gelo()
    }
};
#endif //TP_MARS_FACTORY_GELO_H