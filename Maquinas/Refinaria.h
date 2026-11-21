
#ifndef TP_MARS_FACTORY_REFINARIA_H
#define TP_MARS_FACTORY_REFINARIA_H

#include "Maquina.h"

class Refinaria : public Maquina {
public:
    Refinaria();
    char getCaracter() const override;
    std::string getNomeTipo() const override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_REFINARIA_H