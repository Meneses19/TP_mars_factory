#ifndef TP_MARS_FACTORY_PERFURADORA_H
#define TP_MARS_FACTORY_PERFURADORA_H

#include "Maquina.h"
using namespace std;
class Perfuradora : public Maquina {
private:
    Item* itemArmazenado;
    int tempoExtracao;

    int getProbPerda() const;
public:
    Perfuradora();
    Perfuradora(const Perfuradora& outro);
    Perfuradora& operator=(const Perfuradora& outro);
    ~Perfuradora() override;
    Maquina* clone() const override;
    bool podeMelhorar(string& erro) const override;
    int getCustoMelhoria() const override;
    void aplicarMelhoria() override;
    char getCaracter() const override;
    string getNomeTipo() const override;
    string getInfoDetalhada(int maxItens = -1) const override;
    void novoInstante() override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_PERFURADORA_H