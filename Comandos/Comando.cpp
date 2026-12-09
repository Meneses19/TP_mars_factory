// Comandos/Comando.cpp
#include "Comando.h"
#include <cctype>
#include <sstream>

using namespace std;
bool Comando::lerInteiro(const string& texto, int& valor) {
    istringstream iss(texto);
    iss >> valor;
    return !iss.fail() && iss.eof();
}
bool Comando::lerCoordenadas(const string& texto, int& linha, int& coluna) {
    if (texto.size() != 2) return false;
    char cl = static_cast<char>(toupper(static_cast<unsigned char>(texto[0])));
    char cc = static_cast<char>(toupper(static_cast<unsigned char>(texto[1])));
    if (cl < 'A' || cl > 'Z' || cc < 'A' || cc > 'Z') return false;
    linha = cl - 'A';
    coluna = cc - 'A';
    return true;
}
bool Comando::lerDirecao(const string& texto, char& dir) {
    if (texto.size() != 1) return false;
    char d = static_cast<char>(tolower(static_cast<unsigned char>(texto[0])));
    if (d != 'c' && d != 'b' && d != 'e' && d != 'd') return false;
    dir = d;
    return true;
}