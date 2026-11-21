#ifndef TP_MARS_FACTORY_SILO_H
#define TP_MARS_FACTORY_SILO_H

#include "Maquina.h"

class Silo : public Maquina {
private:
    Item** itens;
    int numItens;

    void limparItens();
    Item* removerMaisAntigo();

public:
    Silo();
    Silo(const Silo& outro);
    Silo& operator=(const Silo& outro);
    ~Silo() override;

    int getNumItens() const;

    char getCaracter() const override;
    std::string getNomeTipo() const override;
    std::string getInfoDetalhada(int maxItens = -1) const override;

    bool aceitaItem(const Item* item) const override;
    bool recebeItem(Item* item) override;
    void novoInstante() override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_SILO_H