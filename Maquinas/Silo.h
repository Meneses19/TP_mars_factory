#ifndef TP_MARS_FACTORY_SILO_H
#define TP_MARS_FACTORY_SILO_H

#include "Maquina.h"

using namespace std;
class Silo : public Maquina {
private:
    Item** itens;
    int numItens;
    void limparItens();
    Item* removerMaisAntigo();
    int getProbPerda() const;
public:
    Silo();
    Silo(const Silo& outro);
    Silo& operator=(const Silo& outro);
    ~Silo() override;
    int getNumItens() const;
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

#endif // TP_MARS_FACTORY_SILO_H