// Fabrica/Fabrica.cpp
#include "Fabrica.h"
#include "../Utils/Settings.h"
#include "../Grelha/Solo.h"
#include "../Grelha/Cratera.h"
#include "../Grelha/Deposito.h"
#include "../Items/Ferro.h"
#include "../Items/SilicioBruto.h"
#include "../Items/Gelo.h"
#include "../Maquinas/Perfuradora.h"
#include "../Maquinas/Transportador.h"
#include "../Maquinas/Refinaria.h"
#include "../Maquinas/Oficina.h"
#include "../Maquinas/Silo.h"
#include "../Maquinas/Lancador.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>

Fabrica::Fabrica()
    : linhas(0),
      colunas(0),
      creditos(Settings::fabrica_creditos_iniciais),
      instanteAtual(0),
      criada(false),
      ultimoEvento("Nenhum"),
      enviadosFerro(0),
      enviadosSilicioBruto(0),
      enviadosGelo(0),
      enviadosPlacaFerro(0),
      enviadosSilicioPuro(0),
      enviadosAgua(0),
      enviadosKit(0) {
    srand(static_cast<unsigned int>(time(nullptr)));
}
Fabrica::~Fabrica() {
    limparMapa();
}
Celula* Fabrica::getCelula(int l, int c) const {
    if (l < 0 || l >= linhas || c < 0 || c >= colunas) {
        return nullptr;
    }
    return mapa[l][c];
}
bool Fabrica::criar(int l, int c) {
    if (criada) return false;
    if (l < 1 || l > Settings::fabrica_max_linhas ||
        c < 1 || c > Settings::fabrica_max_colunas) {
        return false;
    }
    limparMapa();
    linhas = l;
    colunas = c;
    creditos = Settings::fabrica_creditos_iniciais;
    instanteAtual = 0;
    ultimoEvento = "Fabrica inicializada";
    criada = true;
    gerarMapa();
    return true;
}
bool Fabrica::carregarDeFicheiro(const string& nomeFicheiro, string& erro) {
    if (criada) {
        erro = "A fabrica ja foi criada.";
        return false;
    }
    ifstream ficheiro(nomeFicheiro);
    if (!ficheiro.is_open()) {
        erro = "Nao foi possivel abrir o ficheiro '" + nomeFicheiro + "'.";
        return false;
    }
    int nl = 0;
    int nc = 0;
    if (!(ficheiro >> nl >> nc)) {
        erro = "Formato invalido nas dimensoes do ficheiro.";
        return false;
    }
    if (nl < 1 || nl > Settings::fabrica_max_linhas ||
        nc < 1 || nc > Settings::fabrica_max_colunas) {
        erro = "Dimensoes no ficheiro fora dos limites permitidos (1 a 26).";
        return false;
    }
    string restoLinha;
    getline(ficheiro, restoLinha);
    vector<string> linhasMapa;
    for (int i = 0; i < nl; ++i) {
        string linha;
        if (!getline(ficheiro, linha)) {
            erro = "Numero de linhas do mapa insuficiente no ficheiro.";
            return false;
        }
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        if (static_cast<int>(linha.size()) < nc) {
            linha.append(static_cast<size_t>(nc - static_cast<int>(linha.size())), ' ');
        } else if (static_cast<int>(linha.size()) > nc) {
            erro = "Linha " + to_string(i + 1) + " excede o numero de colunas.";
            return false;
        }
        for (int j = 0; j < nc; ++j) {
            char ch = linha[j];
            if (ch != ' ' && ch != '#' && ch != '%' && ch != '$' && ch != '~') {
                erro = "Caracter invalido '" + string(1, ch) + "' no mapa.";
                return false;
            }
        }
        linhasMapa.push_back(linha);
    }
    limparMapa();
    linhas = nl;
    colunas = nc;
    creditos = Settings::fabrica_creditos_iniciais;
    instanteAtual = 0;
    ultimoEvento = "Carregada de ficheiro";
    criada = true;
    mapa.resize(linhas);
    for (int i = 0; i < linhas; ++i) {
        mapa[i].resize(colunas);
        for (int j = 0; j < colunas; ++j) {
            char ch = linhasMapa[i][j];
            Terreno* terreno = nullptr;
            int qtd = Settings::deposito_quantidade_min +
                      rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
            if (ch == '#') {
                terreno = new Cratera();
            } else if (ch == '%') {
                terreno = new Deposito(new Ferro(), qtd);
            } else if (ch == '$') {
                terreno = new Deposito(new SilicioBruto(), qtd);
            } else if (ch == '~') {
                terreno = new Deposito(new Gelo(), qtd);
            } else {
                terreno = new Solo();
            }
            mapa[i][j] = new Celula(i, j, terreno);
        }
    }
    return true;
}
bool Fabrica::comprarMaquina(char tipo, int l, int c, char dir, string& erro) {
    Celula* cel = getCelula(l, c);
    if (cel == nullptr) {
        erro = "Posicao fora dos limites da fabrica.";
        return false;
    }
    if (cel->getMaquina() != nullptr) {
        erro = "Ja existe uma maquina nessa posicao.";
        return false;
    }
    if (!cel->getTerreno()->aceitaMaquina()) {
        erro = "O terreno dessa posicao nao permite colocar maquinas.";
        return false;
    }
    Maquina* nova = nullptr;
    if (tipo == 'P') nova = new Perfuradora();
    else if (tipo == 'T') nova = new Transportador();
    else if (tipo == 'R') nova = new Refinaria();
    else if (tipo == 'O') nova = new Oficina();
    else if (tipo == 'S') nova = new Silo();
    else if (tipo == 'L') nova = new Lancador();
    else {
        erro = "Tipo de maquina desconhecido.";
        return false;
    }
    if (creditos < nova->getCusto()) {
        delete nova;
        erro = "Creditos insuficientes.";
        return false;
    }
    nova->setDirecaoSaida(dir);
    if (!cel->colocarMaquina(nova)) {
        delete nova;
        erro = "Nao foi possivel colocar a maquina.";
        return false;
    }
    creditos -= nova->getCusto();
    ultimoEvento = "Maquina " + string(1, tipo) + " comprada";
    return true;
}
bool Fabrica::venderMaquina(int l, int c, int& valorRecebido, string& erro) {
    Celula* cel = getCelula(l, c);
    if (cel == nullptr) {
        erro = "Posicao fora dos limites da fabrica.";
        return false;
    }
    if (cel->getMaquina() == nullptr) {
        erro = "Nao existe nenhuma maquina nessa posicao.";
        return false;
    }
    Maquina* removida = cel->removerMaquina();
    valorRecebido = (removida->getCusto() * Settings::maquina_percentagem_venda) / 100;
    creditos += valorRecebido;
    ultimoEvento = "Maquina " + string(1, removida->getCaracter()) + " vendida";
    delete removida;
    return true;
}
bool Fabrica::rodarMaquina(int l, int c, char dir, string& erro) {
    Celula* cel = getCelula(l, c);
    if (cel == nullptr) {
        erro = "Posicao fora dos limites da fabrica.";
        return false;
    }
    Maquina* m = cel->getMaquina();
    if (m == nullptr) {
        erro = "Nao existe nenhuma maquina nessa posicao.";
        return false;
    }
    m->setDirecaoSaida(dir);
    ultimoEvento = "Maquina rodada";
    return true;
}
void Fabrica::gerarMapa() {
    if (linhas <= 0 || colunas <= 0) return;
    mapa.resize(linhas);
    for (int i = 0; i < linhas; ++i) {
        mapa[i].resize(colunas);
        for (int j = 0; j < colunas; ++j) {
            mapa[i][j] = new Celula(i, j, new Solo());
        }
    }
    colocarElementosAleatorios(Settings::fabrica_num_crateras, '#');
    colocarElementosAleatorios(Settings::fabrica_num_depositos_ferro, 'f');
    colocarElementosAleatorios(Settings::fabrica_num_depositos_silicio, 'S');
    colocarElementosAleatorios(Settings::fabrica_num_depositos_gelo, 'g');
}
int Fabrica::contarCelulasLivres() const {
    int livres = 0;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            if (mapa[i][j]->getTerreno()->getCaracter() == ' ') {
                livres++;
            }
        }
    }
    return livres;
}
void Fabrica::colocarElementosAleatorios(int quantidade, char tipoElemento) {
    int maximoPossivel = min(quantidade, contarCelulasLivres());
    int colocados = 0;
    while (colocados < maximoPossivel) {
        int l = rand() % linhas;
        int c = rand() % colunas;
        if (mapa[l][c]->getTerreno()->getCaracter() == ' ') {
            Terreno* novoTerreno = nullptr;
            if (tipoElemento == '#') {
                novoTerreno = new Cratera();
            } else {
                int qtd = Settings::deposito_quantidade_min +
                          rand() % (Settings::deposito_quantidade_max - Settings::deposito_quantidade_min + 1);
                Item* novoItem = nullptr;
                if (tipoElemento == 'f') {
                    novoItem = new Ferro();
                } else if (tipoElemento == 'S') {
                    novoItem = new SilicioBruto();
                } else if (tipoElemento == 'g') {
                    novoItem = new Gelo();
                }
                if (novoItem != nullptr) {
                    novoTerreno = new Deposito(novoItem, qtd);
                }
            }
            if (novoTerreno != nullptr) {
                mapa[l][c]->setTerreno(novoTerreno);
                colocados++;
            }
        }
    }
}
int Fabrica::contarMaquinas() const {
    int total = 0;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            if (mapa[i][j]->getMaquina() != nullptr) {
                total++;
            }
        }
    }
    return total;
}
void Fabrica::avancaInstante() {
    instanteAtual++;

    // Fase 1: repor flags de movimento antes das maquinas atuarem
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            Maquina* m = mapa[i][j]->getMaquina();
            if (m != nullptr) {
                m->novoInstante();
            }
        }
    }

    // Fase 2: calcular celula de destino e executar a atuacao de cada maquina
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            Maquina* m = mapa[i][j]->getMaquina();
            if (m != nullptr) {
                int dl = i;
                int dc = j;
                char dir = m->getDirecaoSaida();
                if (dir == 'c') dl--;
                else if (dir == 'b') dl++;
                else if (dir == 'e') dc--;
                else if (dir == 'd') dc++;

                Celula* destino = getCelula(dl, dc);
                m->opera(*this, mapa[i][j], destino);
            }
        }
    }

    ultimoEvento = "Avancou para instante " + to_string(instanteAtual);
}
void Fabrica::avancarInstantes(int n) {
    for (int k = 0; k < n; ++k) {
        avancaInstante();
    }
}
void Fabrica::registarEnvioTerra(char tipoItem) {
    if (tipoItem == 'f') enviadosFerro++;
    else if (tipoItem == 'S') enviadosSilicioBruto++;
    else if (tipoItem == 'g') enviadosGelo++;
    else if (tipoItem == 'p') enviadosPlacaFerro++;
    else if (tipoItem == 'i') enviadosSilicioPuro++;
    else if (tipoItem == 'a') enviadosAgua++;
    else if (tipoItem == 'k') enviadosKit++;
}
string Fabrica::obterEstado() const {
    ostringstream oss;
    oss << "\n=== Estado da Fabrica ===\n"
        << "Instante:    " << instanteAtual << '\n'
        << "Dimensoes:   " << linhas << "x" << colunas << '\n'
        << "Creditos:    " << creditos << '\n'
        << "Engenheiros: 0\n"
        << "Maquinas (" << contarMaquinas() << "):\n";
    bool temMaquinas = false;
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            Maquina* m = mapa[i][j]->getMaquina();
            if (m != nullptr) {
                temMaquinas = true;
                char coordL = static_cast<char>('A' + i);
                char coordC = static_cast<char>('A' + j);
                oss << "  [" << coordL << coordC << "] " << m->getInfoDetalhada(5) << '\n';
            }
        }
    }
    if (!temMaquinas) {
        oss << "  (nenhuma maquina instalada)\n";
    }
    oss << "Itens enviados para a Terra:\n"
        << "  Minerio de Ferro (f): " << enviadosFerro << '\n'
        << "  Silicio Bruto (S):    " << enviadosSilicioBruto << '\n'
        << "  Gelo (g):             " << enviadosGelo << '\n'
        << "  Placa de Ferro (p):   " << enviadosPlacaFerro << '\n'
        << "  Silicio Puro (i):     " << enviadosSilicioPuro << '\n'
        << "  Agua (a):             " << enviadosAgua << '\n'
        << "  Kit de Habitat (k):   " << enviadosKit << '\n';
    return oss.str();
}
string Fabrica::obterInfoPosicao(int l, int c, int maxItens) const {
    Celula* cel = getCelula(l, c);
    if (cel == nullptr) {
        return "Erro: Posicao fora dos limites da fabrica.\n";
    }
    char coordL = static_cast<char>('A' + l);
    char coordC = static_cast<char>('A' + c);
    ostringstream oss;
    oss << "\n--- Posicao " << coordL << coordC << " ---\n"
        << "Terreno: " << cel->getTerreno()->getDescricao() << '\n';
    Maquina* m = cel->getMaquina();
    if (m != nullptr) {
        oss << "Maquina: " << m->getInfoDetalhada(maxItens) << '\n';
    } else {
        oss << "Maquina: Nenhuma\n";
    }
    return oss.str();
}
void Fabrica::desenhar(Ecra& ecra) const {
    ecra.limpar();
    if (!criada) {
        ecra.posicionarCursor(0, 0);
        ecra.escrever("Fabrica nao criada. Use 'fabrica <nl> <nc>' ou 'carrega <ficheiro>'.");
        return;
    }
    ecra.posicionarCursor(0, 2);
    for (int j = 0; j < colunas; ++j) {
        ecra.escrever(static_cast<char>('A' + j));
    }
    ecra.desenharMoldura(1, 1, linhas + 2, colunas + 2);
    for (int i = 0; i < linhas; ++i) {
        ecra.posicionarCursor(i + 2, 0);
        ecra.escrever(static_cast<char>('A' + i));
        for (int j = 0; j < colunas; ++j) {
            ecra.posicionarCursor(i + 2, j + 2);
            ecra.escrever(mapa[i][j]->getCaracterParaEcra());
        }
    }
    int margemPainel = colunas + 5;
    int larguraPainel = Settings::ecra_max_colunas - margemPainel;
    if (larguraPainel >= 25) {
        ecra.desenharMoldura(1, margemPainel, 10, larguraPainel);
        ecra.posicionarCursor(2, margemPainel + 2);
        ecra.escrever("Instante: " + to_string(instanteAtual));
        ecra.posicionarCursor(3, margemPainel + 2);
        ecra.escrever("Creditos: " + to_string(creditos));
        ecra.posicionarCursor(4, margemPainel + 2);
        ecra.escrever("Maquinas: " + to_string(contarMaquinas()));
        ecra.posicionarCursor(5, margemPainel + 2);
        ecra.escrever("Engenheiros: 0");
        ecra.posicionarCursor(7, margemPainel + 2);
        ecra.escrever("No ultimo instante:");
        ecra.posicionarCursor(8, margemPainel + 2);
        ecra.escrever(ultimoEvento.substr(0, static_cast<size_t>(larguraPainel - 4)));
    }
}
void Fabrica::limparMapa() {
    for (size_t i = 0; i < mapa.size(); ++i) {
        for (size_t j = 0; j < mapa[i].size(); ++j) {
            delete mapa[i][j];
        }
    }
    mapa.clear();
    mapa.shrink_to_fit();
    linhas = 0;
    colunas = 0;
}