//
// Created by guilh on 16/10/2026.
//
#include "ComandosEngenheiros.h"
#include "../Fabrica/Fabrica.h"
#include <iostream>

bool ComandoContrata::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 1) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    cout << "Comando 'contrata' validado (funcionalidade ativa apenas na Entrega Final).\n";
    return true;
}
bool ComandoAtribui::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 3) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int id = 0;
    if (!Comando::lerInteiro(args[1], id) || id < 1) {
        cout << "Erro: O identificador do engenheiro tem de ser um inteiro >= 1.\n";
        return true;
    }
    int l = 0;
    int c = 0;
    if (!Comando::lerCoordenadas(args[2], l, c)) {
        cout << "Erro: Coordenadas invalidas (ex: AB).\n";
        return true;
    }
    if (fabrica.getCelula(l, c) == nullptr) {
        cout << "Erro: Posicao fora dos limites da fabrica.\n";
        return true;
    }
    cout << "Comando 'atribui' validado (funcionalidade ativa apenas na Entrega Final).\n";
    return true;
}
bool ComandoDespede::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int id = 0;
    if (!Comando::lerInteiro(args[1], id) || id < 1) {
        cout << "Erro: O identificador do engenheiro tem de ser um inteiro >= 1.\n";
        return true;
    }
    cout << "Comando 'despede' validado (funcionalidade ativa apenas na Entrega Final).\n";
    return true;
}