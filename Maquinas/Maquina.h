#ifndef TP_MARS_FACTORY_MAQUINA_H
#define TP_MARS_FACTORY_MAQUINA_H

#include <string>

using namespace std;

class Fabrica;
class Celula;
class Item;

class Maquina {
private:
    int custo;
    char direcaoSaida;
    int numEngenheiros;
    int nivelMelhoria;

public:
    Maquina(int c = 0, char dir = 'd');
    virtual ~Maquina() = default;

    int getCusto() const;
    void setCusto(int c);

    char getDirecaoSaida() const;
    void setDirecaoSaida(char d);

    int getNumEngenheiros() const;
    void adicionarEngenheiro();
    void removerEngenheiro();
    void limparEngenheiros();
    int getDuracaoEfetiva(int duracaoBase) const;

    int getNivelMelhoria() const;
    void incrementarNivelMelhoria();
    virtual Maquina* clone() const = 0;
    virtual bool podeMelhorar(string& erro) const;
    virtual int getCustoMelhoria() const;
    virtual void aplicarMelhoria();

    virtual char getCaracter() const = 0;
    virtual string getNomeTipo() const;
    virtual string getInfoDetalhada(int maxItens = -1) const;

    virtual bool aceitaItem(const Item* item) const;
    virtual bool recebeItem(Item* item);
    virtual void novoInstante();
    virtual void opera(Fabrica& fabrica, Celula* celulaAtual, Celula* celulaDestino) = 0;
};

#endif // TP_MARS_FACTORY_MAQUINA_H