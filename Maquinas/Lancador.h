
#ifndef TP_MARS_FACTORY_LANCADOR_H
#define TP_MARS_FACTORY_LANCADOR_H

#include "Maquina.h"

class Lancador : public Maquina {
public:
    Lancador();
    char getCaracter() const override;
    std::string getNomeTipo() const override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_LANCADOR_H