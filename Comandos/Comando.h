//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_COMANDO_H
#define TP_MARS_FACTORY_COMANDO_H

#include "../Fabrica/Fabrica.h"
#include <string>
#include <vector>
using namespace std;
class Comando {
public:
    virtual ~Comando() = default;
    static bool lerInteiro(const string& texto, int& valor);
    static bool lerCoordenadas(const string& texto, int& linha, int& coluna);
    static bool lerDirecao(const string& texto, char& dir);
    virtual string getNome() const = 0;
    virtual string getSintaxe() const = 0;
    virtual string getDescricao() const = 0;
    virtual string getParametros() const = 0;
    virtual string getEfeito() const = 0;
    virtual string getCondicoesFalha() const = 0;
    virtual string getExemplo() const = 0;
    virtual bool executa(Fabrica& fabrica, const vector<string>& args) = 0;
};
#endif // TP_MARS_FACTORY_COMANDO_H
