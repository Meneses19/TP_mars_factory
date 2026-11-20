//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_MAQUINA_H
#define TP_MARS_FACTORY_MAQUINA_H
#include <string>
using namespace std;
class Maquina {
private:
    int custo;
    char direcaoSaida; // 'c', 'b', 'e', 'd'

public:
    Maquina(int c = 0, char dir = 'd') : custo(c), direcaoSaida(dir) {}
    virtual ~Maquina() = default;
    int getCusto() const { return custo; }
    void setCusto(int c) { custo = c; }
    char getDirecaoSaida() const { return direcaoSaida; }
    void setDirecaoSaida(char d) { direcaoSaida = d; }
    virtual char getCaracter() const = 0;
    virtual void opera() = 0;
    virtual string getNomeTipo() const { return string(1, getCaracter()); }
    virtual string getInfoDetalhada(int maxItens = -1) const {
        return "Tipo: " + getNomeTipo() + " | Saida: " + string(1, direcaoSaida);
    }
};
#endif //TP_MARS_FACTORY_MAQUINA_H