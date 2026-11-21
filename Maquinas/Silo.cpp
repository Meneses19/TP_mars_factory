
#include "Silo.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Grelha/Celula.h"

#include <cstdlib>
#include <sstream>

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
    if (this == &outro) {
        return *this;
    }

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
    if (numItens <= 0 || itens == nullptr) {
        return nullptr;
    }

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

int Silo::getNumItens() const { return numItens; }

char Silo::getCaracter() const { return 'S'; }

std::string Silo::getNomeTipo() const { return "Silo"; }

std::string Silo::getInfoDetalhada(int maxItens) const {
    std::ostringstream oss;
    oss << "Tipo: Silo | Saida: " << getDirecaoSaida()
        << " | Prob. perda: " << Settings::silo_prob_perda << "%"
        << " | Itens (" << numItens << "): ";

    if (numItens == 0) {
        oss << "vazio";
        return oss.str();
    }

    int limite = (maxItens > 0 && maxItens < numItens) ? maxItens : numItens;
    for (int i = 0; i < limite; ++i) {
        if (i > 0) {
            oss << ", ";
        }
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
    if (item == nullptr) {
        return false;
    }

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
    if (numItens == 0 || itens == nullptr) {
        return;
    }

    // Se o item mais antigo acabou de entrar neste instante, espera pelo proximo
    if (itens[0]->foiMovidoNesteInstante()) {
        return;
    }

    // 1. Tentar entregar o item mais antigo a maquina vizinha
    bool entregue = false;
    if (celulaDestino != nullptr) {
        Maquina* vizinha = celulaDestino->getMaquina();
        if (vizinha != nullptr && vizinha->aceitaItem(itens[0])) {
            if (vizinha->recebeItem(itens[0])) {
                removerMaisAntigo(); // Posse transferida sem apagar o item
                entregue = true;
            }
        }
    }

    // 2. Se nao conseguiu entregar, aplica a probabilidade de perda
    if (!entregue) {
        int prob = Settings::silo_prob_perda;
        if (prob > 0 && (std::rand() % 100) < prob) {
            Item* perdido = removerMaisAntigo();
            delete perdido;
        }
    }
}