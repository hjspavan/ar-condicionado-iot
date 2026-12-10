#include <Arduino.h>
#include "api_clima.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <WiFi.h>

static dadosClima cacheClima;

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
    return false;
    Serial.println("Erro ao obter dados do clima: resposta vazia");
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
  cacheClima.erro = false;
  return true;

}

dadosClima obterDadosClima() 
{ 
  return cacheClima; 
}

String pedirDadosClimaApi()
{
  httpClima.setTimeout(5000);
  httpClima.setConnectTimeout(5000);

  String resposta = "";

  WiFiClientSecure client;

  HTTPClient httpClima;

  httpClima.begin(client, enderecoApi);

  int HTTPCode = httpClima.GET();

  if (HTTPCode == HTTP_CODE_OK)
  {
    resposta = httpClima.getString();
    httpClima.end();
    return resposta;
  }
  else
  {
    resposta = "Erro ao consultar a URL: " + String(HTTPCode);
    httpClima.end();
    return resposta;
  }

  resposta = httpClima.getString();
  httpClima.end();
  return resposta;
}