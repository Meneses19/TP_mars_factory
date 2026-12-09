#include "Simulador.h"
#include "../Comandos/ComandosEngenheiros.h"
#include "../Comandos/ComandosFabrica.h"
#include "../Comandos/ComandosGerais.h"
#include "../Comandos/ComandosMaquinas.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

Simulador::Simulador() : profundidadeExecuta(0) {
    registarComandos();
}

Simulador::~Simulador() {
    libertarGravacoes();
    libertarComandos();
}

void Simulador::registarComandos() {
    comandos.push_back(new ComandoFabrica());
    comandos.push_back(new ComandoCarrega());
    comandos.push_back(new ComandoAvanca());
    comandos.push_back(new ComandoCompra());
    comandos.push_back(new ComandoVende());
    comandos.push_back(new ComandoRoda());
    comandos.push_back(new ComandoMelhora());
    comandos.push_back(new ComandoContrata());
    comandos.push_back(new ComandoAtribui());
    comandos.push_back(new ComandoDespede());
    comandos.push_back(new ComandoEstado());
    comandos.push_back(new ComandoLPosicao());
    comandos.push_back(new ComandoGrava(*this));
    comandos.push_back(new ComandoRecupera(*this));
    comandos.push_back(new ComandoExecuta(*this));
    comandos.push_back(new ComandoAjuda(comandos));
    comandos.push_back(new ComandoFim());
}
void Simulador::libertarComandos() {
    for (Comando* cmd : comandos) {
        delete cmd;
    }
    comandos.clear();
}
void Simulador::libertarGravacoes() {
    for (auto& par : gravacoes) {
        delete par.second;
    }
    gravacoes.clear();
}
void Simulador::gravarEstado(const string& nome) {
    auto it = gravacoes.find(nome);
    if (it != gravacoes.end()) {
        delete it->second;
        it->second = new Fabrica(fabrica);
    } else {
        gravacoes[nome] = new Fabrica(fabrica);
    }
}
bool Simulador::recuperarEstado(const string& nome) {
    auto it = gravacoes.find(nome);
    if (it == gravacoes.end()) {
        return false;
    }
    fabrica = *(it->second);
    fabrica.libertarTodosEngenheiros();
    return true;
}
Comando* Simulador::procurarComando(const string& nome) const {
    for (Comando* cmd : comandos) {
        if (cmd->getNome() == nome) {
            return cmd;
        }
    }
    return nullptr;
}
bool Simulador::processarLinha(const string& linha) {
    istringstream iss(linha);
    string palavra;
    vector<string> args;
    while (iss >> palavra) {
        args.push_back(palavra);
    }
    if (args.empty()) {
        return true;
    }
    Comando* cmd = procurarComando(args[0]);
    if (cmd == nullptr) {
        cout << "Erro: Comando '" << args[0] << "' nao reconhecido. Use 'ajuda'.\n";
        return true;
    }
    if (!fabrica.estaCriada() &&
        args[0] != "fabrica" && args[0] != "carrega" && args[0] != "recupera" &&
        args[0] != "ajuda" && args[0] != "fim" && args[0] != "executa") {
        cout << "Erro: Deve primeiro criar a fabrica ('fabrica' ou 'carrega').\n";
        return true;
    }
    return cmd->executa(fabrica, args);
}
bool Simulador::executarFicheiro(const string& nomeFicheiro) {
    if (profundidadeExecuta >= 10) {
        cout << "Erro: Limite de chamadas encadeadas de 'executa' atingido.\n";
        return true;
    }
    ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        cout << "Erro: Nao foi possivel abrir o ficheiro '" << nomeFicheiro << "'.\n";
        return true;
    }
    profundidadeExecuta++;
    string linha;
    bool continuar = true;
    while (continuar && getline(ficheiro, linha)) {
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        if (linha.empty()) continue;
        cout << "> " << linha << '\n';
        continuar = processarLinha(linha);
    }
    profundidadeExecuta--;
    return continuar;
}
void Simulador::iniciar() {
    string input;
    bool aCorrer = true;
    while (aCorrer) {
        fabrica.desenhar(ecra);
        ecra.mostra();
        cout << "\nComando: ";
        if (!getline(cin, input)) {
            break;
        }
        aCorrer = processarLinha(input);
    }
}