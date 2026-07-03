#include <AccelStepper.h>
 
#define DIR_PIN 26
#define STEP_PIN 27
#define ENA_PIN 25
 
AccelStepper motor(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);
 
// Variáveis de estado do sistema
bool ganhandoEmbalo = true;
bool girandoDireita = true; 
 
// --- PARÂMETROS DE CALIBRAÇÃO ---
float velocidadeMaxima = 950.0; 
float aceleracao = 40.0; 
long alvoDistancia = 100000; 
 
void setup() {
  pinMode(ENA_PIN, OUTPUT);
  digitalWrite(ENA_PIN, LOW); 
 
  motor.setMaxSpeed(velocidadeMaxima); 
  motor.setAcceleration(aceleracao); 
 
  motor.setCurrentPosition(0);
  motor.moveTo(alvoDistancia); 
}
 
void loop() {
  if (ganhandoEmbalo) {
    
    motor.run(); 
    
    // Gatilho de velocidade para soltar a estrutura
    if (abs(motor.speed()) >= (velocidadeMaxima - 1.0)) {
      ganhandoEmbalo = false; 
    }
    
  } else {
    // --- MODO GRAVIDADE ---
    
    // 1. Desarma o driver
    digitalWrite(ENA_PIN, HIGH); 
    
    // 2. Tempo de queda livre (ajuste conforme a necessidade)
    delay(35000); 
    
    // 3. Rearma o driver e dá tempo para magnetizar as bobinas
    digitalWrite(ENA_PIN, LOW); 
    delay(1000);
    
    // 4. Zera o ponto de referência
    motor.setCurrentPosition(0);
    
    // 5. Inverte o sentido de giro
    girandoDireita = !girandoDireita;
    
    // 6. Define o novo alvo baseado na direção
    if (girandoDireita) {
      motor.moveTo(alvoDistancia); 
    } else {
      motor.moveTo(-alvoDistancia); 
    }
    
    // 7. Retoma a aceleração
    ganhandoEmbalo = true;
  }
}