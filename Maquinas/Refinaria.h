#ifndef TP_MARS_FACTORY_REFINARIA_H
#define TP_MARS_FACTORY_REFINARIA_H

#include "Maquina.h"

using namespace std;
class Refinaria : public Maquina {
private:
    Item* itemAtual;
    int tempoProcessamento;
    bool pronto;
public:
    Refinaria();
    Refinaria(const Refinaria& outro);
    Refinaria& operator=(const Refinaria& outro);
    ~Refinaria() override;
    Maquina* clone() const override;
    char getCaracter() const override;
    string getNomeTipo() const override;
    string getInfoDetalhada(int maxItens = -1) const override;
    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    void novoInstante() override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_REFINARIA_H