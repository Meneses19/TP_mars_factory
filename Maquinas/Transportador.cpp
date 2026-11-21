
#include "Transportador.h"
#include "../Utils/Settings.h"

Transportador::Transportador() : Maquina(Settings::transportador_custo) {}

char Transportador::getCaracter() const {
    switch (getDirecaoSaida()) {
        case 'c': return '^';
        case 'b': return 'v';
        case 'e': return '<';
        case 'd': return '>';
        default:  return '?';
    }
}

std::string Transportador::getNomeTipo() const { return "Transportador"; }

void Transportador::opera(Fabrica&, Celula*, Celula*) {
    // Comportamento completo: entrega final
}