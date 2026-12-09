//
// Created by guilh on 16/10/2026.
//
// Comandos/ComandosFabrica.cpp
#include "ComandosFabrica.h"
#include "../Fabrica/Fabrica.h"
#include "../Utils/Settings.h"
#include "../Utils/Simulador.h"
#include <iostream>

using namespace std;
bool ComandoFabrica::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 3) {
        cout << "Erro: Faltam argumentos. Uso correto: fabrica <linhas> <colunas>\n";
        return true;
    }
    if (fabrica.estaCriada()) {
        cout << "Erro: A fabrica ja foi criada.\n";
        return true;
    }
    int nl = 0;
    int nc = 0;
    if (!Comando::lerInteiro(args[1], nl) || !Comando::lerInteiro(args[2], nc)) {
        cout << "Erro: As dimensoes tem de ser numeros inteiros.\n";
        return true;
    }
    if (nl < 1 || nl > Settings::fabrica_max_linhas ||
        nc < 1 || nc > Settings::fabrica_max_colunas) {
        cout << "Erro: Dimensoes invalidas. Use valores entre 1 e "
             << Settings::fabrica_max_linhas << "x"
             << Settings::fabrica_max_colunas << ".\n";
        return true;
    }
    if (fabrica.criar(nl, nc)) {
        cout << "Fabrica criada com " << nl << "x" << nc << ".\n";
    }
    return true;
}
bool ComandoCarrega::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    string erro;
    if (fabrica.carregarDeFicheiro(args[1], erro)) {
        cout << "Fabrica carregada de '" << args[1] << "'.\n";
    } else {
        cout << "Erro: " << erro << '\n';
    }
    return true;
}
bool ComandoAvanca::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() > 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int n = 1;
    if (args.size() == 2) {
        if (!Comando::lerInteiro(args[1], n) || n < 1) {
            cout << "Erro: O numero de instantes tem de ser um inteiro >= 1.\n";
            return true;
        }
    }
    fabrica.avancarInstantes(n);
    cout << "Simulacao avancou " << n << " instante(s).\n";
    return true;
}
bool ComandoEstado::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 1) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    cout << fabrica.obterEstado();
    return true;
}
bool ComandoLPosicao::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() < 2 || args.size() > 3) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    int l = 0;
    int c = 0;
    if (!Comando::lerCoordenadas(args[1], l, c)) {
        cout << "Erro: Coordenadas invalidas (use duas letras, ex: AB).\n";
        return true;
    }
    int raio = 0;
    if (args.size() == 3) {
        if (!Comando::lerInteiro(args[2], raio) || raio < 0) {
            cout << "Erro: O parametro n tem de ser um inteiro >= 0.\n";
            return true;
        }
    }
    cout << fabrica.obterInfoPosicao(l, c, raio);
    return true;
}
bool ComandoGrava::executa(Fabrica&, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    simulador.gravarEstado(args[1]);
    cout << "Estado atual gravado em memoria com o nome '" << args[1] << "'.\n";
    return true;
}
bool ComandoRecupera::executa(Fabrica&, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    if (simulador.recuperarEstado(args[1])) {
        cout << "Estado '" << args[1] << "' recuperado com sucesso (engenheiros libertados).\n";
    } else {
        cout << "Erro: Nao existe nenhuma gravacao com o nome '" << args[1] << "'.\n";
    }
    return true;
}