//
// Created by guilh on 16/10/2026.
//

#include "Fabrica.h"
#include "../Utils/Settings.h"
#include "../Grelha/Solo.h"
#include "../Grelha/Cratera.h"
#include "../Grelha/Deposito.h"
#include <cstdlib>
#include <ctime>
#include "../Items/Item.h"

using namespace std;

Fabrica::Fabrica() {
    linhas = Settings::fabrica_max_linhas;
    colunas = Settings::fabrica_max_colunas;
    creditos = Settings::fabrica_creditos_iniciais;
    instanteAtual = 0;

    srand(time(nullptr)); // Inicializa a seed aleatória
    gerarMapa();
}

Fabrica::~Fabrica() {
    // Limpar a memória
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            delete mapa[i][j];
        }
    }
}

void Fabrica::gerarMapa() {
    // Criar o mapa todo com solo
    for (int i = 0; i < linhas; ++i) {
        vector<Celula*> linhaAtual;
        for (int j = 0; j < colunas; ++j) {
            linhaAtual.push_back(new Celula(i, j, new Solo()));
        }
        mapa.push_back(linhaAtual);
    }
    //meter os outros tipos de terrno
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
        // Só substitui se a célula estiver vazia
        if (mapa[l][c]->getTerreno()->getCaracter() == ' ') {
            Terreno* novoTerreno = nullptr;
            
            if (tipoElemento == '#') {
                novoTerreno = new Cratera();
            } else if (tipoElemento == 'f' || tipoElemento == 'S' || tipoElemento == 'g') {
                int qtd = Settings::deposito_quantidade_min + rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
                
                // A correção: cria o item associado ao material em vez de enviar "nullptr"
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
    //Desenhar as letras das colunas
    ecra.posicionarCursor(0, 2);
    for (int j = 0; j < colunas; ++j) {
        ecra.escrever(static_cast<char>('A' + j));
        ecra.escrever(' '); // Espaço extra para nao ficar tao fino
    }
    //Desenhar a moldura
    ecra.desenharMoldura(1, 1, linhas + 2, (colunas * 2) + 2);
    //Desenhar letras das linhas
    for (int i = 0; i < linhas; ++i) {
        ecra.posicionarCursor(i + 2, 0);
        ecra.escrever(static_cast<char>('A' + i));
        // Desenhar elementos
        for (int j = 0; j < colunas; ++j) {
            ecra.posicionarCursor(i + 2, (j * 2) + 2);
            ecra.escrever(mapa[i][j]->getCaracterParaEcra());
            // Escreve o espaço vazio a seguir para ficar tudo alinhado
            ecra.escrever(' ');
        }
    }
}
void Fabrica::avancaInstante() {
    instanteAtual++;
}
