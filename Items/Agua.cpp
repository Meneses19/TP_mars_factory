#include "Agua.h"
#include "../Utils/Settings.h"

Agua::Agua() : Item("Agua", 'a', Settings::valor_agua) {}

Item* Agua::clone() const { return new Agua(*this); }