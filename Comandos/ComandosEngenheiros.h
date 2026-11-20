//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOSENGENHEIROS_H
#define TP_MARS_FACTORY_COMANDOSENGENHEIROS_H

#include "Comando.h"

class ComandoContrata : public Comando {
public:
    string getNome() const override { return "contrata"; }
    string getSintaxe() const override { return "contrata"; }
    string getDescricao() const override {
        return "Contrata um novo engenheiro (Entrega Final).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoAtribui : public Comando {
public:
    string getNome() const override { return "atribui"; }
    string getSintaxe() const override { return "atribui <id> <lc>"; }
    string getDescricao() const override {
        return "Atribui o engenheiro id a maquina na posicao lc (Entrega Final).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoDespede : public Comando {
public:
    string getNome() const override { return "despede"; }
    string getSintaxe() const override { return "despede <id>"; }
    string getDescricao() const override {
        return "Despede o engenheiro id (Entrega Final).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif //TP_MARS_FACTORY_COMANDOSENGENHEIROS_H