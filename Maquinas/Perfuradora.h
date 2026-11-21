
#ifndef TP_MARS_FACTORY_PERFURADORA_H
#define TP_MARS_FACTORY_PERFURADORA_H

#include "Maquina.h"

class Perfuradora : public Maquina {
public:
    Perfuradora();
    char getCaracter() const override;
    std::string getNomeTipo() const override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_PERFURADORA_H