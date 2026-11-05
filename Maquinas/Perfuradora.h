//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_PERFURADORA_H
#define TP_MARS_FACTORY_PERFURADORA_H
#include "Maquina.h"
#include "../Utils/Settings.h"

using namespace std;
class Perfuradora : public Maquina {
public:
    Perfuradora() { setCusto(Settings::perfuradora_custo); }
    char getCaracter() const override { return 'P'; }
    void opera() override;
};
#endif //TP_MARS_FACTORY_PERFURADORA_H