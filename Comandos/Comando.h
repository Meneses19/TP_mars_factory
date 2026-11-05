//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDO_H
#define TP_MARS_FACTORY_COMANDO_H

#include "../Fabrica/Fabrica.h"
#include <string>

using namespace std;

class Comando {
public:
    virtual ~Comando() = default;
    virtual bool executa(Fabrica* fabrica, const vector<string>& args) = 0;
};

#endif //TP_MARS_FACTORY_COMANDO_H
