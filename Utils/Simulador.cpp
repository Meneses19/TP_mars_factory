//
// Created by guilh on 16/10/2026.
//
#include "Simulador.h"
#include "../Fabrica/Fabrica.h"
#include "Ecra.h"
#include "../Comandos/ComandosGerais.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include "../Comandos/ComandosFabrica.h"

using namespace std;

void Simulador::iniciar() {
    Fabrica fabrica(0, 0);
    Ecra ecra;
    string input;
    bool aCorrer = true;
    while (aCorrer) {
        fabrica.desenhar(ecra);
        ecra.mostra();
        Terreno* t = fabrica.getCelula(0, 1) -> getTerreno();
        if (t->getCaracter() == ' ') {
            cout << "Terreno: Solo (Vazio)" << endl;
        } else if (t->getCaracter() == '#') {
            cout << "Terreno: Cratera" << endl;
        } else {
            cout << "Terreno: Deposito (Caracter: " << t->getCaracter() << ")" << endl;
        }
        cout << "\nComando: ";
        getline(cin, input);
        stringstream ss(input);
        string palavra;
        vector<string> args;
        while (ss >> palavra) {
            args.push_back(palavra);
        }
        if (args.empty()) continue;
        string nomeComando = args[0];
        Comando* cmd = nullptr;
        if (nomeComando == "fim") {
            cmd = new ComandoFim();
        /*} else if (nomeComando == "ajuda") {
            cmd = new ComandoAjuda();
        } else if (nomeComando == "fabrica") {
            cmd = new ComandoFabrica();
        */} else {
            //cout << "Comando nao reconhecido. Escreve 'ajuda' para ver a lista.\n";
            cout << "Prime ENTER para continuar...";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        if (cmd != nullptr) {
            aCorrer = cmd->executa(&fabrica, args);
            delete cmd;
        }
    }
}
