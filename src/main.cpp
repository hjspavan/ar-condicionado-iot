#include <Arduino.h>
#include <WiFi.h>
#include "secrets.h"
#include "sensores.h"
#include "display.h"
#include "aws_mqtt.h"
#include "api_clima.h"

unsigned long ultimoTesteSensor = 0;
const unsigned long INTERVALO_TESTE_MS = 2500;
unsigned long ultimoTesteIR = 0;
bool estadoTesteIR = false;
bool testeIRAutomatico = false;

void setup() {
    Serial.begin(115200);
    delay(1500);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    Serial.print("Conectando ao WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(500);
    }

    Serial.println("\nWiFi conectado!");
    Serial.println("--- INICIANDO TESTES (DHT22 + IR + AWS) ---");

    inicializarSensores();
    iniciarConexao();
}

void loop() {
    atualizarConexao();

    if (millis() - ultimoTesteSensor >= INTERVALO_TESTE_MS) {
        ultimoTesteSensor = millis();
        DadosSensores dados = lerSensores();

        Serial.printf("Temp: %.1f C | Umid: %.1f %%\n",
                      dados.temperatura,
                      dados.umidade);
    }

    if (Serial.available() > 0) {
        char cmd = Serial.read();
        if (cmd == '1') {
            testeIRAutomatico = false;
            estadoTesteIR = true;
            definirEstadoAr(true, 22);
            Serial.println("[TESTE IR] Sinal enviado: LIGAR Fujitsu 22C");
        } else if (cmd == '0') {
            testeIRAutomatico = false;
            estadoTesteIR = false;
            definirEstadoAr(false, 22);
            Serial.println("[TESTE IR] Sinal enviado: DESLIGAR Fujitsu");
        } else if (cmd == '2') {
            testeIRAutomatico = !testeIRAutomatico;
            ultimoTesteIR = millis();
            if (testeIRAutomatico) {
                estadoTesteIR = !estadoTesteIR;
                definirEstadoAr(estadoTesteIR, 22);
                Serial.printf("[TESTE IR AUTO INICIADO] %s\n",
                              estadoTesteIR ? "LIGAR (22C)" : "DESLIGAR");
            } else {
                Serial.println("[TESTE IR AUTO PARADO]");
            }
        }
    }

    if (testeIRAutomatico && (millis() - ultimoTesteIR >= 5000)) {
        ultimoTesteIR = millis();
        estadoTesteIR = !estadoTesteIR;
        definirEstadoAr(estadoTesteIR, 22);
        Serial.printf("[TESTE IR AUTO - GPIO 6] Comando enviado: %s\n",
                      estadoTesteIR ? "LIGAR (22C)" : "DESLIGAR");
    }
}