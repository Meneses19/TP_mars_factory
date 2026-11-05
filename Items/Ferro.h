//
// Created by guilh on 26/10/2026.
//

#ifndef TP_MARS_FACTORY_FERRO_H
#define TP_MARS_FACTORY_FERRO_H
#ifndef FERRO_H
#define FERRO_H
#include "Item.h"

class Ferro : public Item {
public:
    Ferro() : Item('f') {}
    Item* transforma() override {
        return nullptr; // retorna new PlacaFerro()
    }
};
#endif
#endif //TP_MARS_FACTORY_FERRO_H