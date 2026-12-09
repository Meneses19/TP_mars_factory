#include "Lancador.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Fabrica/Fabrica.h"
#include <algorithm>
#include <cstdlib>
#include <sstream>

using namespace std;
Lancador::Lancador()
    : Maquina(Settings::lancador_custo), itemAtual(nullptr), tempoRecarga(0) {}
Lancador::Lancador(const Lancador& outro)
    : Maquina(outro),
      itemAtual(outro.itemAtual != nullptr ? outro.itemAtual->clone() : nullptr),
      tempoRecarga(outro.tempoRecarga) {}
Lancador& Lancador::operator=(const Lancador& outro) {
    if (this == &outro) return *this;
    Maquina::operator=(outro);
    delete itemAtual;
    itemAtual = (outro.itemAtual != nullptr) ? outro.itemAtual->clone() : nullptr;
    tempoRecarga = outro.tempoRecarga;
    return *this;
}
Lancador::~Lancador() {
    delete itemAtual;
}
int Lancador::getProbPerda() const {
    int prob = Settings::lancador_prob_perda -
               getNivelMelhoria() * Settings::lancador_melhoria_reducao_prob;
    return max(0, prob);
}
Maquina* Lancador::clone() const { return new Lancador(*this); }
bool Lancador::podeMelhorar(string& erro) const {
    if (getProbPerda() <= 0) {
        erro = "O Lancador ja atingiu a probabilidade minima de perda (0%).";
        return false;
    }
    return true;
}
int Lancador::getCustoMelhoria() const {
    return Settings::lancador_melhoria_custo;
}
void Lancador::aplicarMelhoria() {
    incrementarNivelMelhoria();
}
char Lancador::getCaracter() const { return 'L'; }
string Lancador::getNomeTipo() const { return "Lancador"; }
string Lancador::getInfoDetalhada(int) const {
    int recargaEfetiva = getDuracaoEfetiva(Settings::lancador_recarga);
    ostringstream oss;
    oss << "Tipo: Lancador | Saida: " << getDirecaoSaida()
        << " | Recarga: " << recargaEfetiva
        << " | Prob. perda: " << getProbPerda() << "%"
        << " | Engenheiros: " << getNumEngenheiros()
        << " | Carga: ";
    if (itemAtual != nullptr) {
        oss << itemAtual->getNome() << " (" << tempoRecarga << "/" << recargaEfetiva << ")";
    } else {
        oss << "vazio";
    }
    return oss.str();
}
bool Lancador::aceitaItem(const Item* item) const {
    return item != nullptr && itemAtual == nullptr;
}
bool Lancador::recebeItem(Item* item) {
    if (!aceitaItem(item)) return false;
    itemAtual = item;
    tempoRecarga = 0;
    itemAtual->setMovidoNesteInstante(true);
    return true;
}
void Lancador::novoInstante() {
    if (itemAtual != nullptr) {
        itemAtual->setMovidoNesteInstante(false);
    }
}
void Lancador::opera(Fabrica& fabrica, Celula*, Celula*) {
    if (itemAtual == nullptr || itemAtual->foiMovidoNesteInstante()) {
        return;
    }
    tempoRecarga++;
    int recargaEfetiva = getDuracaoEfetiva(Settings::lancador_recarga);
    if (tempoRecarga >= recargaEfetiva) {
        int prob = getProbPerda();
        if (prob <= 0 || (rand() % 100) >= prob) {
            fabrica.adicionarCreditos(itemAtual->getValor());
            fabrica.registarEnvioTerra(itemAtual->getCaracter());
        }
        delete itemAtual;
        itemAtual = nullptr;
        tempoRecarga = 0;
    }
}