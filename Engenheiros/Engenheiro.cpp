//
// Created by guilh on 16/10/2026.
//
#include "Engenheiro.h"
#include "../Utils/Settings.h"
#include <sstream>
using namespace std;
Engenheiro::Engenheiro(int id, const string& nome)
    : id(id), nome(nome), linhaMaquina(-1), colunaMaquina(-1) {}

int Engenheiro::getId() const { return id; }

const string& Engenheiro::getNome() const { return nome; }

int Engenheiro::getSalario() const { return Settings::engenheiro_salario; }

bool Engenheiro::estaAtribuido() const {
    return linhaMaquina >= 0 && colunaMaquina >= 0;
}

bool Engenheiro::estaAtribuidoA(int linha, int coluna) const {
    return linhaMaquina == linha && colunaMaquina == coluna;
}

int Engenheiro::getLinhaMaquina() const { return linhaMaquina; }

int Engenheiro::getColunaMaquina() const { return colunaMaquina; }

void Engenheiro::atribuir(int linha, int coluna) {
    linhaMaquina = linha;
    colunaMaquina = coluna;
}

void Engenheiro::libertar() {
    linhaMaquina = -1;
    colunaMaquina = -1;
}

string Engenheiro::getDescricao() const {
    ostringstream oss;
    oss << "#" << id << " " << nome
        << " (Salario: " << getSalario() << "/instante) - ";
    if (estaAtribuido()) {
        char cl = static_cast<char>('A' + linhaMaquina);
        char cc = static_cast<char>('A' + colunaMaquina);
        oss << "Atribuido a [" << cl << cc << "]";
    } else {
        oss << "Livre";
    }
    return oss.str();
}