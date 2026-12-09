#ifndef TP_MARS_FACTORY_OFICINA_H
#define TP_MARS_FACTORY_OFICINA_H

#include "Maquina.h"

using namespace std;
class Oficina : public Maquina {
private:
    int placasFerro;
    int silicioPuro;
    int agua;
    int tempoProducao;
    bool emProducao;
    bool recebeuNesteInstante;
    Item* kitPronto;
    int getDuracaoBase() const;
public:
    Oficina();
    Oficina(const Oficina& outro);
    Oficina& operator=(const Oficina& outro);
    ~Oficina() override;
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

#endif // TP_MARS_FACTORY_OFICINA_H