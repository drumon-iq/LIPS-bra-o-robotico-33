#include <AccelStepper.h>
#include <WiFi.h>
#include <WiFiUdp.h>

// Wi-Fi
const char* ssid = "Lips";
const char* password = "sala3086";
const int localUdpPort = 4210;

WiFiUDP udp;
char incomingPacket[255];

// Motores
#define MOTOR1_STEP_PIN 13
#define MOTOR1_DIR_PIN  33
#define MOTOR1_SENSOR_PIN 23

#define MOTOR2_STEP_PIN 12
#define MOTOR2_DIR_PIN  32
#define MOTOR2_SENSOR_PIN 22

#define MOTOR3_STEP_PIN 14
#define MOTOR3_DIR_PIN  25
#define MOTOR3_SENSOR_PIN 21

const long recuoPassos = 400;
const int motorMaxSpeed = 500;
const int motorAcceleration = 200;

AccelStepper stepper1(AccelStepper::DRIVER, MOTOR1_STEP_PIN, MOTOR1_DIR_PIN);
AccelStepper stepper2(AccelStepper::DRIVER, MOTOR2_STEP_PIN, MOTOR2_DIR_PIN);
AccelStepper stepper3(AccelStepper::DRIVER, MOTOR3_STEP_PIN, MOTOR3_DIR_PIN);

struct MotorConfig {
    AccelStepper* stepper;
    int sensorPin;
};

MotorConfig motores[] = {
    {&stepper1, MOTOR1_SENSOR_PIN},
    {&stepper2, MOTOR2_SENSOR_PIN},
    {&stepper3, MOTOR3_SENSOR_PIN}
};

enum CalibState {
    IDLE,
    MOVING_TO_SENSOR,
    RECEDING,
    DONE
};

CalibState motorStates[3] = {IDLE, IDLE, IDLE};
int motorAtualEmCalibracao = 0;
const int totalMotores = 3;

bool calibracaoConcluida = false;

void setup() {
    Serial.begin(115200);

    pinMode(MOTOR1_SENSOR_PIN, INPUT_PULLUP);
    pinMode(MOTOR2_SENSOR_PIN, INPUT_PULLUP);
    pinMode(MOTOR3_SENSOR_PIN, INPUT_PULLUP);

    for (int i = 0; i < totalMotores; i++) {
        motores[i].stepper->setMaxSpeed(motorMaxSpeed);
        motores[i].stepper->setAcceleration(motorAcceleration);
    }

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("WiFi conectado");
    udp.begin(localUdpPort);
}

void loop() {
    // Roda os motores sempre
    stepper1.run();
    stepper2.run();
    stepper3.run();

    // Etapa 1: Calibração
    if (!calibracaoConcluida) {
        executarCalibracao();
        return;
    }

    // Etapa 2: Processa pacotes UDP
    int packetSize = udp.parsePacket();
    if (packetSize) {
        int len = udp.read(incomingPacket, 255);
        if (len > 0) {
            incomingPacket[len] = 0;
            processaMovimento(incomingPacket);
        }
    }
}

// Executa a calibração com sua lógica atual
void executarCalibracao() {
    if (motorAtualEmCalibracao >= totalMotores) {
        calibracaoConcluida = true;
        Serial.println(">> Calibração concluída!");
        return;
    }

    int i = motorAtualEmCalibracao;
    CalibState estadoAtual = motorStates[i];

    if (estadoAtual == IDLE) {
        Serial.printf("Iniciando calibração do motor %d\n", i+1);
        motores[i].stepper->moveTo(-10000000);
        motorStates[i] = MOVING_TO_SENSOR;
    } else if (estadoAtual == MOVING_TO_SENSOR) {
        if (digitalRead(motores[i].sensorPin) == LOW) {
            Serial.printf("Motor %d atingiu o sensor\n", i+1);
            motores[i].stepper->setCurrentPosition(0);
            motores[i].stepper->moveTo(recuoPassos);
            motorStates[i] = RECEDING;
        }
    } else if (estadoAtual == RECEDING) {
        if (motores[i].stepper->distanceToGo() == 0) {
            Serial.printf("Motor %d calibrado\n", i+1);
            motorStates[i] = DONE;
            motorAtualEmCalibracao++;
        }
    }
}

// Interpreta dados "X:valor,Y:valor"
void processaMovimento(const char* data) {
    int x = 0, y = 0;
    sscanf(data, "X:%d,Y:%d", &x, &y);

    // Sensibilidade (ajustável)
    int limiar = 2000;

    // Converter aceleração em passos (de forma proporcional)
    int deslocamentoX = map(constrain(x, -17000, 17000), -17000, 17000, -300, 300);
    int deslocamentoY = map(constrain(y, -17000, 17000), -17000, 17000, -300, 300);

    // Mover motores suavemente
    stepper1.moveTo(stepper1.currentPosition() + deslocamentoX);  // frente/trás
    stepper2.moveTo(stepper2.currentPosition() + deslocamentoY);  // esquerda/direita
}
