#ifndef TP_MARS_FACTORY_GELO_H
#define TP_MARS_FACTORY_GELO_H

#include "Item.h"

class Gelo : public Item {
public:
    Gelo();
    Item* clone() const override;
    Item* transforma() const override;
};

#endif // TP_MARS_FACTORY_GELO_H