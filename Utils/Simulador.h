//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_SIMULADOR_H
#define TP_MARS_FACTORY_SIMULADOR_H

#include <map>
#include <string>
#include <vector>
#include "../Comandos/Comando.h"
#include "../Fabrica/Fabrica.h"
#include "Ecra.h"
using namespace std;
class Simulador {
private:
    Fabrica fabrica;
    Ecra ecra;
    vector<Comando*> comandos;
    map<string, Fabrica*> gravacoes;
    int profundidadeExecuta;
    void registarComandos();
    void libertarComandos();
    void libertarGravacoes();
    Comando* procurarComando(const string& nome) const;
    bool processarLinha(const string& linha);
public:
    Simulador();
    ~Simulador();
    Simulador(const Simulador&) = delete;
    Simulador& operator=(const Simulador&) = delete;
    void gravarEstado(const string& nome);
    bool recuperarEstado(const string& nome);
    bool executarFicheiro(const string& nomeFicheiro);
    void iniciar();
};
#endif // TP_MARS_FACTORY_SIMULADOR_H