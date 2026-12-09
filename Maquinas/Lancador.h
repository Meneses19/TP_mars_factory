#ifndef TP_MARS_FACTORY_LANCADOR_H
#define TP_MARS_FACTORY_LANCADOR_H

#include "Maquina.h"

using namespace std;
class Lancador : public Maquina {
private:
    Item* itemAtual;
    int tempoRecarga;
    int getProbPerda() const;
public:
    Lancador();
    Lancador(const Lancador& outro);
    Lancador& operator=(const Lancador& outro);
    ~Lancador() override;
    Maquina* clone() const override;
    bool podeMelhorar(string& erro) const override;
    int getCustoMelhoria() const override;
    void aplicarMelhoria() override;
    char getCaracter() const override;
    string getNomeTipo() const override;
    string getInfoDetalhada(int maxItens = -1) const override;
    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    void novoInstante() override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_LANCADOR_H