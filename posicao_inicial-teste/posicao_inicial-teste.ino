#include <AccelStepper.h>

// Defina as pinagens para cada motor
#define MOTOR1_STEP_PIN 13
#define MOTOR1_DIR_PIN  33
#define MOTOR1_SENSOR_PIN 23

#define MOTOR2_STEP_PIN 12
#define MOTOR2_DIR_PIN  32
#define MOTOR2_SENSOR_PIN 22

#define MOTOR3_STEP_PIN 14
#define MOTOR3_DIR_PIN  25
#define MOTOR3_SENSOR_PIN 21

// Parâmetros de controle
const long recuoPassos = 400;
const int motorMaxSpeed = 500;
const int motorAcceleration = 200;

// Crie objetos AccelStepper para cada motor
AccelStepper stepper1(AccelStepper::DRIVER, MOTOR1_STEP_PIN, MOTOR1_DIR_PIN);
AccelStepper stepper2(AccelStepper::DRIVER, MOTOR2_STEP_PIN, MOTOR2_DIR_PIN);
AccelStepper stepper3(AccelStepper::DRIVER, MOTOR3_STEP_PIN, MOTOR3_DIR_PIN);

// Estrutura para agrupar o motor, sensor e o objeto AccelStepper
struct MotorConfig {
    AccelStepper* stepper;
    int sensorPin;
};

// Crie um array de configurações para facilitar a iteração
MotorConfig motores[] = {
    {&stepper1, MOTOR1_SENSOR_PIN},
    {&stepper2, MOTOR2_SENSOR_PIN},
    {&stepper3, MOTOR3_SENSOR_PIN}
};

// Estados possíveis para a máquina de estados de calibração
enum CalibState {
    IDLE,
    MOVING_TO_SENSOR,
    RECEDING,
    DONE
};

// Array para guardar o estado de cada motor
CalibState motorStates[3] = {IDLE, IDLE, IDLE};

// Controla qual motor está sendo calibrado no momento (0, 1, ou 2)
int motorAtualEmCalibracao = 0;
const int totalMotores = 3;

void setup() {
    Serial.begin(9600);
    
    pinMode(MOTOR1_SENSOR_PIN, INPUT_PULLUP);
    pinMode(MOTOR2_SENSOR_PIN, INPUT_PULLUP);
    pinMode(MOTOR3_SENSOR_PIN, INPUT_PULLUP);

    for (int i = 0; i < totalMotores; i++) {
        motores[i].stepper->setMaxSpeed(motorMaxSpeed);
        motores[i].stepper->setAcceleration(motorAcceleration);
    }
    
    Serial.println("Pronto para iniciar calibração sequencial (direção invertida).");
}

void loop() {
    // As funções run() devem ser chamadas sempre
    stepper1.run();
    stepper2.run();
    stepper3.run();

    // Se a calibração terminou, não faz mais nada.
    if (motorAtualEmCalibracao >= totalMotores) {
        return;
    }

    int i = motorAtualEmCalibracao;
    CalibState estadoAtual = motorStates[i];

    // Gerencia a máquina de estados APENAS para o motor atual
    if (estadoAtual == IDLE) {
        iniciarCalibracao(i);
    } 
    else if (estadoAtual == MOVING_TO_SENSOR) {
        if (digitalRead(motores[i].sensorPin) == LOW) {
            Serial.print("Motor ");
            Serial.print(i + 1);
            Serial.println(" atingiu o sensor, recuando...");
            
            motores[i].stepper->setCurrentPosition(0);
            
            // --- MUDANÇA 2: Inverte a direção do recuo ---
            // Agora o recuo é na direção positiva, afastando-se do sensor.
            motores[i].stepper->moveTo(recuoPassos);
            
            motorStates[i] = RECEDING;
        }
    } 
    else if (estadoAtual == RECEDING) {
        if (motores[i].stepper->distanceToGo() == 0) {
            Serial.print("Motor ");
            Serial.print(i + 1);
            Serial.println(" calibrado.");
            motorStates[i] = DONE;

            motorAtualEmCalibracao++; // Avança para o próximo motor

            if (motorAtualEmCalibracao >= totalMotores) {
                Serial.println("--- Calibração de todos os motores concluída! ---");
            }
        }
    }
}

void iniciarCalibracao(int motorIndex) {
    Serial.print("Iniciando calibração do Motor ");
    Serial.println(motorIndex + 1);
    
    // --- MUDANÇA 1: Inverte a direção do movimento inicial ---
    motores[motorIndex].stepper->moveTo(-10000000);
    
    motorStates[motorIndex] = MOVING_TO_SENSOR;
}