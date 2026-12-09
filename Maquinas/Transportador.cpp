#include "Transportador.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Grelha/Celula.h"
#include <sstream>

using namespace std;
Transportador::Transportador()
    : Maquina(Settings::transportador_custo), itemAtual(nullptr) {}
Transportador::Transportador(const Transportador& outro)
    : Maquina(outro),
      itemAtual(outro.itemAtual != nullptr ? outro.itemAtual->clone() : nullptr) {}
Transportador& Transportador::operator=(const Transportador& outro) {
    if (this == &outro) return *this;
    Maquina::operator=(outro);
    delete itemAtual;
    itemAtual = (outro.itemAtual != nullptr) ? outro.itemAtual->clone() : nullptr;
    return *this;
}
Transportador::~Transportador() {
    delete itemAtual;
}
Maquina* Transportador::clone() const { return new Transportador(*this); }
char Transportador::getCaracter() const {
    switch (getDirecaoSaida()) {
        case 'c': return '^';
        case 'b': return 'v';
        case 'e': return '<';
        case 'd': return '>';
        default:  return '?';
    }
}
string Transportador::getNomeTipo() const { return "Transportador"; }
string Transportador::getInfoDetalhada(int) const {
    ostringstream oss;
    oss << "Tipo: Transportador | Saida: " << getDirecaoSaida()
        << " | Engenheiros: " << getNumEngenheiros()
        << " | Item: ";
    if (itemAtual != nullptr) {
        oss << itemAtual->getNome() << " (" << itemAtual->getCaracter() << ")";
    } else {
        oss << "vazio";
    }
    return oss.str();
}
bool Transportador::aceitaItem(const Item* item) const {
    return item != nullptr && itemAtual == nullptr;
}
bool Transportador::recebeItem(Item* item) {
    if (!aceitaItem(item)) return false;
    itemAtual = item;
    itemAtual->setMovidoNesteInstante(true);
    return true;
}
void Transportador::novoInstante() {
    if (itemAtual != nullptr) {
        itemAtual->setMovidoNesteInstante(false);
    }
}
void Transportador::opera(Fabrica&, Celula*, Celula* celulaDestino) {
    if (itemAtual == nullptr || itemAtual->foiMovidoNesteInstante()) {
        return;
    }
    if (celulaDestino != nullptr) {
        Maquina* vizinha = celulaDestino->getMaquina();
        if (vizinha != nullptr && vizinha->aceitaItem(itemAtual)) {
            if (vizinha->recebeItem(itemAtual)) {
                itemAtual = nullptr;
            }
        }
    }
}