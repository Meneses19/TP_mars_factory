// Maquinas/Transportador.h
#ifndef TP_MARS_FACTORY_TRANSPORTADOR_H
#define TP_MARS_FACTORY_TRANSPORTADOR_H

#include "Maquina.h"

using namespace std;

class Transportador : public Maquina {
private:
    Item* itemAtual;
public:
    Transportador();
    Transportador(const Transportador& outro);
    Transportador& operator=(const Transportador& outro);
    ~Transportador() override;
    Maquina* clone() const override;
    char getCaracter() const override;
    string getNomeTipo() const override;
    string getInfoDetalhada(int maxItens = -1) const override;
    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    void novoInstante() override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_TRANSPORTADOR_H