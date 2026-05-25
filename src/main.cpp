
#include <Arduino.h>
#include <DHT.h>

#define PIN_DHT 5
#define TIPO_DHT DHT22

DHT dht(PIN_DHT, TIPO_DHT);

void setup()
{
    Serial.begin(115200);
    Serial.println();
    Serial.println("====== Sensor DHT 22 ========");

    dht.begin();

    Serial.println("Sensor iniciado");
    Serial.println("=============================");
}

void loop()
{
    delay(2000);

    float umidade = dht.readHumidity();
    float tempCelsius = dht.readTemperature();
    float tempFahrenheit = dht.readTemperature(true);

    if (isnan(umidade) || isnan(tempCelsius))
    {
        Serial.println("Falha ao iniciar o Sensor");
        Serial.println("Verifique a conexão ");
    }

    float sensacaoTerm = dht.computeHeatIndex(tempCelsius, umidade, false);

    Serial.printf("Temperatura: %.1f ºC | %.1f ºF\n\r", tempCelsius, tempFahrenheit);
    Serial.printf("Umidaed: %.0f %\n", umidade);
    Serial.printf("Sensação terminca: %.1f ºC\n", sensacaoTerm);
    Serial.print("------------------------------------------------\n");
}
