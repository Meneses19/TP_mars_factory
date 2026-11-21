#include "PlacaFerro.h"
#include "../Utils/Settings.h"

PlacaFerro::PlacaFerro() : Item("Placa de Ferro", 'p', Settings::valor_placa_ferro) {}

Item* PlacaFerro::clone() const { return new PlacaFerro(*this); }