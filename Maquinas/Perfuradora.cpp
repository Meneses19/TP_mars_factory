#include "Perfuradora.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Grelha/Celula.h"
#include "../Grelha/Deposito.h"
#include <algorithm>
#include <cstdlib>
#include <sstream>

using namespace std;
Perfuradora::Perfuradora()
    : Maquina(Settings::perfuradora_custo), itemArmazenado(nullptr), tempoExtracao(0) {}
Perfuradora::Perfuradora(const Perfuradora& outro)
    : Maquina(outro),
      itemArmazenado(outro.itemArmazenado != nullptr ? outro.itemArmazenado->clone() : nullptr),
      tempoExtracao(outro.tempoExtracao) {}
Perfuradora& Perfuradora::operator=(const Perfuradora& outro) {
    if (this == &outro) return *this;
    Maquina::operator=(outro);
    delete itemArmazenado;
    itemArmazenado = (outro.itemArmazenado != nullptr) ? outro.itemArmazenado->clone() : nullptr;
    tempoExtracao = outro.tempoExtracao;
    return *this;
}
Perfuradora::~Perfuradora() {
    delete itemArmazenado;
}
int Perfuradora::getProbPerda() const {
    int prob = Settings::perfuradora_prob_perda -
               getNivelMelhoria() * Settings::perfuradora_melhoria_reducao_prob;
    return max(0, prob);
}
Maquina* Perfuradora::clone() const { return new Perfuradora(*this); }
bool Perfuradora::podeMelhorar(string& erro) const {
    if (getProbPerda() <= 0) {
        erro = "A Perfuradora ja atingiu a probabilidade minima de perda (0%).";
        return false;
    }
    return true;
}
int Perfuradora::getCustoMelhoria() const {
    return Settings::perfuradora_melhoria_custo;
}
void Perfuradora::aplicarMelhoria() {
    incrementarNivelMelhoria();
}
char Perfuradora::getCaracter() const { return 'P'; }
string Perfuradora::getNomeTipo() const { return "Perfuradora"; }
string Perfuradora::getInfoDetalhada(int) const {
    ostringstream oss;
    oss << "Tipo: Perfuradora | Saida: " << getDirecaoSaida()
        << " | Periodo: " << getDuracaoEfetiva(Settings::perfuradora_periodo)
        << " | Prob. perda: " << getProbPerda() << "%"
        << " | Engenheiros: " << getNumEngenheiros()
        << " | Buffer: ";
    if (itemArmazenado != nullptr) {
        oss << itemArmazenado->getNome() << " (" << itemArmazenado->getCaracter() << ")";
    } else {
        oss << "vazio";
    }
    return oss.str();
}
void Perfuradora::novoInstante() {
    if (itemArmazenado != nullptr) {
        itemArmazenado->setMovidoNesteInstante(false);
    }
}
void Perfuradora::opera(Fabrica&, Celula* celulaAtual, Celula* celulaDestino) {
    if (itemArmazenado != nullptr && !itemArmazenado->foiMovidoNesteInstante()) {
        if (celulaDestino != nullptr) {
            Maquina* vizinha = celulaDestino->getMaquina();
            if (vizinha != nullptr && vizinha->aceitaItem(itemArmazenado)) {
                if (vizinha->recebeItem(itemArmazenado)) {
                    itemArmazenado = nullptr;
                }
            }
        }
    }
    if (itemArmazenado != nullptr || celulaAtual == nullptr) {
        return;
    }
    Deposito* dep = dynamic_cast<Deposito*>(celulaAtual->getTerreno());
    if (dep == nullptr || dep->getQuantidade() <= 0) {
        tempoExtracao = 0;
        return;
    }
    tempoExtracao++;
    int periodoEfetivo = getDuracaoEfetiva(Settings::perfuradora_periodo);
    if (tempoExtracao >= periodoEfetivo) {
        tempoExtracao = 0;
        Item* extraido = dep->clonarMateriaPrima();
        dep->extrair();
        if (extraido != nullptr) {
            int prob = getProbPerda();
            if (prob > 0 && (rand() % 100) < prob) {
                delete extraido;
            } else {
                extraido->setMovidoNesteInstante(true);
                itemArmazenado = extraido;
            }
        }
    }
}