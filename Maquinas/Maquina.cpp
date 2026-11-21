
#include "Maquina.h"

Maquina::Maquina(int c, char dir) : custo(c), direcaoSaida(dir) {}

int Maquina::getCusto() const { return custo; }

void Maquina::setCusto(int c) { custo = c; }

char Maquina::getDirecaoSaida() const { return direcaoSaida; }

void Maquina::setDirecaoSaida(char d) { direcaoSaida = d; }

std::string Maquina::getNomeTipo() const { return std::string(1, getCaracter()); }

std::string Maquina::getInfoDetalhada(int) const {
    return "Tipo: " + getNomeTipo() + " | Saida: " + std::string(1, direcaoSaida);
}

bool Maquina::aceitaItem(const Item*) const { return false; }

bool Maquina::recebeItem(Item*) { return false; }

void Maquina::novoInstante() {}