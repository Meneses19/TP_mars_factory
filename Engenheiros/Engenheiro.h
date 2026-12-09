//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_ENGENHEIRO_H
#define TP_MARS_FACTORY_ENGENHEIRO_H

#include <string>
using namespace std;
class Engenheiro {
private:
    int id;
    string nome;
    int linhaMaquina;
    int colunaMaquina;

public:
    Engenheiro(int id, const string& nome);

    int getId() const;
    const string& getNome() const;
    int getSalario() const;

    bool estaAtribuido() const;
    bool estaAtribuidoA(int linha, int coluna) const;
    int getLinhaMaquina() const;
    int getColunaMaquina() const;

    void atribuir(int linha, int coluna);
    void libertar();
    string getDescricao() const;
};

#endif // TP_MARS_FACTORY_ENGENHEIRO_H