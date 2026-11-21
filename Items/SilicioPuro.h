#ifndef TP_MARS_FACTORY_SILICIOPURO_H
#define TP_MARS_FACTORY_SILICIOPURO_H

#include "Item.h"

class SilicioPuro : public Item {
public:
    SilicioPuro();
    Item* clone() const override;
};

#endif // TP_MARS_FACTORY_SILICIOPURO_H