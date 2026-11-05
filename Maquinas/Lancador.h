//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_LANCADOR_H
#define TP_MARS_FACTORY_LANCADOR_H
#include "Maquina.h"
#include "../Utils/Settings.h"

class Lancador : public Maquina {
public:
    Lancador() { setCusto(Settings::lancador_custo); }
    char getCaracter() const override { return 'L'; }
    void opera() override;
};
#endif //TP_MARS_FACTORY_LANCADOR_H