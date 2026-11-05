//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_ITEM_H
#define TP_MARS_FACTORY_ITEM_H

class Item {
private:
    char caracter;
public:
    Item(char c) : caracter(c) {}
    virtual ~Item() = default;
    char getCaracter() const { return caracter; }
    virtual Item* transforma() = 0;
};

#endif //TP_MARS_FACTORY_ITEM_H
