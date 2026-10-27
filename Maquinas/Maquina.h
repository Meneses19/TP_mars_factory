//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_MAQUINA_H
#define TP_MARS_FACTORY_MAQUINA_H

class Maquina {
private:
    int custo;
    char direcaoSaida; // 'c', 'b', 'e', 'd'

public:
    virtual ~Maquina() = default;
    int getCusto() const { return custo; }
    void setCusto(int c) { custo = c; }

    char getDirecaoSaida() const { return direcaoSaida; }
    void setDirecaoSaida(char d) { direcaoSaida = d; }

    virtual char getCaracter() const = 0;
    virtual void opera() = 0;
};
#endif //TP_MARS_FACTORY_MAQUINA_H