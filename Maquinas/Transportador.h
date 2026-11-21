// Maquinas/Transportador.h
#ifndef TP_MARS_FACTORY_TRANSPORTADOR_H
#define TP_MARS_FACTORY_TRANSPORTADOR_H

#include "Maquina.h"

class Transportador : public Maquina {
public:
    Transportador();
    char getCaracter() const override;
    std::string getNomeTipo() const override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_TRANSPORTADOR_H