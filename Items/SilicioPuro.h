//
// Created by guilh on 26/10/2026.
//

#ifndef TP_MARS_FACTORY_SILICIOPURO_H
#define TP_MARS_FACTORY_SILICIOPURO_H
#include "Item.h"

class SilicioPuro : public Item {
public:
    SilicioPuro() : Item('i') {}
    Item* transforma() override {
        return nullptr; // retorna new SilicioPuro()
    }
};
#endif //TP_MARS_FACTORY_SILICIOPURO_H