#include "Lancador.h"
#include "../Utils/Settings.h"

Lancador::Lancador() : Maquina(Settings::lancador_custo) {}

char Lancador::getCaracter() const { return 'L'; }

std::string Lancador::getNomeTipo() const { return "Lancador"; }

void Lancador::opera(Fabrica&, Celula*, Celula*) {
    // Comportamento completo: entrega final
}