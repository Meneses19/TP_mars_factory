//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOS_GERAIS_H
#define TP_MARS_FACTORY_COMANDOS_GERAIS_H

#include "Comando.h"
#include <iostream>

using namespace std;

class ComandoFim : public Comando {
public:
    // Retornamos um booleano para avisar o main() se o programa deve continuar a correr
    bool executar(Fabrica& fabrica) override;
};

class ComandoAjuda : public Comando {
public:
    bool executar(Fabrica& fabrica) override;
};

#endif //TP_MARS_FACTORY_COMANDOS_GERAIS_H
