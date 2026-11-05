//
// Created by guilh on 26/10/2026.
//

#ifndef TP_MARS_FACTORY_SILICIOBRUTO_H
#define TP_MARS_FACTORY_SILICIOBRUTO_H
#include "Item.h"

class SilicioBruto : public Item {
public:
    SilicioBruto() : Item('s') {}
    Item* transforma() override {
        return nullptr; // retorna new SilicioBruto()
    }
};
#endif //TP_MARS_FACTORY_SILICIOBRUTO_H