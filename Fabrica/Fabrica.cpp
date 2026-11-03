//
// Created by guilh on 16/10/2026.
//

#include "Fabrica.h"
#include "../Utils/Settings.h"
#include "../Grelha/Solo.h"
#include "../Grelha/Cratera.h"
#include "../Grelha/Deposito.h"
#include "../Items/Item.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

Fabrica::Fabrica(int l, int c) {
    linhas = l;
    colunas = c;
    creditos = Settings::fabrica_creditos_iniciais;
    instanteAtual = 0;

    srand(time(nullptr));
    gerarMapa();
}

Fabrica::~Fabrica() {
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            delete mapa[i][j];
        }
    }
}

void Fabrica::gerarMapa() {
    for (int i = 0; i < linhas; ++i) {
        vector<Celula*> linhaAtual;
        for (int j = 0; j < colunas; ++j) {
            linhaAtual.push_back(new Celula(i, j, new Solo()));
        }
        mapa.push_back(linhaAtual);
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
                Item* novoItem = new Item(tipoElemento); 
                novoTerreno = new Deposito(novoItem, qtd);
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

void Fabrica::avancaInstante() {
    instanteAtual++;
}
