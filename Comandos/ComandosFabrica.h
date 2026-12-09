//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_COMANDOSFABRICA_H
#define TP_MARS_FACTORY_COMANDOSFABRICA_H

#include "Comando.h"

using namespace std;
class Simulador;
class ComandoFabrica : public Comando {
public:
    string getNome() const override { return "fabrica"; }
    string getSintaxe() const override { return "fabrica <nl> <nc>"; }
    string getDescricao() const override { return "Cria uma nova fabrica com nl linhas e nc colunas."; }
    string getParametros() const override { return "<nl>: numero de linhas (1..26); <nc>: numero de colunas (1..26)."; }
    string getEfeito() const override { return "Inicializa a grelha com terrenos aleatorios e creditos iniciais."; }
    string getCondicoesFalha() const override { return "Falha se a fabrica ja estiver criada ou as dimensoes forem invalidas."; }
    string getExemplo() const override { return "fabrica 10 15"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoCarrega : public Comando {
public:
    string getNome() const override { return "carrega"; }
    string getSintaxe() const override { return "carrega <nome-do-ficheiro>"; }
    string getDescricao() const override { return "Cria a fabrica a partir de um ficheiro de configuracao."; }
    string getParametros() const override { return "<nome-do-ficheiro>: ficheiro de texto com dimensoes e mapa."; }
    string getEfeito() const override { return "Carrega o terreno da grelha a partir do ficheiro indicado."; }
    string getCondicoesFalha() const override { return "Falha se a fabrica ja existir, o ficheiro nao abrir ou tiver formato invalido."; }
    string getExemplo() const override { return "carrega mapa.txt"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoAvanca : public Comando {
public:
    string getNome() const override { return "avanca"; }
    string getSintaxe() const override { return "avanca [n]"; }
    string getDescricao() const override { return "Avanca 1 instante (ou n instantes) na simulacao."; }
    string getParametros() const override { return "[n] (opcional): numero de instantes a avancar (inteiro >= 1; omissao = 1)."; }
    string getEfeito() const override { return "Executa as operacoes das maquinas e cobra os salarios dos engenheiros."; }
    string getCondicoesFalha() const override { return "Falha se a fabrica nao existir ou se n nao for um inteiro >= 1."; }
    string getExemplo() const override { return "avanca 5"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoEstado : public Comando {
public:
    string getNome() const override { return "estado"; }
    string getSintaxe() const override { return "estado"; }
    string getDescricao() const override { return "Mostra o estado detalhado da fabrica, maquinas, engenheiros e recursos."; }
    string getParametros() const override { return "Nenhum."; }
    string getEfeito() const override { return "Lista instante, creditos, engenheiros, maquinas e itens enviados para a Terra."; }
    string getCondicoesFalha() const override { return "Falha se a fabrica nao estiver criada ou se houver argumentos extra."; }
    string getExemplo() const override { return "estado"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoLPosicao : public Comando {
public:
    string getNome() const override { return "lposicao"; }
    string getSintaxe() const override { return "lposicao <lc> [n]"; }
    string getDescricao() const override { return "Lista a informacao das posicoes num quadrado de raio n centrado em lc."; }
    string getParametros() const override { return "<lc>: coordenada (ex: AB); [n] (opcional): raio >= 0 (omissao = 0)."; }
    string getEfeito() const override { return "Mostra o terreno e a maquina de cada celula valida na vizinhanca."; }
    string getCondicoesFalha() const override { return "Falha se a coordenada estiver fora dos limites ou n < 0."; }
    string getExemplo() const override { return "lposicao cc 1"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoGrava : public Comando {
private:
    Simulador& simulador;
public:
    explicit ComandoGrava(Simulador& sim) : simulador(sim) {}
    string getNome() const override { return "grava"; }
    string getSintaxe() const override { return "grava <nome>"; }
    string getDescricao() const override { return "Guarda uma copia profunda do estado atual da fabrica em memoria."; }
    string getParametros() const override { return "<nome>: identificador da gravacao em memoria."; }
    string getEfeito() const override { return "Guarda um retrato completo da fabrica (substitui se o nome ja existir)."; }
    string getCondicoesFalha() const override { return "Falha se a fabrica nao existir ou faltar o nome."; }
    string getExemplo() const override { return "grava ponto1"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoRecupera : public Comando {
private:
    Simulador& simulador;
public:
    explicit ComandoRecupera(Simulador& sim) : simulador(sim) {}

    string getNome() const override { return "recupera"; }
    string getSintaxe() const override { return "recupera <nome>"; }
    string getDescricao() const override { return "Recupera um estado previamente gravado em memoria."; }
    string getParametros() const override { return "<nome>: identificador da gravacao a restaurar."; }
    string getEfeito() const override { return "Restaura a fabrica gravada (mantendo a copia) com os engenheiros livres."; }
    string getCondicoesFalha() const override { return "Falha se nao existir nenhuma gravacao com o nome indicado."; }
    string getExemplo() const override { return "recupera ponto1"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif // TP_MARS_FACTORY_COMANDOSFABRICA_H