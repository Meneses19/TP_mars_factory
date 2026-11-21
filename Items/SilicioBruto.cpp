#include "SilicioBruto.h"
#include "SilicioPuro.h"
#include "../Utils/Settings.h"

SilicioBruto::SilicioBruto() : Item("Silicio Bruto", 'S', Settings::valor_silicio_bruto) {}

Item* SilicioBruto::clone() const { return new SilicioBruto(*this); }

Item* SilicioBruto::transforma() const { return new SilicioPuro(); }