#include "SilicioPuro.h"
#include "../Utils/Settings.h"

SilicioPuro::SilicioPuro() : Item("Silicio Puro", 'i', Settings::valor_silicio_puro) {}

Item* SilicioPuro::clone() const { return new SilicioPuro(*this); }