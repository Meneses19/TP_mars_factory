//
// Created by guilh on 16/10/2026.
//
// Comandos/ComandosMaquinas.h
#ifndef TP_MARS_FACTORY_COMANDOSMAQUINAS_H
#define TP_MARS_FACTORY_COMANDOSMAQUINAS_H

#include "Comando.h"

using namespace std;
class ComandoCompra : public Comando {
public:
    string getNome() const override { return "compra"; }
    string getSintaxe() const override { return "compra <tipo> <lc> <dir>"; }
    string getDescricao() const override { return "Compra uma maquina (p, t, r, o, s, l) na posicao lc com direcao dir."; }
    string getParametros() const override { return "<tipo>: p, t, r, o, s ou l; <lc>: coordenada; <dir>: c, b, e ou d."; }
    string getEfeito() const override { return "Instala a maquina na celula indicada e desconta o seu custo em creditos."; }
    string getCondicoesFalha() const override { return "Falha se a posicao for invalida/ocupada/cratera ou se faltarem creditos."; }
    string getExemplo() const override { return "compra t ce d"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoVende : public Comando {
public:
    string getNome() const override { return "vende"; }
    string getSintaxe() const override { return "vende <lc>"; }
    string getDescricao() const override { return "Vende a maquina na posicao lc recuperando parte do custo."; }
    string getParametros() const override { return "<lc>: coordenada da maquina a vender."; }
    string getEfeito() const override { return "Remove a maquina, devolve 50% do custo e liberta os engenheiros atribuidos."; }
    string getCondicoesFalha() const override { return "Falha se a coordenada for invalida ou nao tiver maquina."; }
    string getExemplo() const override { return "vende ce"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoRoda : public Comando {
public:
    string getNome() const override { return "roda"; }
    string getSintaxe() const override { return "roda <lc> <dir>"; }
    string getDescricao() const override { return "Altera a direcao de saida da maquina na posicao lc."; }
    string getParametros() const override { return "<lc>: coordenada da maquina; <dir>: nova direcao (c, b, e ou d)."; }
    string getEfeito() const override { return "Atualiza a orientacao de saida da maquina indicada."; }
    string getCondicoesFalha() const override { return "Falha se a posicao nao tiver maquina ou a direcao for invalida."; }
    string getExemplo() const override { return "roda ce b"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoMelhora : public Comando {
public:
    string getNome() const override { return "melhora"; }
    string getSintaxe() const override { return "melhora <lc>"; }
    string getDescricao() const override { return "Melhora a maquina na posicao lc."; }
    string getParametros() const override { return "<lc>: coordenada da maquina a melhorar."; }
    string getEfeito() const override { return "Aplica uma melhoria a maquina (P, O, S ou L) descontando o respetivo custo."; }
    string getCondicoesFalha() const override { return "Falha se nao houver maquina, nao for melhoravel, atingir o limite ou faltarem creditos."; }
    string getExemplo() const override { return "melhora cc"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif // TP_MARS_FACTORY_COMANDOSMAQUINAS_H