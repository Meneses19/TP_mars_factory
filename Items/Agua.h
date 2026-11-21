#ifndef TP_MARS_FACTORY_AGUA_H
#define TP_MARS_FACTORY_AGUA_H

#include "Item.h"

class Agua : public Item {
public:
    Agua();
    Item* clone() const override;
};

#endif // TP_MARS_FACTORY_AGUA_H