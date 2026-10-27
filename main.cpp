#include "Fabrica/Fabrica.h"
#include "Utils/Ecra.h"
#include <iostream>

using namespace std;

    int main() {
        Fabrica fabrica;
        Ecra ecra;
        // A fábrica envia o estado atual para o ecrã
        fabrica.desenhar(ecra);
        // O ecrã imprime o seu buffer na consola
        ecra.mostra();

        return 0;
    }