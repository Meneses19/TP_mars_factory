//
// Created by guilh on 26/10/2026.
//

#ifndef TP_MARS_FACTORY_KIT_H
#define TP_MARS_FACTORY_KIT_H
class Kit : public Item {
public:
    Kit() : Item('k') {}
    Item* transforma() override {
        return nullptr; // retorna new Kit()
    }
};
#endif //TP_MARS_FACTORY_KIT_H