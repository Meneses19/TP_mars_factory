//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOS_GERAIS_H
#define TP_MARS_FACTORY_COMANDOS_GERAIS_H

#include "Comando.h"
#include <iostream>
class Simulador;

class ComandoFim : public Comando {
public:
    string getNome() const override { return "fim"; }
    string getSintaxe() const override { return "fim"; }
    string getDescricao() const override { return "Encerra o simulador."; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoAjuda : public Comando {
private:
    const vector<Comando*>& comandosDisponiveis;
public:
    explicit ComandoAjuda(const vector<Comando*>& comandos)
        : comandosDisponiveis(comandos) {}

    string getNome() const override { return "ajuda"; }
    string getSintaxe() const override { return "ajuda [comando]"; }
    string getDescricao() const override {return "Lista os comandos disponiveis ou mostra ajuda detalhada de um comando.";}
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoExecuta : public Comando {
private:
    Simulador& simulador;
public:
    explicit ComandoExecuta(Simulador& sim) : simulador(sim) {}
    string getNome() const override { return "executa"; }
    string getSintaxe() const override { return "executa <nome-do-ficheiro>"; }
    string getDescricao() const override {
        return "Le e executa comandos a partir de um ficheiro de texto.";
    }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};

#endif //TP_MARS_FACTORY_COMANDOS_GERAIS_H
