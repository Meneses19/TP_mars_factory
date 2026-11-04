//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_ITEM_H
#define TP_MARS_FACTORY_ITEM_H

class Item {
protected:
    char caracter;
public:
    Item(char c) : caracter(c) {}
    virtual ~Item() = default;

    char getCaracter() const { return caracter; }

    // Deixou de ser '= 0' para não bloquear a compilação
    virtual Item* transforma() { return nullptr; }
};

#endif //TP_MARS_FACTORY_ITEM_H
