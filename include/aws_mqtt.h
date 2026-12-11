#ifndef AWS_MQTT_H
#define AWS_MQTT_H

#include <Arduino.h>

void iniciarConexao();
void atualizarConexao();
void enviarTelemetria();

#include <ConectividadeESP32.h>
#include <ArduinoJson.h>
#include <time.h>
#include <math.h>
#include "secrets.h"
#include "sensores.h"

static void aoSalvarPortal(const String &ssid);
static void aoConectarWiFi();
static void aoDesconectarWiFi();
static void verificarBotao();
static void aoConectarMQTT();
static void aoDesconectarMQTT();
static void aoReceberMensagemMQTT(const char *topico, const String &mensagem);
static time_t tempoAgora_posix();

const uint8_t QNT_FALHAS_ABRIR_PORTAL = 3;
const uint32_t TEMPO_PORTAL_SEG = 120;

#define FUSO_HORARIO_LOCAL "<-03>3"
#define SERVIDOR_NTP_1 "pool.ntp.org"
#define SERVIDOR_NTP_2 "time.google.com"
const time_t TIMESTAMP_MINIMO = 1767225600;

ConfigTopicos topicos = {TOPICO_PUB, 2, TOPICO_SUB, 2};

const int PINO_BOOT = 0;
const uint32_t TEMPO_BOTAO_ABRIR_PORTAL_MS = 3000;

#endif
