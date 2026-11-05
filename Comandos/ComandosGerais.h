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
    bool executa(Fabrica* fabrica, const vector<string>& args) override;
};
class ComandoAjuda : public Comando {
public:
    bool executa(Fabrica* fabrica, const vector<string>& args) override;
};

#endif //TP_MARS_FACTORY_COMANDOS_GERAIS_H
