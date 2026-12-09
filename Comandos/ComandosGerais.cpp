// Comandos/ComandosGerais.cpp
#include "ComandosGerais.h"
#include "../Utils/Simulador.h"
#include <iostream>

bool ComandoFim::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 1) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    cout << "A encerrar o simulador...\n";
    return false;
}
bool ComandoAjuda::executa(Fabrica&, const vector<string>& args) {
    if (args.size() > 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    if (args.size() == 1) {
        cout << "\n--- Comandos Disponiveis ---\n";
        for (const Comando* cmd : comandosDisponiveis) {
            cout << "  " << cmd->getSintaxe() << " - " << cmd->getDescricao() << '\n';
        }
        cout << "\nUse 'ajuda <comando>' para ver detalhes completos.\n\n";
        return true;
    }
    const string& alvo = args[1];
    for (const Comando* cmd : comandosDisponiveis) {
        if (cmd->getNome() == alvo) {
            cout << "\n--- Ajuda: " << cmd->getNome() << " ---\n"
                 << "Sintaxe:    " << cmd->getSintaxe() << '\n'
                 << "Parametros: " << cmd->getParametros() << '\n'
                 << "Efeito:     " << cmd->getEfeito() << '\n'
                 << "Falha se:   " << cmd->getCondicoesFalha() << '\n'
                 << "Exemplo:    " << cmd->getExemplo() << "\n\n";
            return true;
        }
    }
    cout << "Erro: Comando '" << alvo << "' desconhecido.\n";
    return true;
}
bool ComandoExecuta::executa(Fabrica& fabrica, const vector<string>& args) {
    if (args.size() != 2) {
        cout << "Erro: Uso correto: " << getSintaxe() << '\n';
        return true;
    }
    return simulador.executarFicheiro(args[1]);
}