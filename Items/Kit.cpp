#include "Kit.h"
#include "../Utils/Settings.h"

Kit::Kit() : Item("Kit de Habitat", 'k', Settings::valor_kit_habitat) {}

Item* Kit::clone() const { return new Kit(*this); }