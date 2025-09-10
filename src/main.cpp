#include <Arduino.h>
#include <SPI.h>

void setup() {
  Serial.begin(9600);
  SPI.begin();
  digitalWrite(PIN_SPI_MOSI, OUTPUT);
  digitalWrite(PIN_SPI_MISO, INPUT);
  digitalWrite(PIN_SPI_SCK, OUTPUT);
  digitalWrite(42, OUTPUT);

  int endereco = 0x32;
  Serial.print("Enviando valor por SPI ");
  Serial.println(endereco);
}

void loop() {
  digitalWrite(42, LOW); 
  SPI.beginTransaction(SPISettings(14000000, MSBFIRST, SPI_MODE3));
  SPI.transfer(0xB2); 
  int valor = SPI.transfer(0x00);
  SPI.endTransaction();
  digitalWrite(42, HIGH); 
  Serial.print("Valor recebido por SPI: ");
  Serial.println(valor);
  delay(1000);
}
