#ifndef TP_MARS_FACTORY_FERRO_H
#define TP_MARS_FACTORY_FERRO_H

#include "Item.h"

class Ferro : public Item {
public:
    Ferro();
    Item* clone() const override;
    Item* transforma() const override;
};

#endif // TP_MARS_FACTORY_FERRO_H