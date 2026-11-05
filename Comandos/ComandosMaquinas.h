//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOSMAQUINAS_H
#define TP_MARS_FACTORY_COMANDOSMAQUINAS_H

using namespace std;

class ComandoMaquinas : public Comando {
public:
    bool executa(Fabrica* fabrica, const vector<string>& args) override;
};
#endif //TP_MARS_FACTORY_COMANDOSMAQUINAS_H