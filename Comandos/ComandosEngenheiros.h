//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_COMANDOSENGENHEIROS_H
#define TP_MARS_FACTORY_COMANDOSENGENHEIROS_H

#include "Comando.h"

using namespace std;

class ComandoContrata : public Comando {
public:
    string getNome() const override { return "contrata"; }
    string getSintaxe() const override { return "contrata <nome>"; }
    string getDescricao() const override { return "Contrata um novo engenheiro com o nome indicado."; }
    string getParametros() const override { return "<nome>: nome do engenheiro a contratar (uma palavra)."; }
    string getEfeito() const override { return "Cria um engenheiro livre com ID sequencial e desconta o custo de contratacao."; }
    string getCondicoesFalha() const override { return "Falha se faltarem creditos ou se o numero de argumentos estiver incorreto."; }
    string getExemplo() const override { return "contrata Alice"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoAtribui : public Comando {
public:
    string getNome() const override { return "atribui"; }
    string getSintaxe() const override { return "atribui <id> <lc>"; }
    string getDescricao() const override { return "Atribui o engenheiro id a maquina na posicao lc."; }
    string getParametros() const override { return "<id>: identificador numerico do engenheiro; <lc>: coordenada da maquina."; }
    string getEfeito() const override { return "Associa o engenheiro a maquina, reduzindo a duracao das suas operacoes."; }
    string getCondicoesFalha() const override { return "Falha se o ID nao existir, nao houver maquina em lc ou ja la estiver."; }
    string getExemplo() const override { return "atribui 1 ab"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoDespede : public Comando {
public:
    string getNome() const override { return "despede"; }
    string getSintaxe() const override { return "despede <id>"; }
    string getDescricao() const override { return "Despede o engenheiro id."; }
    string getParametros() const override { return "<id>: identificador numerico do engenheiro a despedir."; }
    string getEfeito() const override { return "Remove o engenheiro da fabrica e liberta-o da maquina onde estava."; }
    string getCondicoesFalha() const override { return "Falha se nao existir nenhum engenheiro com o ID indicado."; }
    string getExemplo() const override { return "despede 1"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif // TP_MARS_FACTORY_COMANDOSENGENHEIROS_H