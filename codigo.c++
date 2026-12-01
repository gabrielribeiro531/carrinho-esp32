
#define IN1 18
#define IN2 21
#define portaServo 26

#include <ESP32Servo.h>
#include "BluetoothSerial.h"

int angulo = 90;

unsigned long tempoAtual;
unsigned long tempoAnterior = 0;

BluetoothSerial SerialBT;
Servo servo;

char entrada;

bool esquerda = false;
bool direita = false;

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  Serial.begin(9600);
  SerialBT.begin("Carrinho Gustavo&Gabriel");

  servo.setPeriodHertz(50);
  servo.attach(portaServo);
  servo.write(angulo);
}

void andarFrente() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void andarPraTras() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void loop() {
  if(SerialBT.hasClient()) {
    SerialBT.println("ESP32 conectado");
  }
  tempoAtual = millis();

  while (SerialBT.available() > 0) {
    entrada = SerialBT.read();

    switch (entrada) {
      case 'F':
        andarFrente();
        break;

      case 'B':
        andarPraTras();
        break;

      case 'L':
        esquerda = true;
        direita = false;
        break;

      case 'R':
        direita = true;
        esquerda = false;
        break;

      case 'S':
        digitalWrite(IN1, LOW);
        digitalWrite(IN2, LOW);
        break;
        
      default:
        break;
    }
  }

  if (tempoAtual - tempoAnterior >= 10) {
    tempoAnterior = tempoAtual;

    if (esquerda && angulo > 0) {
      angulo--;
    }

    if (direita && angulo < 180) {
      angulo++;
    }

    servo.write(angulo);
  }
}
