#include <Arduino.h>
#include "sensores.h"
#include <WiFi.h>
#include "display.h"

void setup() {
    
  Serial.begin(115200);
  WiFi.begin(nomeRedeWiFi, senhaRedeWiFi);

  Serial.println("Conectando ao WiFi.");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    delay(500);

    Serial.begin(115200);
    delay(1500);
    Serial.println("\n--- INICIANDO TESTE DHT22 ---");

    inicializarSensores();
}
}
void loop() {
    DadosSensores dados = lerSensores();

    Serial.printf("Temp: %.1f C | Umid: %.1f %%\n",
                  dados.temperatura,
                  dados.umidade);

    delay(2500);
}