#include "Oficina.h"
#include "../Utils/Settings.h"
#include "../Items/Item.h"
#include "../Items/Kit.h"
#include "../Grelha/Celula.h"
#include <algorithm>
#include <sstream>

using namespace std;

Oficina::Oficina()
    : Maquina(Settings::oficina_custo),
      placasFerro(0),
      silicioPuro(0),
      agua(0),
      tempoProducao(0),
      emProducao(false),
      recebeuNesteInstante(false),
      kitPronto(nullptr) {}
Oficina::Oficina(const Oficina& outro)
    : Maquina(outro),
      placasFerro(outro.placasFerro),
      silicioPuro(outro.silicioPuro),
      agua(outro.agua),
      tempoProducao(outro.tempoProducao),
      emProducao(outro.emProducao),
      recebeuNesteInstante(outro.recebeuNesteInstante),
      kitPronto(outro.kitPronto != nullptr ? outro.kitPronto->clone() : nullptr) {}
Oficina& Oficina::operator=(const Oficina& outro) {
    if (this == &outro) return *this;
    Maquina::operator=(outro);
    delete kitPronto;
    placasFerro = outro.placasFerro;
    silicioPuro = outro.silicioPuro;
    agua = outro.agua;
    tempoProducao = outro.tempoProducao;
    emProducao = outro.emProducao;
    recebeuNesteInstante = outro.recebeuNesteInstante;
    kitPronto = (outro.kitPronto != nullptr) ? outro.kitPronto->clone() : nullptr;
    return *this;
}
Oficina::~Oficina() {
    delete kitPronto;
}
int Oficina::getDuracaoBase() const {
    int base = Settings::oficina_duracao -
               getNivelMelhoria() * Settings::oficina_melhoria_reducao_duracao;
    return max(Settings::maquina_duracao_minima, base);
}
Maquina* Oficina::clone() const { return new Oficina(*this); }
bool Oficina::podeMelhorar(string& erro) const {
    if (getNivelMelhoria() >= Settings::oficina_melhoria_max) {
        erro = "A Oficina ja atingiu o numero maximo de melhorias (" +
               to_string(Settings::oficina_melhoria_max) + ").";
        return false;
    }
    return true;
}
int Oficina::getCustoMelhoria() const {
    return Settings::oficina_melhoria_custo;
}
void Oficina::aplicarMelhoria() {
    incrementarNivelMelhoria();
}
char Oficina::getCaracter() const { return 'O'; }
string Oficina::getNomeTipo() const { return "Oficina"; }
string Oficina::getInfoDetalhada(int) const {
    int durEfetiva = getDuracaoEfetiva(getDuracaoBase());
    ostringstream oss;
    oss << "Tipo: Oficina | Saida: " << getDirecaoSaida()
        << " | Nivel: " << getNivelMelhoria()
        << " | Duracao: " << durEfetiva
        << " | Engenheiros: " << getNumEngenheiros()
        << " | Stock: p=" << placasFerro << "/" << Settings::oficina_receita_placas_ferro
        << ", i=" << silicioPuro << "/" << Settings::oficina_receita_silicio_puro
        << ", a=" << agua << "/" << Settings::oficina_receita_agua;
    if (kitPronto != nullptr) {
        oss << " | Kit pronto";
    } else if (emProducao) {
        oss << " | A produzir (" << tempoProducao << "/" << durEfetiva << ")";
    }
    return oss.str();
}
bool Oficina::aceitaItem(const Item* item) const {
    if (item == nullptr || emProducao || kitPronto != nullptr) return false;
    char c = item->getCaracter();
    if (c == 'p') return placasFerro < Settings::oficina_receita_placas_ferro;
    if (c == 'i') return silicioPuro < Settings::oficina_receita_silicio_puro;
    if (c == 'a') return agua < Settings::oficina_receita_agua;
    return false;
}
bool Oficina::recebeItem(Item* item) {
    if (!aceitaItem(item)) return false;
    char c = item->getCaracter();
    if (c == 'p') placasFerro++;
    else if (c == 'i') silicioPuro++;
    else if (c == 'a') agua++;
    delete item;
    recebeuNesteInstante = true;
    return true;
}
void Oficina::novoInstante() {
    recebeuNesteInstante = false;
    if (kitPronto != nullptr) {
        kitPronto->setMovidoNesteInstante(false);
    }
}
void Oficina::opera(Fabrica&, Celula*, Celula* celulaDestino) {
    if (kitPronto != nullptr) {
        if (!kitPronto->foiMovidoNesteInstante() && celulaDestino != nullptr) {
            Maquina* vizinha = celulaDestino->getMaquina();
            if (vizinha != nullptr && vizinha->aceitaItem(kitPronto)) {
                if (vizinha->recebeItem(kitPronto)) {
                    kitPronto = nullptr;
                }
            }
        }
        return;
    }
    int duracaoEfetiva = getDuracaoEfetiva(getDuracaoBase());
    if (emProducao) {
        tempoProducao++;
        if (tempoProducao >= duracaoEfetiva) {
            emProducao = false;
            tempoProducao = 0;
            kitPronto = new Kit();
            kitPronto->setMovidoNesteInstante(true);
        }
        return;
    }
    if (!recebeuNesteInstante &&
        placasFerro == Settings::oficina_receita_placas_ferro &&
        silicioPuro == Settings::oficina_receita_silicio_puro &&
        agua == Settings::oficina_receita_agua) {
        placasFerro = 0;
        silicioPuro = 0;
        agua = 0;
        emProducao = true;
        tempoProducao = 1;
        if (tempoProducao >= duracaoEfetiva) {
            emProducao = false;
            tempoProducao = 0;
            kitPronto = new Kit();
            kitPronto->setMovidoNesteInstante(true);
        }
    }
}