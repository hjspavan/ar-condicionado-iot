#include <Arduino.h>
#include "api_clima.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <WiFi.h>

static dadosClima cacheClima;
static const char* ENDERECO_API = "https://api.open-meteo.com/v1/forecast?latitude=-23.6229&longitude=-46.5548&current=temperature_2m,relative_humidity_2m";

bool atualizarDadosClima()
{
  if (WiFi.status() != WL_CONNECTED)
  {
    cacheClima.erro = true;
    return false;
  }

  String jsonClima = pedirDadosClimaApi();
  if (jsonClima.isEmpty())
  {
    cacheClima.erro = true;
    Serial.println("Erro ao obter dados do clima: resposta vazia");
    return false;
  }

  JsonDocument docClima;
  JsonDocument filtroClima;
  filtroClima["current"]["temperature_2m"] = true;
  filtroClima["current"]["relative_humidity_2m"] = true;

  DeserializationError status = deserializeJson(
      docClima, jsonClima, DeserializationOption::Filter(filtroClima));

  if (status)
  {
    Serial.printf("Erro JSON: %s\n", status.c_str());
    cacheClima.erro = true;
    return false;
  }

  if (docClima["current"]["temperature_2m"].isNull() ||
      docClima["current"]["relative_humidity_2m"].isNull())
  {
    cacheClima.erro = true;
    return false;
  }

  cacheClima.temperaturaExterna = docClima["current"]["temperature_2m"].as<float>();
  cacheClima.umidadeExterna = docClima["current"]["relative_humidity_2m"].as<float>();
  cacheClima.valido = true;
  cacheClima.sucesso = true;
  cacheClima.erro = false;
  return true;
}

dadosClima obterDadosClima()
{
  return cacheClima;
}

String pedirDadosClimaApi()
{
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient httpClima;
  httpClima.setTimeout(5000);
  httpClima.setConnectTimeout(5000);

  if (!httpClima.begin(client, ENDERECO_API))
  {
    return "";
  }

  int HTTPCode = httpClima.GET();
  String resposta = "";

  if (HTTPCode == HTTP_CODE_OK)
  {
    resposta = httpClima.getString();
  }
  else
  {
    Serial.printf("Erro HTTP clima: %d\n", HTTPCode);
  }

  httpClima.end();
  return resposta;
}