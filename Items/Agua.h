//
// Created by guilh on 26/10/2026.
//

#ifndef TP_MARS_FACTORY_AGUA_H
#define TP_MARS_FACTORY_AGUA_H
class Agua : public Item {
public:
    Agua() : Item('a') {}
    Item* transforma() override {
        return nullptr; // retorna new Agua()
    }
};
#endif //TP_MARS_FACTORY_AGUA_H