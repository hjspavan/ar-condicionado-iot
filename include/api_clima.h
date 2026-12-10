#ifndef API_CLIMA_H
#define API_CLIMA_H

#include <Arduino.h>

bool atualizarDadosClima();
dadosClima obterDadosClima();
String pedirDadosClimaApi();

struct dadosClima
{
    float temperaturaExterna;
    float umidadeExterna;
    bool sucesso = false;
    bool erro = false;
};


#endif