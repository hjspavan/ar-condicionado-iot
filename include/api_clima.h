#ifndef API_CLIMA_H
#define API_CLIMA_H

#include <Arduino.h>

struct dadosClima
{
    float temperaturaExterna = 0.0;
    float umidadeExterna = 0.0;
    bool valido = false;
    bool sucesso = false;
    bool erro = false;
};

bool atualizarDadosClima();
dadosClima obterDadosClima();
String pedirDadosClimaApi();

#endif