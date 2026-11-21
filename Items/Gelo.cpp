#include "Gelo.h"
#include "Agua.h"
#include "../Utils/Settings.h"

Gelo::Gelo() : Item("Gelo", 'g', Settings::valor_gelo) {}

Item* Gelo::clone() const { return new Gelo(*this); }

Item* Gelo::transforma() const { return new Agua(); }