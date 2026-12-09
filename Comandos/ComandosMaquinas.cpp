//
// Created by guilh on 16/10/2026.
//
// Comandos/ComandosMaquinas.cpp
#include "ComandosMaquinas.h"
#include "../Fabrica/Fabrica.h"
#include <cctype>
#include <iostream>

using namespace std;
bool ComandoCompra::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 4) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    if (args[1].size() != 1) {
        cout << "Erro: Tipo de maquina invalido (use p, t, r, o, s ou l).\n";
        return true;
    }
    char tipo = static_cast<char>(toupper(static_cast<unsigned char>(args[1][0])));
    if (tipo != 'P' && tipo != 'T' && tipo != 'R' &&
        tipo != 'O' && tipo != 'S' && tipo != 'L') {
        cout << "Erro: Tipo de maquina invalido (use p, t, r, o, s ou l).\n";
        return true;
    }
    int l = 0;
    int c = 0;
    if (!Comando::lerCoordenadas(args[2], l, c)) {
        cout << "Erro: Coordenadas invalidas (ex: AB).\n";
        return true;
    }
    char dir = ' ';
    if (!Comando::lerDirecao(args[3], dir)) {
        cout << "Erro: Direcao invalida (use c, b, e ou d).\n";
        return true;
    }
    string erro;
    if (fabrica.comprarMaquina(tipo, l, c, dir, erro)) {
        cout << "Maquina '" << tipo << "' colocada em " << args[2] << ".\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
    return true;
}
bool ComandoVende::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int l = 0;
    int c = 0;
    if (!Comando::lerCoordenadas(args[1], l, c)) {
        cout << "Erro: Coordenadas invalidas (ex: AB).\n";
        return true;
    }
    int valorRecebido = 0;
    string erro;
    if (fabrica.venderMaquina(l, c, valorRecebido, erro)) {
        cout << "Maquina vendida por " << valorRecebido << " creditos.\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
    return true;
}
bool ComandoRoda::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 3) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int l = 0;
    int c = 0;
    if (!Comando::lerCoordenadas(args[1], l, c)) {
        cout << "Erro: Coordenadas invalidas (ex: AB).\n";
        return true;
    }
    char dir = ' ';
    if (!Comando::lerDirecao(args[2], dir)) {
        cout << "Erro: Direcao invalida (use c, b, e ou d).\n";
        return true;
    }
    string erro;
    if (fabrica.rodarMaquina(l, c, dir, erro)) {
        cout << "Maquina em " << args[1] << " rodada para '" << dir << "'.\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
    return true;
}
bool ComandoMelhora::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int l = 0;
    int c = 0;
    if (!Comando::lerCoordenadas(args[1], l, c)) {
        cout << "Erro: Coordenadas invalidas (ex: AB).\n";
        return true;
    }
    int custoPago = 0;
    string erro;
    if (fabrica.melhorarMaquina(l, c, custoPago, erro)) {
        cout << "Maquina em " << args[1] << " melhorada por " << custoPago << " creditos.\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
    return true;
}