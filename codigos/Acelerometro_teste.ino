#include <Wire.h>
#include <MPU6050.h>

MPU6050 acelerometro;

void setup() {
  Serial.begin(9600);

  // Inicializa o I2C nos pinos personalizados (SDA = 5, SCL = 4)
  Wire.begin(4, 5);

  Serial.println("Inicializando o acelerômetro MPU6050...");

  acelerometro.initialize();

  if (acelerometro.testConnection()) {
    Serial.println("MPU6050 conectado com sucesso!");
  } else {
    Serial.println("Erro ao conectar ao MPU6050.");
    while (1);  // Trava se não encontrar o sensor
  }
}

void loop() {
  int16_t ax, ay, az;
  acelerometro.getAcceleration(&ax, &ay, &az);

  Serial.print("Acelerometro X: "); Serial.print(ax);
  Serial.print(" | Y: "); Serial.print(ay);
  Serial.print(" | Z: "); Serial.println(az);

  delay(500);  // Aguarda meio segundo
}
