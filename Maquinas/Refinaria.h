//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_REFINARIA_H
#define TP_MARS_FACTORY_REFINARIA_H
#include "Maquina.h"
#include "../Utils/Settings.h"

class Refinaria : public Maquina {
public:
    Refinaria() { setCusto(Settings::refinaria_custo); }
    char getCaracter() const override { return 'R'; }
    void opera() override;
};
#endif //TP_MARS_FACTORY_REFINARIA_H