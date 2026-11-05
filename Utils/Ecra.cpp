//
// Created by guilh on 16/10/2026.
//


#include "Ecra.h"
#include <iostream>

using namespace std;

Ecra::Ecra() : cursorLinha(0), cursorColuna(0) {
    limpar();
}
void Ecra::limpar() {
    for (int i = 0; i < MAX_LINHAS; ++i) {
        for (int j = 0; j < MAX_COLUNAS; ++j) {
            buffer[i][j] = ' ';
        }
    }
    cursorLinha = 0;
    cursorColuna = 0;
    maxLinhaUsada = 0;
}
void Ecra::posicionarCursor(int linha, int coluna) {
    cursorLinha = linha;
    cursorColuna = coluna;
}
void Ecra::escrever(char c) {
    if (cursorColuna >= MAX_COLUNAS) {
        cursorColuna = 0;
        cursorLinha++;
    }
    if (cursorLinha >= 0 && cursorLinha < MAX_LINHAS && cursorColuna >= 0) {
        buffer[cursorLinha][cursorColuna] = c;
        if (cursorLinha > maxLinhaUsada) {
            maxLinhaUsada = cursorLinha;
        }
    }
    cursorColuna++;
}
void Ecra::escrever(const string& texto) {
    for (char c : texto) {
        escrever(c);
    }
}
void Ecra::desenharMoldura(int linha, int coluna, int altura, int largura) {
    if (altura < 2 || largura < 2) return;
    posicionarCursor(linha, coluna);
    escrever('+');
    for (int i = 1; i < largura - 1; ++i) escrever('-');
    escrever('+');
    for (int i = 1; i < altura - 1; ++i) {
        posicionarCursor(linha + i, coluna);
        escrever('|');
        posicionarCursor(linha + i, coluna + largura - 1);
        escrever('|');
    }
    posicionarCursor(linha + altura - 1, coluna);
    escrever('+');
    for (int i = 1; i < largura - 1; ++i) escrever('-');
    escrever('+');
}
void Ecra::mostra() const {
    for (int i = 0; i <= maxLinhaUsada; ++i) {
        for (int j = 0; j < MAX_COLUNAS; ++j) {
            cout << buffer[i][j];
        }
        cout << '\n';
    }
}