#ifndef TP_MARS_FACTORY_ITEM_H
#define TP_MARS_FACTORY_ITEM_H

#include <string>

class Item {
private:
    std::string nome;
    char caracter;
    int valor;
    bool movidoNesteInstante;

public:
    Item(const std::string& nome, char caracter, int valor);
    virtual ~Item() = default;

    std::string getNome() const;
    char getCaracter() const;
    int getValor() const;

    bool foiMovidoNesteInstante() const;
    void setMovidoNesteInstante(bool movido);

    virtual Item* clone() const = 0;
    virtual Item* transforma() const;
};

#endif // TP_MARS_FACTORY_ITEM_H