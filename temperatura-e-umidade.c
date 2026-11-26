#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Configuração do LCD no endereço I2C 0x27 (padrão para a maioria dos módulos)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Configuração do DHT
#define PINODHT 12 // Pino do sensor
#define TIPODHT DHT11 // Troque para DHT22 se usar esse modelo

DHT dht(PINODHT, TIPODHT);

void setup() {
 // Inicializa LCD
 lcd.init();
 lcd.backlight();

 lcd.setCursor(0, 0);
 lcd.print("SISTEMAS");
 lcd.setCursor(0, 1);
 lcd.print("COMPUTACIONAIS");
 delay(3000);
 lcd.clear();

 // Inicializa DHT
 dht.begin();
}

void loop() {
 delay(2000); // DHT11 precisa de ~2s entre leituras

 float h = dht.readHumidity();
 float t = dht.readTemperature();

 // Verifica se leitura falhou
 if (isnan(h) || isnan(t)) {
 lcd.clear();
 lcd.setCursor(0, 0);
 lcd.print("Erro no sensor");
 return;
 }

 // Mostra no LCD
 lcd.setCursor(0, 0);
 lcd.print("Umid: ");
 lcd.print(h, 1); // 1 casa decimal
 lcd.print("% "); // espaço extra limpa sobra

 lcd.setCursor(0, 1);
 lcd.print("Temp: ");
 lcd.print(t, 1); // 1 casa decimal
 lcd.print((char)223); // símbolo de grau °
 lcd.print("C "); // espaço extra limpa sobra
}
