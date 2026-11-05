//
// Created by guilh on 16/10/2026.
//

#include "ComandosFabrica.h"
#include <iostream>
/*
bool ComandoFabrica::executa(Fabrica* fabrica, const vector<string>& args) {
    // args[0] = "fabrica", args[1] = linhas, args[2] = colunas
    if (args.size() < 3) {
        cout << "Erro: Faltam argumentos. Uso correto: fabrica <linhas> <colunas>\n";
        return true;
    }
    try {
        int l = stoi(args[1]);
        int c = stoi(args[2]);
        if (l < 5 || c < 5 || l > 26 || c > 26) {
            cout << "Erro: Dimensoes invalidas. Usa valores entre 5 e 26.\n";
        } else {
            fabrica->redimensionar(l, c);
            cout << "Fabrica criada com " << l << "x" << c << " com sucesso!\n";
        }
    } catch (...) {
        cout << "Erro: As dimensoes tem de ser numeros inteiros.\n";
    }
    cout << "Prime ENTER para continuar...";
    cin.clear();
    cin.ignore(10000, '\n');
    return true; // Mantém o simulador a correr
}*/