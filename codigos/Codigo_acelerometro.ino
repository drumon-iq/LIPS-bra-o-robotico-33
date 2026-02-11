#include <Wire.h>
#include <MPU6050.h>
#include <WiFi.h>
#include <WiFiUdp.h>

// Configurações de Wi-Fi
const char* ssid = "Lips";
const char* password = "sala3086";

// Configuração do destino UDP
const char* udp_dest_ip = "192.168.1.100"; // IP de destino (outro ESP32 ou computador)
const int udpPort = 4210;

WiFiUDP udp;
MPU6050 mpu;

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Inicializa o I2C e o sensor
  Wire.begin();           // Padrão do ESP32: SDA = GPIO 21, SCL = GPIO 22
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("❌ MPU6050 não conectado!");
  } else {
    Serial.println("✅ MPU6050 conectado com sucesso.");
  }

  // Conectar ao Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Conectando ao Wi-Fi");
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    if (++tentativas > 15) {
      Serial.println("\n❌ Falha ao conectar ao Wi-Fi.");
      return;
    }
  }

  Serial.println("\n✅ Conectado ao Wi-Fi!");
  Serial.print("Endereço IP local: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Formata os dados como string
  char msg[50];
  snprintf(msg, sizeof(msg), "X:%d,Y:%d", ax, ay);

  // Envia os dados via UDP
  udp.beginPacket(udp_dest_ip, udpPort);
  udp.write((const uint8_t*)msg, strlen(msg));  // ← Conversão correta
  udp.endPacket();

  // Mostra os dados no Serial Monitor
  Serial.println(msg);

  delay(100);  // Intervalo de envio
}
