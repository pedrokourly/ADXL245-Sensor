#include <Arduino.h>
#include <SPI.h>

int lerSPI(int endereco);
float converterParaG(int x0, int x1);

void setup() {
  Serial.begin(9600);
  SPI.begin();
  SPI.beginTransaction(SPISettings(500000, MSBFIRST, SPI_MODE3));
  pinMode(40, OUTPUT);

  // Ligar o sensor e configurar formato de saida dos dados
  digitalWrite(40, LOW); 
  SPI.transfer(0x31);
  SPI.transfer(0x08); 
  digitalWrite(40, HIGH);
  digitalWrite(40, LOW); 
  SPI.transfer(0x2D);
  SPI.transfer(0x08); 
  digitalWrite(40, HIGH);
}

void loop() {

  int x0 = lerSPI(0xB2);
  int x1 = lerSPI(0xB3);
  int y0 = lerSPI(0xB4);
  int y1 = lerSPI(0xB5);
  int z0 = lerSPI(0xB6);
  int z1 = lerSPI(0xB7);

  float x_g = converterParaG(x0, x1);
  float y_g = converterParaG(y0, y1);
  float z_g = converterParaG(z0, z1);

  Serial.print("X:"); 
  Serial.print(x_g);
  Serial.print(" , ");

  Serial.print("Y:"); 
  Serial.print(y_g);
  Serial.print(" , ");

  Serial.print("Z:"); 
  Serial.println(z_g);

  delay(200);
}

int lerSPI(int endereco) {

  digitalWrite(40, LOW); 
  SPI.transfer(endereco);
  int valor = SPI.transfer(0x00); 
  digitalWrite(40, HIGH);

  return valor;
}

float converterParaG(int x0, int x1) {
  int16_t data = (x1 << 8) | x0;
  float g = data * 0.004; // (0,004g)

  return g;
}