//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_SILO_H
#define TP_MARS_FACTORY_SILO_H
#include "Maquina.h"
#include "../Utils/Settings.h"

class Silo : public Maquina {
public:
    Silo() { setCusto(Settings::silo_custo); }
    char getCaracter() const override { return 'S'; }
    void opera() override;
};
#endif //TP_MARS_FACTORY_SILO_H