#ifndef TP_MARS_FACTORY_OFICINA_H
#define TP_MARS_FACTORY_OFICINA_H

#include "Maquina.h"

class Oficina : public Maquina {
public:
    Oficina();
    char getCaracter() const override;
    std::string getNomeTipo() const override;
    void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) override;
};

#endif // TP_MARS_FACTORY_OFICINA_H