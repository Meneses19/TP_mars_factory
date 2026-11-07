//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_FABRICA_H
#define TP_MARS_FACTORY_FABRICA_H

#include <vector>
#include "../Grelha/Celula.h"
#include "../Utils/Ecra.h"
using namespace std;

class Fabrica {
private:
    vector<vector<Celula*>> mapa;
    int linhas;
    int colunas;
    int creditos;
    int instanteAtual;

    void gerarMapa();
    void colocarElementosAleatorios(int quantidade, char tipoElemento);

public:
    Fabrica(int l, int c); //atualizado para receber dimensões
    ~Fabrica();
    Celula* getCelula(int l, int c) const { return mapa[l][c];}
    // Evita copias da fabrica
    Fabrica(const Fabrica&) = delete;
    Fabrica& operator=(const Fabrica&) = delete;
    void avancaInstante();
    // Pega no estado atual da matriz e envia para o buffer do ecrã
    void desenhar(Ecra& ecra) const;
    void limparMapa();

};
#endif //TP_MARS_FACTORY_FABRICA_H
