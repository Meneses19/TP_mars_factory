#include "Perfuradora.h"
#include "../Utils/Settings.h"

Perfuradora::Perfuradora() : Maquina(Settings::perfuradora_custo) {}

char Perfuradora::getCaracter() const { return 'P'; }

std::string Perfuradora::getNomeTipo() const { return "Perfuradora"; }

void Perfuradora::opera(Fabrica&, Celula*, Celula*) {
    // Comportamento completo: entrega final
}