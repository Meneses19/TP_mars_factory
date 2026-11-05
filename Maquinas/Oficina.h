//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_OFICINA_H
#define TP_MARS_FACTORY_OFICINA_H
#include "Maquina.h"
#include "../Utils/Settings.h"

class Oficina : public Maquina {
public:
    Oficina() { setCusto(Settings::oficina_custo); }
    char getCaracter() const override { return 'O'; }
    void opera() override;
};
#endif //TP_MARS_FACTORY_OFICINA_H