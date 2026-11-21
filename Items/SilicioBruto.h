#ifndef TP_MARS_FACTORY_SILICIOBRUTO_H
#define TP_MARS_FACTORY_SILICIOBRUTO_H

#include "Item.h"

class SilicioBruto : public Item {
public:
    SilicioBruto();
    Item* clone() const override;
    Item* transforma() const override;
};

#endif // TP_MARS_FACTORY_SILICIOBRUTO_H