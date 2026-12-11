#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

#ifndef PIN_SDA
#define PIN_SDA 21
#endif

#ifndef PIN_SCL
#define PIN_SCL 22
#endif

const uint32_t PINO_BOOT = 16;
const uint32_t LED_VERMELHO = 2;
const uint32_t LED_VERDE = 4;

bool estadoAtualBotao = false;
bool ultimoEstadoBotao = false;
bool estadoLedVermelho = false;
bool estadoLedVerde = false;

struct EstadoSistema {
    float tempInterna = 0.0;
    float umidadeInterna = 0.0;
    float tempExterna = 0.0;
    float tempAlvo = 23.0;
    String modoOperacao = "OFF";
    bool modoNoite = false;
    bool wifiConectado = false;
    bool erroDHT = false;
    bool erroAPI = false;
    bool alertaCritico = false;
};

static void estadoLeds();
static void botaoPressionado();
static void escreverLinhaLcd(uint8_t linha, const char *texto);
void iniciarDisplay();
void avancarTelaManual();
void atualizarDisplay(const EstadoSistema &estado);

#endif