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

    // Método puro que cada comando específico terá de implementar.
    // Recebe a fábrica por referência para a poder alterar.
    virtual bool executar(Fabrica& fabrica) = 0;
};

#endif //TP_MARS_FACTORY_COMANDO_H
