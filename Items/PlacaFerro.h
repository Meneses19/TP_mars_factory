#ifndef TP_MARS_FACTORY_PLACAFERRO_H
#define TP_MARS_FACTORY_PLACAFERRO_H

#include "Item.h"

class PlacaFerro : public Item {
public:
    PlacaFerro();
    Item* clone() const override;
};

#endif // TP_MARS_FACTORY_PLACAFERRO_H