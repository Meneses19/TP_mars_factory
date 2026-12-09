#include "Silo.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Grelha/Celula.h"
#include <algorithm>
#include <cstdlib>
#include <sstream>

using namespace std;

Silo::Silo()
    : Maquina(Settings::silo_custo), itens(nullptr), numItens(0) {}
Silo::Silo(const Silo& outro)
    : Maquina(outro), itens(nullptr), numItens(0) {
    if (outro.numItens > 0 && outro.itens != nullptr) {
        numItens = outro.numItens;
        itens = new Item*[numItens];
        for (int i = 0; i < numItens; ++i) {
            itens[i] = (outro.itens[i] != nullptr) ? outro.itens[i]->clone() : nullptr;
        }
    }
}
Silo& Silo::operator=(const Silo& outro) {
    if (this == &outro) return *this;
    Maquina::operator=(outro);
    limparItens();
    if (outro.numItens > 0 && outro.itens != nullptr) {
        numItens = outro.numItens;
        itens = new Item*[numItens];
        for (int i = 0; i < numItens; ++i) {
            itens[i] = (outro.itens[i] != nullptr) ? outro.itens[i]->clone() : nullptr;
        }
    }
    return *this;
}
Silo::~Silo() {
    limparItens();
}
void Silo::limparItens() {
    for (int i = 0; i < numItens; ++i) {
        delete itens[i];
    }
    delete[] itens;
    itens = nullptr;
    numItens = 0;
}
Item* Silo::removerMaisAntigo() {
    if (numItens <= 0 || itens == nullptr) return nullptr;
    Item* primeiro = itens[0];
    if (numItens == 1) {
        delete[] itens;
        itens = nullptr;
        numItens = 0;
    } else {
        Item** novoArray = new Item*[numItens - 1];
        for (int i = 1; i < numItens; ++i) {
            novoArray[i - 1] = itens[i];
        }
        delete[] itens;
        itens = novoArray;
        numItens--;
    }
    return primeiro;
}
int Silo::getProbPerda() const {
    int prob = Settings::silo_prob_perda -
               getNivelMelhoria() * Settings::silo_melhoria_reducao_prob;
    return max(0, prob);
}
int Silo::getNumItens() const { return numItens; }
Maquina* Silo::clone() const { return new Silo(*this); }
bool Silo::podeMelhorar(string& erro) const {
    if (getProbPerda() <= 0) {
        erro = "O Silo ja atingiu a probabilidade minima de perda (0%).";
        return false;
    }
    return true;
}

int Silo::getCustoMelhoria() const {
    return Settings::silo_melhoria_custo;
}
void Silo::aplicarMelhoria() {
    incrementarNivelMelhoria();
}
char Silo::getCaracter() const { return 'S'; }
string Silo::getNomeTipo() const { return "Silo"; }
string Silo::getInfoDetalhada(int maxItens) const {
    ostringstream oss;
    oss << "Tipo: Silo | Saida: " << getDirecaoSaida()
        << " | Prob. perda: " << getProbPerda() << "%"
        << " | Engenheiros: " << getNumEngenheiros()
        << " | Itens (" << numItens << "): ";
    if (numItens == 0) {
        oss << "vazio";
        return oss.str();
    }
    int limite = (maxItens > 0 && maxItens < numItens) ? maxItens : numItens;
    for (int i = 0; i < limite; ++i) {
        if (i > 0) oss << ", ";
        oss << itens[i]->getNome() << " (" << itens[i]->getCaracter() << ")";
    }
    if (limite < numItens) {
        oss << " ... (+" << (numItens - limite) << " mais)";
    }
    return oss.str();
}
bool Silo::aceitaItem(const Item* item) const {
    return item != nullptr;
}
bool Silo::recebeItem(Item* item) {
    if (item == nullptr) return false;
    Item** novoArray = new Item*[numItens + 1];
    for (int i = 0; i < numItens; ++i) {
        novoArray[i] = itens[i];
    }
    novoArray[numItens] = item;
    delete[] itens;
    itens = novoArray;
    numItens++;
    item->setMovidoNesteInstante(true);
    return true;
}
void Silo::novoInstante() {
    for (int i = 0; i < numItens; ++i) {
        if (itens[i] != nullptr) {
            itens[i]->setMovidoNesteInstante(false);
        }
    }
}
void Silo::opera(Fabrica&, Celula*, Celula* celulaDestino) {
    if (numItens == 0 || itens == nullptr) return;
    if (itens[0]->foiMovidoNesteInstante()) return;
    bool entregue = false;
    if (celulaDestino != nullptr) {
        Maquina* vizinha = celulaDestino->getMaquina();
        if (vizinha != nullptr && vizinha->aceitaItem(itens[0])) {
            if (vizinha->recebeItem(itens[0])) {
                removerMaisAntigo();
                entregue = true;
            }
        }
    }
    if (!entregue) {
        int prob = getProbPerda();
        if (prob > 0 && (rand() % 100) < prob) {
            Item* perdido = removerMaisAntigo();
            delete perdido;
        }
    }
}