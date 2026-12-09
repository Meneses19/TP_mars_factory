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
      creditos(0),
      instanteAtual(0),
      criada(false),
      enviadosFerro(0),
      enviadosSilicioBruto(0),
      enviadosGelo(0),
      enviadosPlacaFerro(0),
      enviadosSilicioPuro(0),
      enviadosAgua(0),
      enviadosKit(0),
      ultimoEvento("Aguardando criacao"),
      proximoIdEngenheiro(1) {}
Fabrica::Fabrica(const Fabrica& outro)
    : linhas(outro.linhas),
      colunas(outro.colunas),
      creditos(outro.creditos),
      instanteAtual(outro.instanteAtual),
      criada(outro.criada),
      enviadosFerro(outro.enviadosFerro),
      enviadosSilicioBruto(outro.enviadosSilicioBruto),
      enviadosGelo(outro.enviadosGelo),
      enviadosPlacaFerro(outro.enviadosPlacaFerro),
      enviadosSilicioPuro(outro.enviadosSilicioPuro),
      enviadosAgua(outro.enviadosAgua),
      enviadosKit(outro.enviadosKit),
      ultimoEvento(outro.ultimoEvento),
      engenheiros(outro.engenheiros),
      proximoIdEngenheiro(outro.proximoIdEngenheiro) {
    mapa.resize(linhas);
    for (int i = 0; i < linhas; ++i) {
        mapa[i].resize(colunas, nullptr);
        for (int j = 0; j < colunas; ++j) {
            if (outro.mapa[i][j] != nullptr) {
                mapa[i][j] = new Celula(*outro.mapa[i][j]);
            }
        }
    }
}
void Fabrica::swap(Fabrica& outro) noexcept {
    using std::swap;
    swap(mapa, outro.mapa);
    swap(linhas, outro.linhas);
    swap(colunas, outro.colunas);
    swap(creditos, outro.creditos);
    swap(instanteAtual, outro.instanteAtual);
    swap(criada, outro.criada);
    swap(enviadosFerro, outro.enviadosFerro);
    swap(enviadosSilicioBruto, outro.enviadosSilicioBruto);
    swap(enviadosGelo, outro.enviadosGelo);
    swap(enviadosPlacaFerro, outro.enviadosPlacaFerro);
    swap(enviadosSilicioPuro, outro.enviadosSilicioPuro);
    swap(enviadosAgua, outro.enviadosAgua);
    swap(enviadosKit, outro.enviadosKit);
    swap(ultimoEvento, outro.ultimoEvento);
    swap(engenheiros, outro.engenheiros);
    swap(proximoIdEngenheiro, outro.proximoIdEngenheiro);
}
Fabrica& Fabrica::operator=(Fabrica outro) {
    swap(outro);
    return *this;
}
void Fabrica::libertarTodosEngenheiros() {
    for (Engenheiro& eng : engenheiros) {
        eng.libertar();
    }
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            Maquina* m = mapa[i][j]->getMaquina();
            if (m != nullptr) {
                m->limparEngenheiros();
            }
        }
    }
    ultimoEvento = "Estado recuperado (engenheiros livres)";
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
    engenheiros.clear();
    proximoIdEngenheiro = 1;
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
    engenheiros.clear();
    proximoIdEngenheiro = 1;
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
    for (Engenheiro& eng : engenheiros) {
        if (eng.estaAtribuidoA(l, c)) {
            eng.libertar();
        }
    }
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
    for (int i = 0; i < linhas; ++i) {
        for (int j = 0; j < colunas; ++j) {
            Maquina* m = mapa[i][j]->getMaquina();
            if (m != nullptr) {
                m->novoInstante();
            }
        }
    }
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
    if (!engenheiros.empty()) {
        int totalSalarios = static_cast<int>(engenheiros.size()) * Settings::engenheiro_salario;
        creditos -= totalSalarios;
        if (creditos <= 0) {
            for (int i = 0; i < linhas; ++i) {
                for (int j = 0; j < colunas; ++j) {
                    Maquina* m = mapa[i][j]->getMaquina();
                    if (m != nullptr) {
                        m->limparEngenheiros();
                    }
                }
            }
            engenheiros.clear();
            ultimoEvento += " | Sem creditos: engenheiros abandonaram!";
        }
    }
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
        << "Engenheiros (" << engenheiros.size() << "):\n";
    if (engenheiros.empty()) {
        oss << "  (nenhum engenheiro contratado)\n";
    } else {
        for (const Engenheiro& eng : engenheiros) {
            oss << "  " << eng.getDescricao() << '\n';
        }
    }
    oss << "Maquinas (" << contarMaquinas() << "):\n";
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
string Fabrica::obterInfoPosicao(int l, int c, int raio) const {
    if (getCelula(l, c) == nullptr) {
        return "Erro: Posicao fora dos limites da fabrica.\n";
    }
    int r = max(0, raio);
    int lMin = max(0, l - r);
    int lMax = min(linhas - 1, l + r);
    int cMin = max(0, c - r);
    int cMax = min(colunas - 1, c + r);
    ostringstream oss;
    for (int i = lMin; i <= lMax; ++i) {
        for (int j = cMin; j <= cMax; ++j) {
            Celula* cel = mapa[i][j];
            char coordL = static_cast<char>('A' + i);
            char coordC = static_cast<char>('A' + j);
            oss << "\n--- Posicao " << coordL << coordC << " ---\n"
                << "Terreno: " << cel->getTerreno()->getDescricao() << '\n';
            Maquina* m = cel->getMaquina();
            if (m != nullptr) {
                oss << "Maquina: " << m->getInfoDetalhada(-1) << '\n';
            } else {
                oss << "Maquina: Nenhuma\n";
            }
        }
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
        ecra.escrever("Engenheiros: " + to_string(engenheiros.size()));
        ecra.posicionarCursor(7, margemPainel + 2);
        ecra.escrever("No ultimo instante:");
        ecra.posicionarCursor(8, margemPainel + 2);
        ecra.escrever(ultimoEvento.substr(0, static_cast<size_t>(larguraPainel - 4)));
    }
}
bool Fabrica::contratarEngenheiro(const string& nome, int& idCriado, string& erro) {
    if (creditos < Settings::engenheiro_custo_contratacao) {
        erro = "Creditos insuficientes para contratar um engenheiro.";
        return false;
    }
    creditos -= Settings::engenheiro_custo_contratacao;
    idCriado = proximoIdEngenheiro++;
    engenheiros.emplace_back(idCriado, nome);
    ultimoEvento = "Engenheiro #" + to_string(idCriado) + " (" + nome + ") contratado";
    return true;
}

bool Fabrica::atribuirEngenheiro(int id, int l, int c, string& erro) {
    Celula* cel = getCelula(l, c);
    if (cel == nullptr) {
        erro = "Posicao fora dos limites da fabrica.";
        return false;
    }
    Maquina* destino = cel->getMaquina();
    if (destino == nullptr) {
        erro = "Nao existe nenhuma maquina nessa posicao.";
        return false;
    }

    Engenheiro* alvo = nullptr;
    for (Engenheiro& eng : engenheiros) {
        if (eng.getId() == id) {
            alvo = &eng;
            break;
        }
    }
    if (alvo == nullptr) {
        erro = "Nao existe nenhum engenheiro com o ID " + to_string(id) + ".";
        return false;
    }
    if (alvo->estaAtribuidoA(l, c)) {
        erro = "O engenheiro ja esta atribuido a essa maquina.";
        return false;
    }

    if (alvo->estaAtribuido()) {
        Celula* celAnterior = getCelula(alvo->getLinhaMaquina(), alvo->getColunaMaquina());
        if (celAnterior != nullptr && celAnterior->getMaquina() != nullptr) {
            celAnterior->getMaquina()->removerEngenheiro();
        }
    }

    alvo->atribuir(l, c);
    destino->adicionarEngenheiro();

    char cl = static_cast<char>('A' + l);
    char cc = static_cast<char>('A' + c);
    ultimoEvento = "Engenheiro #" + to_string(id) + " atribuido a [" + string(1, cl) + string(1, cc) + "]";
    return true;
}

bool Fabrica::despedirEngenheiro(int id, string& erro) {
    for (size_t i = 0; i < engenheiros.size(); ++i) {
        if (engenheiros[i].getId() == id) {
            if (engenheiros[i].estaAtribuido()) {
                Celula* cel = getCelula(engenheiros[i].getLinhaMaquina(), engenheiros[i].getColunaMaquina());
                if (cel != nullptr && cel->getMaquina() != nullptr) {
                    cel->getMaquina()->removerEngenheiro();
                }
            }
            string nome = engenheiros[i].getNome();
            engenheiros.erase(engenheiros.begin() + static_cast<ptrdiff_t>(i));
            ultimoEvento = "Engenheiro #" + to_string(id) + " (" + nome + ") despedido";
            return true;
        }
    }
    erro = "Nao existe nenhum engenheiro com o ID " + to_string(id) + ".";
    return false;
}
void Fabrica::adicionarCreditos(int valor) {
    creditos += valor;
}

bool Fabrica::melhorarMaquina(int l, int c, int& custoPago, string& erro) {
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
    if (!m->podeMelhorar(erro)) {
        return false;
    }
    custoPago = m->getCustoMelhoria();
    if (creditos < custoPago) {
        erro = "Creditos insuficientes para melhorar esta maquina (custo: " +
               to_string(custoPago) + ").";
        return false;
    }
    creditos -= custoPago;
    m->aplicarMelhoria();

    char cl = static_cast<char>('A' + l);
    char cc = static_cast<char>('A' + c);
    ultimoEvento = "Maquina em [" + string(1, cl) + string(1, cc) + "] melhorada";
    return true;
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