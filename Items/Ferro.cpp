#include "Ferro.h"
#include "PlacaFerro.h"
#include "../Utils/Settings.h"

Ferro::Ferro() : Item("Minerio de Ferro", 'f', Settings::valor_minerio_ferro) {}

Item* Ferro::clone() const { return new Ferro(*this); }

Item* Ferro::transforma() const { return new PlacaFerro(); }