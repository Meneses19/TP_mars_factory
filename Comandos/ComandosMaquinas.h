//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOSMAQUINAS_H
#define TP_MARS_FACTORY_COMANDOSMAQUINAS_H

#include "Comando.h"

class ComandoCompra : public Comando {
public:
    string getNome() const override { return "compra"; }
    string getSintaxe() const override { return "compra <tipo> <lc> <dir>"; }
    string getDescricao() const override {return "Compra uma maquina (P, T, R, O, S, L) na posicao lc com direcao dir (c, b, e, d).";}
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoVende : public Comando {
public:
    string getNome() const override { return "vende"; }
    string getSintaxe() const override { return "vende <lc>"; }
    string getDescricao() const override {
        return "Vende a maquina na posicao lc recuperando parte do custo.";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoRoda : public Comando {
public:
    string getNome() const override { return "roda"; }
    string getSintaxe() const override { return "roda <lc> <dir>"; }
    string getDescricao() const override {
        return "Altera a direcao de saida da maquina na posicao lc (c, b, e, d).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoMelhora : public Comando {
public:
    string getNome() const override { return "melhora"; }
    string getSintaxe() const override { return "melhora <lc>"; }
    string getDescricao() const override {
        return "Melhora a maquina na posicao lc (Entrega Final).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif //TP_MARS_FACTORY_COMANDOSMAQUINAS_H