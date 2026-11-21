#include "Item.h"

Item::Item(const std::string& nome, char caracter, int valor)
    : nome(nome), caracter(caracter), valor(valor), movidoNesteInstante(false) {}

std::string Item::getNome() const { return nome; }

char Item::getCaracter() const { return caracter; }

int Item::getValor() const { return valor; }

bool Item::foiMovidoNesteInstante() const { return movidoNesteInstante; }

void Item::setMovidoNesteInstante(bool movido) { movidoNesteInstante = movido; }

Item* Item::transforma() const { return nullptr; }