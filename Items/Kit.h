#ifndef TP_MARS_FACTORY_KIT_H
#define TP_MARS_FACTORY_KIT_H

#include "Item.h"

class Kit : public Item {
public:
    Kit();
    Item* clone() const override;
};

#endif // TP_MARS_FACTORY_KIT_H