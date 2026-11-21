
#ifndef TP_MARS_FACTORY_MAQUINA_H
#define TP_MARS_FACTORY_MAQUINA_H

#include <string>

class Fabrica;
class Celula;
class Item;

class Maquina {
private:
    int custo;
    char direcaoSaida; // 'c', 'b', 'e', 'd'

public:
    Maquina(int c = 0, char dir = 'd');
    virtual ~Maquina() = default;

    int getCusto() const;
    void setCusto(int c);

    char getDirecaoSaida() const;
    void setDirecaoSaida(char d);

    virtual char getCaracter() const = 0;
    virtual std::string getNomeTipo() const;
    virtual std::string getInfoDetalhada(int maxItens = -1) const;

    virtual bool aceitaItem(const Item* item) const;
    virtual bool recebeItem(Item* item);
    virtual void novoInstante();
    virtual void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) = 0;
};

#endif // TP_MARS_FACTORY_MAQUINA_H