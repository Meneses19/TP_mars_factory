//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_ITEM_H
#define TP_MARS_FACTORY_ITEM_H

#include <string>
using namespace std;
class Item {
protected:
    string nome;
    char caracter;
    int valor;

public:
    virtual ~Item() = default;

    virtual char getCaracter() const { return caracter; }
    virtual Item* transforma() = 0;
};
#endif //TP_MARS_FACTORY_ITEM_H