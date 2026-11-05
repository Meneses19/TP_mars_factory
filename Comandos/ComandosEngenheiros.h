//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_COMANDOSENGENHEIROS_H
#define TP_MARS_FACTORY_COMANDOSENGENHEIROS_H
using namespace std;

class ComandoEngenheiros : public Comando {
public:
    bool executa(Fabrica* fabrica, const vector<string>& args) override;
};
#endif //TP_MARS_FACTORY_COMANDOSENGENHEIROS_H