//
// Created by guilh on 16/10/2026.
//
#ifndef TP_MARS_FACTORY_COMANDOS_GERAIS_H
#define TP_MARS_FACTORY_COMANDOS_GERAIS_H

#include "Comando.h"
using namespace std;
class Simulador;

class ComandoFim : public Comando {
public:
    string getNome() const override { return "fim"; }
    string getSintaxe() const override { return "fim"; }
    string getDescricao() const override { return "Encerra o simulador."; }
    string getParametros() const override { return "Nenhum."; }
    string getEfeito() const override { return "Termina a execucao do programa e liberta toda a memoria."; }
    string getCondicoesFalha() const override { return "Falha se forem fornecidos argumentos extra."; }
    string getExemplo() const override { return "fim"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoAjuda : public Comando {
private:
    const vector<Comando*>& comandosDisponiveis;
public:
    explicit ComandoAjuda(const vector<Comando*>& comandos)
        : comandosDisponiveis(comandos) {}
    string getNome() const override { return "ajuda"; }
    string getSintaxe() const override { return "ajuda [comando]"; }
    string getDescricao() const override { return "Lista todos os comandos ou mostra ajuda detalhada de um comando."; }
    string getParametros() const override { return "[comando] (opcional): nome do comando a consultar."; }
    string getEfeito() const override { return "Exibe a lista geral de comandos ou o manual completo do comando indicado."; }
    string getCondicoesFalha() const override { return "Falha se o comando indicado nao existir ou se houver argumentos a mais."; }
    string getExemplo() const override { return "ajuda compra"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
class ComandoExecuta : public Comando {
private:
    Simulador& simulador;
public:
    explicit ComandoExecuta(Simulador& sim) : simulador(sim) {}
    string getNome() const override { return "executa"; }
    string getSintaxe() const override { return "executa <nome-do-ficheiro>"; }
    string getDescricao() const override { return "Le e executa comandos a partir de um ficheiro de texto."; }
    string getParametros() const override { return "<nome-do-ficheiro>: caminho para o ficheiro com os comandos."; }
    string getEfeito() const override { return "Executa sequencialmente cada linha do ficheiro como se fosse escrita no teclado."; }
    string getCondicoesFalha() const override { return "Falha se o ficheiro nao abrir ou exceder o limite de chamadas encadeadas."; }
    string getExemplo() const override { return "executa comandos.txt"; }
    bool executa(Fabrica& fabrica, const vector<string>& args) override;
};
#endif // TP_MARS_FACTORY_COMANDOS_GERAIS_H
