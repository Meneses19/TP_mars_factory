//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_CRATERA_H
#define TP_MARS_FACTORY_CRATERA_H

#include "Terreno.h"
using namespace std;
class Cratera : public Terreno {
public:
    Cratera() = default;
    ~Cratera() override = default;
    Terreno* clone() const override { return new Cratera(*this); }
    char getCaracter() const override { return '#'; }
    bool aceitaMaquina() const override { return false; }
    string getDescricao() const override { return "Cratera"; }
};
#endif // TP_MARS_FACTORY_CRATERA_H