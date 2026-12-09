#include "Refinaria.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Grelha/Celula.h"
#include <sstream>

using namespace std;
Refinaria::Refinaria()
    : Maquina(Settings::refinaria_custo), itemAtual(nullptr), tempoProcessamento(0), pronto(false) {}
Refinaria::Refinaria(const Refinaria& outro)
    : Maquina(outro),
      itemAtual(outro.itemAtual != nullptr ? outro.itemAtual->clone() : nullptr),
      tempoProcessamento(outro.tempoProcessamento),
      pronto(outro.pronto) {}
Refinaria& Refinaria::operator=(const Refinaria& outro) {
    if (this == &outro) return *this;
    Maquina::operator=(outro);
    delete itemAtual;
    itemAtual = (outro.itemAtual != nullptr) ? outro.itemAtual->clone() : nullptr;
    tempoProcessamento = outro.tempoProcessamento;
    pronto = outro.pronto;
    return *this;
}
Refinaria::~Refinaria() {
    delete itemAtual;
}
Maquina* Refinaria::clone() const { return new Refinaria(*this); }
char Refinaria::getCaracter() const { return 'R'; }
string Refinaria::getNomeTipo() const { return "Refinaria"; }
string Refinaria::getInfoDetalhada(int) const {
    ostringstream oss;
    oss << "Tipo: Refinaria | Saida: " << getDirecaoSaida()
        << " | Duracao: " << getDuracaoEfetiva(Settings::refinaria_duracao)
        << " | Engenheiros: " << getNumEngenheiros()
        << " | Estado: ";
    if (itemAtual == nullptr) {
        oss << "vazia";
    } else if (pronto) {
        oss << "pronto (" << itemAtual->getNome() << ")";
    } else {
        oss << "a refinar " << itemAtual->getNome()
            << " (" << tempoProcessamento << "/" << getDuracaoEfetiva(Settings::refinaria_duracao) << ")";
    }
    return oss.str();
}
bool Refinaria::aceitaItem(const Item* item) const {
    if (item == nullptr || itemAtual != nullptr) return false;
    char c = item->getCaracter();
    return c == 'f' || c == 'S' || c == 'g';
}
bool Refinaria::recebeItem(Item* item) {
    if (!aceitaItem(item)) return false;
    itemAtual = item;
    tempoProcessamento = 0;
    pronto = false;
    itemAtual->setMovidoNesteInstante(true);
    return true;
}
void Refinaria::novoInstante() {
    if (itemAtual != nullptr) {
        itemAtual->setMovidoNesteInstante(false);
    }
}
void Refinaria::opera(Fabrica&, Celula*, Celula* celulaDestino) {
    if (itemAtual == nullptr || itemAtual->foiMovidoNesteInstante()) {
        return;
    }
    if (!pronto) {
        tempoProcessamento++;
        int duracaoEfetiva = getDuracaoEfetiva(Settings::refinaria_duracao);
        if (tempoProcessamento >= duracaoEfetiva) {
            Item* transformado = itemAtual->transforma();
            if (transformado != nullptr) {
                delete itemAtual;
                itemAtual = transformado;
                pronto = true;
                itemAtual->setMovidoNesteInstante(true);
            }
        }
        return;
    }
    if (celulaDestino != nullptr) {
        Maquina* vizinha = celulaDestino->getMaquina();
        if (vizinha != nullptr && vizinha->aceitaItem(itemAtual)) {
            if (vizinha->recebeItem(itemAtual)) {
                itemAtual = nullptr;
                pronto = false;
                tempoProcessamento = 0;
            }
        }
    }
}