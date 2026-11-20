//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOSFABRICA_H
#define TP_MARS_FACTORY_COMANDOSFABRICA_H
#include "Comando.h"

class ComandoFabrica : public Comando {
public:
    string getNome() const override { return "fabrica"; }
    string getSintaxe() const override { return "fabrica <nl> <nc>"; }
    string getDescricao() const override {return "Cria uma nova fabrica com nl linhas e nc colunas.";}
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoCarrega : public Comando {
public:
    string getNome() const override { return "carrega"; }
    string getSintaxe() const override { return "carrega <nome-do-ficheiro>"; }
    string getDescricao() const override {
        return "Cria a fabrica a partir de um ficheiro de configuracao.";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};

class ComandoAvanca : public Comando {
public:
    string getNome() const override { return "avanca"; }
    string getSintaxe() const override { return "avanca [n]"; }
    string getDescricao() const override {
        return "Avanca 1 instante (ou n instantes) na simulacao.";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};

class ComandoEstado : public Comando {
public:
    string getNome() const override { return "estado"; }
    string getSintaxe() const override { return "estado"; }
    string getDescricao() const override {
        return "Mostra o estado detalhado da fabrica, maquinas e recursos.";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};

class ComandoLPosicao : public Comando {
public:
    string getNome() const override { return "lposicao"; }
    string getSintaxe() const override { return "lposicao <lc> [n]"; }
    string getDescricao() const override {
        return "Lista a informacao do terreno e maquina na posicao lc.";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};

class ComandoGrava : public Comando {
public:
    string getNome() const override { return "grava"; }
    string getSintaxe() const override { return "grava <nome>"; }
    string getDescricao() const override {
        return "Guarda uma copia do estado atual da fabrica em memoria (Entrega Final).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};

class ComandoRecupera : public Comando {
public:
    string getNome() const override { return "recupera"; }
    string getSintaxe() const override { return "recupera <nome>"; }
    string getDescricao() const override {
        return "Recupera um estado previamente gravado (Entrega Final).";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif //TP_MARS_FACTORY_COMANDOSFABRICA_H