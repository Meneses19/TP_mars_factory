//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_TRANSPORTADOR_H
#define TP_MARS_FACTORY_TRANSPORTADOR_H
#include "Maquina.h"
#include "../Utils/Settings.h"

class Transportador : public Maquina {
public:
    Transportador() { setCusto(Settings::transportador_custo); }
    char getCaracter() const override {
        // A lógica real dependerá de estar vazio ou com item
        switch(getDirecaoSaida()) {
            case 'c': return '^';
            case 'b': return 'v';
            case 'e': return '<';
            case 'd': return '>';
            default: return '?';
        }
    }
    void opera() override;
};
#endif //TP_MARS_FACTORY_TRANSPORTADOR_H