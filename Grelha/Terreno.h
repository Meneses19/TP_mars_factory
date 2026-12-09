//
// Created by guilh on 16/10/2026.
//

#ifndef TP_MARS_FACTORY_TERRENO_H
#define TP_MARS_FACTORY_TERRENO_H
#include <string>
using namespace std;
class Terreno {
public:
    virtual ~Terreno() = default;
    virtual Terreno* clone() const = 0;
    virtual char getCaracter() const = 0;
    virtual bool aceitaMaquina() const = 0;
    virtual string getDescricao() const = 0;
};
#endif // TP_MARS_FACTORY_TERRENO_H