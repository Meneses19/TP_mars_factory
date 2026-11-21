
#include "Refinaria.h"
#include "../Utils/Settings.h"

Refinaria::Refinaria() : Maquina(Settings::refinaria_custo) {}

char Refinaria::getCaracter() const { return 'R'; }

std::string Refinaria::getNomeTipo() const { return "Refinaria"; }

void Refinaria::opera(Fabrica&, Celula*, Celula*) {
    // Comportamento completo: entrega final
}