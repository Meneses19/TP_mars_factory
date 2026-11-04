//
// Created by guilh on 16/10/2026.
//

#include "ComandosGerais.h"

bool ComandoFim::executar(Fabrica& fabrica) {
    cout << "A encerrar o simulador...\n";
    // Retorna falso para quebrar o ciclo principal e terminar o programa
    return false; 
}

bool ComandoAjuda::executar(Fabrica& fabrica) {
    // Lista os comandos conforme o enunciado
    cout << "\n--- Comandos Disponiveis ---\n";
    cout << "fabrica <nl> <nc> - Cria a fabrica\n";
    cout << "carrega <ficheiro> - Cria a fabrica a partir de ficheiro\n";
    cout << "avanca [n] - Avanca n instantes\n";
    cout << "compra <tipo> <lc> <dir> - Compra uma maquina\n";
    cout << "vende <lc> - Vende uma maquina\n";
    cout << "roda <lc> <dir> - Roda uma maquina\n";
    cout << "melhora <lc> - Melhora uma maquina\n";
    cout << "estado - Mostra o estado da fabrica\n";
    cout << "lposicao <lc> [n] - Lista informacao da posicao\n";
    cout << "ajuda [comando] - Mostra ajuda detalhada\n";
    cout << "fim - Encerra o simulador\n";
    cout << "\nPrime ENTER para continuar...";
    
    cin.ignore(10000, '\n'); // Pausa o ecrã até o utilizador dar Enter
    return true; // Retorna verdadeiro para o jogo continuar
}
