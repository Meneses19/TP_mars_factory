//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_FABRICA_H
#define TP_MARS_FACTORY_FABRICA_H

#include <string>
#include <vector>
#include "../Grelha/Celula.h"
#include "../Utils/Ecra.h"
using namespace std;
class Fabrica {
private:
    vector<vector<Celula *> > mapa;
    int linhas;
    int colunas;
    int creditos;
    int instanteAtual;
    bool criada;
    int enviadosFerro;
    int enviadosSilicioBruto;
    int enviadosGelo;
    int enviadosPlacaFerro;
    int enviadosSilicioPuro;
    int enviadosAgua;
    int enviadosKit;
    string ultimoEvento;

    void gerarMapa();
    int contarCelulasLivres() const;
    void colocarElementosAleatorios(int quantidade, char tipoElemento);
    int contarMaquinas() const;

public:
    Fabrica();
    ~Fabrica();
    Fabrica(const Fabrica&) = delete;
    Fabrica& operator=(const Fabrica&) = delete;
    void registarEnvioTerra(char tipoItem);
    bool estaCriada() const { return criada; }
    int getLinhas() const { return linhas; }
    int getColunas() const { return colunas; }
    int getCreditos() const { return creditos; }
    int getInstanteAtual() const { return instanteAtual; }
    Celula* getCelula(int l, int c) const;
    bool criar(int l, int c);
    bool carregarDeFicheiro(const string& nomeFicheiro, string& erro);
    bool comprarMaquina(char tipo, int l, int c, char dir, string& erro);
    bool venderMaquina(int l, int c, int& valorRecebido, string& erro);
    bool rodarMaquina(int l, int c, char dir, string& erro);
    void avancaInstante();
    void avancarInstantes(int n);
    string obterEstado() const;
    string obterInfoPosicao(int l, int c, int maxItens) const;
    void desenhar(Ecra& ecra) const;
    void limparMapa();
};
#endif //TP_MARS_FACTORY_FABRICA_H
