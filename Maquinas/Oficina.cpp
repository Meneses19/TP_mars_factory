#include "Oficina.h"
#include "../Utils/Settings.h"

Oficina::Oficina() : Maquina(Settings::oficina_custo) {}

char Oficina::getCaracter() const { return 'O'; }

std::string Oficina::getNomeTipo() const { return "Oficina"; }

void Oficina::opera(Fabrica&, Celula*, Celula*) {
    // Comportamento completo: entrega final
}