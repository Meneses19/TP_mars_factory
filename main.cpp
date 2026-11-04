#include "Fabrica/Fabrica.h"
#include "Utils/Ecra.h"
#include "Comandos/ComandosGerais.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

int main() {
    Fabrica fabrica(10, 15);
    Ecra ecra;
    string input;
    bool aCorrer = true;

    while (aCorrer) {
        fabrica.desenhar(ecra);
        ecra.mostra();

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

        // Associa a palavra escrita à classe do comando correspondente
        if (nomeComando == "fim") {
            cmd = new ComandoFim();
        } else if (nomeComando == "ajuda") {
            cmd = new ComandoAjuda();
        } else {
            cout << "Comando nao reconhecido. Escreve 'ajuda' para ver a lista.\n";
            cout << "Prime ENTER para continuar...";
            getline(cin, input);
        }

        // Se um comando foi criado, executa-o
        if (cmd != nullptr) {
            aCorrer = cmd->executar(fabrica);
            delete cmd; // Limpa a memória após executar
        }
    }

    return 0;
}
