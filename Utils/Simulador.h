//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_SIMULADOR_H
#define TP_MARS_FACTORY_SIMULADOR_H
#ifndef SIMULADOR_H
#define SIMULADOR_H
#include <string>
#include <vector>
#include "../Comandos/Comando.h"
#include "../Fabrica/Fabrica.h"
#include "Ecra.h"

class Simulador {
private:
    Fabrica fabrica;
    Ecra ecra;
    vector<Comando*> comandos;
    int profundidadeExecuta;
    void registarComandos();
    void libertarComandos();
    Comando* procurarComando(const string& nome) const;
    bool processarLinha(const string& linha);
public:
    Simulador();
    ~Simulador();

    Simulador(const Simulador&) = delete;
    Simulador& operator=(const Simulador&) = delete;
    bool executarFicheiro(const std::string& nomeFicheiro);
    void iniciar();
};

#endif // SIMULADOR_H
#endif //TP_MARS_FACTORY_SIMULADOR_H