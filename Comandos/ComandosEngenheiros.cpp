//
// Created by guilh on 16/10/2026.
//
#include "ComandosEngenheiros.h"
#include "../Fabrica/Fabrica.h"
#include "../Utils/Settings.h"
#include <iostream>

bool ComandoContrata::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int idCriado = 0;
    string erro;
    if (fabrica.contratarEngenheiro(args[1], idCriado, erro)) {
        cout << "Engenheiro '" << args[1] << "' contratado com ID " << idCriado
             << " (custo: " << Settings::engenheiro_custo_contratacao
             << " creditos, salario: " << Settings::engenheiro_salario << "/instante).\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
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
    string erro;
    if (fabrica.atribuirEngenheiro(id, l, c, erro)) {
        cout << "Engenheiro #" << id << " atribuido a maquina em " << args[2] << ".\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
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
    string erro;
    if (fabrica.despedirEngenheiro(id, erro)) {
        cout << "Engenheiro #" << id << " despedido.\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
    return true;
}