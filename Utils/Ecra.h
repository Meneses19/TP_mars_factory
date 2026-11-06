//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_ECRA_H
#define TP_MARS_FACTORY_ECRA_H

#include <string>
#include "Settings.h"

class Ecra {
private:
    static const int MAX_LINHAS = Settings::ecra_max_linhas;
    static const int MAX_COLUNAS = Settings::ecra_max_colunas;
    char buffer[MAX_LINHAS][MAX_COLUNAS];
    int cursorLinha;
    int cursorColuna;
    int maxLinhaUsada;

public:
    Ecra();
    void limpar(); // Preenche o buffer interno com espaços
    void posicionarCursor(int linha, int coluna); // Define onde a próxima escrita começa
    void escrever(char c); // Escreve um caracter e avança o cursor
    void escrever(const std::string& texto); // Escreve uma cadeia de caracteres
    void desenharMoldura(int linha, int coluna, int altura, int largura); // Desenha quadrado
    void mostra() const; // Envia o buffer completo para a consola
};
#endif //TP_MARS_FACTORY_ECRA_H