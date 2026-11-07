//
// Created by guilh on 16/10/2026.
//

#include "Fabrica.h"
#include "../Utils/Settings.h"
#include "../Grelha/Solo.h"
#include "../Grelha/Cratera.h"
#include "../Grelha/Deposito.h"

// Inclusão dos Itens reais em vez da classe abstrata Item
#include "../Items/Ferro.h"
#include "../Items/SilicioBruto.h"
#include "../Items/Gelo.h"

#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

Fabrica::Fabrica(int l, int c) {
    linhas = 10;
    colunas = 10;
    creditos = Settings::fabrica_creditos_iniciais;
    instanteAtual = 0;
    srand(time(nullptr));
    gerarMapa();
}
Fabrica::~Fabrica() {
    limparMapa();
}
void Fabrica::gerarMapa() {
    if (linhas == 0 || colunas == 0) return;
    mapa.resize(linhas);
    for (int i = 0; i < linhas; ++i) {
        mapa[i].resize(colunas);
        for (int j = 0; j < colunas; ++j) {
            mapa[i][j] = new Celula(i, j, new Solo());
        }
    }
    colocarElementosAleatorios(Settings::fabrica_num_crateras, '#');
    colocarElementosAleatorios(Settings::fabrica_num_depositos_ferro, 'f');
    colocarElementosAleatorios(Settings::fabrica_num_depositos_silicio, 'S');
    colocarElementosAleatorios(Settings::fabrica_num_depositos_gelo, 'g');
}
void Fabrica::colocarElementosAleatorios(int quantidade, char tipoElemento) {
    int colocados = 0;
    while (colocados < quantidade) {
        int l = rand() % linhas;
        int c = rand() % colunas;
        if (mapa[l][c]->getTerreno()->getCaracter() == ' ') {
            Terreno* novoTerreno = nullptr;
            if (tipoElemento == '#') {
                novoTerreno = new Cratera();
            } else if (tipoElemento == 'f' || tipoElemento == 'S' || tipoElemento == 'g') {
                int qtd = Settings::deposito_quantidade_min + rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
                Item* novoItem = nullptr;
                if (tipoElemento == 'f') {
                    novoItem = new Ferro();
                } else if (tipoElemento == 'S') {
                    novoItem = new SilicioBruto();
                } else if (tipoElemento == 'g') {
                    novoItem = new Gelo();
                }
                if (novoItem != nullptr) {
                    novoTerreno = new Deposito(novoItem, qtd);
                }
            }
            if (novoTerreno != nullptr) {
                mapa[l][c]->setTerreno(novoTerreno);
                colocados++;
            }
        }
    }
}
void Fabrica::desenhar(Ecra& ecra) const {
    ecra.limpar();
    if (linhas == 0 || colunas == 0) {
        ecra.posicionarCursor(0, 0);
        ecra.escrever("Fabrica inativa. Usa o comando 'fabrica <linhas> <colunas>' para comecar.");
        return;
    }
    ecra.posicionarCursor(0, 2);
    for (int j = 0; j < colunas; ++j) {
        ecra.escrever(static_cast<char>('A' + j));
        ecra.escrever(' ');
    }
    ecra.desenharMoldura(1, 1, linhas + 2, (colunas * 2) + 2);
    for (int i = 0; i < linhas; ++i) {
        ecra.posicionarCursor(i + 2, 0);
        ecra.escrever(static_cast<char>('A' + i));
        for (int j = 0; j < colunas; ++j) {
            ecra.posicionarCursor(i + 2, (j * 2) + 2);
            ecra.escrever(mapa[i][j]->getCaracterParaEcra());
            ecra.escrever(' ');
        }
    }
    // --- Painel de Estado ---
    int margemPainel = (colunas * 2) + 6;
    ecra.desenharMoldura(1, margemPainel, 8, 30);
    ecra.posicionarCursor(2, margemPainel + 2);
    ecra.escrever("Instante: " + to_string(instanteAtual));
    ecra.posicionarCursor(4, margemPainel + 2);
    ecra.escrever("Creditos: " + to_string(creditos));
}
void Fabrica::limparMapa() {
    for (int i = 0; i < mapa.size(); ++i) {
        for (int j = 0; j < mapa[i].size(); ++j) {
            delete mapa[i][j];
        }
    }
    mapa.clear();
    mapa.shrink_to_fit();
}
/*
void Fabrica::redimensionar(int l, int c) {
    limparMapa();
    linhas = l;
    colunas = c;
    gerarMapa();
}*/
void Fabrica::avancaInstante() {
    instanteAtual++;
}