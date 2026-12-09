#include "Maquina.h"
#include "../Utils/Settings.h"
#include <algorithm>

using namespace std;
Maquina::Maquina(int c, char dir)
    : custo(c), direcaoSaida(dir), numEngenheiros(0), nivelMelhoria(0) {}
int Maquina::getCusto() const { return custo; }
void Maquina::setCusto(int c) { custo = c; }
char Maquina::getDirecaoSaida() const { return direcaoSaida; }
void Maquina::setDirecaoSaida(char d) { direcaoSaida = d; }
int Maquina::getNumEngenheiros() const { return numEngenheiros; }
void Maquina::adicionarEngenheiro() { numEngenheiros++; }
void Maquina::removerEngenheiro() {
    if (numEngenheiros > 0) {
        numEngenheiros--;
    }
}
void Maquina::limparEngenheiros() { numEngenheiros = 0; }
int Maquina::getDuracaoEfetiva(int duracaoBase) const {
    int reducao = numEngenheiros * Settings::engenheiro_reducao_duracao;
    return max(Settings::maquina_duracao_minima, duracaoBase - reducao);
}
int Maquina::getNivelMelhoria() const { return nivelMelhoria; }
void Maquina::incrementarNivelMelhoria() { nivelMelhoria++; }
bool Maquina::podeMelhorar(string& erro) const {
    erro = "Esta maquina nao pode ser melhorada.";
    return false;
}
int Maquina::getCustoMelhoria() const { return 0; }
void Maquina::aplicarMelhoria() {}
string Maquina::getNomeTipo() const { return string(1, getCaracter()); }
string Maquina::getInfoDetalhada(int) const {
    return "Tipo: " + getNomeTipo() +
           " | Saida: " + string(1, direcaoSaida) +
           " | Nivel: " + to_string(nivelMelhoria) +
           " | Engenheiros: " + to_string(numEngenheiros);
}
bool Maquina::aceitaItem(const Item*) const { return false; }
bool Maquina::recebeItem(Item*) { return false; }
void Maquina::novoInstante() {}