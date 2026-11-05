//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOSFABRICA_H
#define TP_MARS_FACTORY_COMANDOSFABRICA_H
#include "Comando.h"
#include <vector>
#include <string>

using namespace std;

class ComandoFabrica : public Comando {
public:
    bool executa(Fabrica* fabrica, const vector<string>& args) override;
};
#endif //TP_MARS_FACTORY_COMANDOSFABRICA_H