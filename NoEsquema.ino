#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// PINOS DOS MOTORES
#define M1F 16  // Motor 1 - Frente
#define M1T 17  // Motor 1 - Trás
#define M2F 26  // Motor 2 - Frente
#define M2T 25  // Motor 2 - Trás

// PINOS DE HABILITAÇÃO (ENA/ENB)
#define ENA 14
#define ENB 27

// Configurações de PWM
const int freq = 1000;
const int resolution = 8;

// Canais PWM
const int chM1F = 0;
const int chM1T = 1;
const int chM2F = 2;
const int chM2T = 3;
const int chENA = 4;
const int chENB = 5;

int velocidade = 200;  // Velocidade base (0-255)

// >> AJUSTE AQUI AS DIREÇÕES, SE NECESSÁRIO <<
bool motor1Invertido = true;
bool motor2Invertido = false;

// Estado atual dos motores
char comandoAtual = 'S'; // 'S' para 'Stop' (Parado)

void setup() {
  Serial.begin(115200);
  SerialBT.begin("Robo_Controle");
  
  Serial.println("=== CONTROLE MODO GAMEPAD ===");
  Serial.println("Pronto para receber comandos de Pressionar/Soltar.");

  // Configurar PWM e pinos
  ledcSetup(chM1F, freq, resolution);
  ledcSetup(chM1T, freq, resolution);
  ledcSetup(chM2F, freq, resolution);
  ledcSetup(chM2T, freq, resolution);
  ledcSetup(chENA, freq, resolution);
  ledcSetup(chENB, freq, resolution);
  ledcAttachPin(M1F, chM1F);
  ledcAttachPin(M1T, chM1T);
  ledcAttachPin(M2F, chM2F);
  ledcAttachPin(M2T, chM2T);
  ledcAttachPin(ENA, chENA);
  ledcAttachPin(ENB, chENB);

  // HABILITAR MOTORES
  ledcWrite(chENA, velocidade);
  ledcWrite(chENB, velocidade);
  
  pararMotores();
  
  Serial.println("Sistema pronto!");
}

// =================================================================
// >> LÓGICA PRINCIPAL ATUALIZADA <<
// Agora reage aos comandos de "soltar" do app
// =================================================================
void loop() {
  if (SerialBT.available()) {
    char comando = toupper(SerialBT.read()); // Lê o comando e converte para maiúsculo
    
    // DEBUG: Mostra no Serial Monitor exatamente o que foi recebido.
    // Isso é útil para ver os códigos de "soltar" que seu app envia.
    Serial.print("Recebido: ");
    Serial.println(comando);

    switch(comando) {
      case 'F': // Frente
      case 'B': // Trás
      case 'L': // Esquerda
      case 'R': // Direita
        // Se for um comando de movimento, executa o movimento.
        executarComando(comando);
        comandoAtual = comando;
        break;
      
      default:
        // Se for QUALQUER OUTRO comando (ex: 'E', 'G', 'H', 'I' que são os de "soltar"),
        // ele vai parar os motores.
        if (comandoAtual != 'S') {
          pararMotores();
          comandoAtual = 'S';
          Serial.println(">> PARAR (Comando de 'soltar' recebido)");
        }
        break;
    }
  }
  delay(20);
}

void executarComando(char cmd) {
  // A lógica de movimento corrigida para os lados
  switch(cmd) {
    case 'F':
      moverMotor1(true);
      moverMotor2(true);
      break;
    case 'B':
      moverMotor1(false);
      moverMotor2(false);
      break;
    case 'L':
      moverMotor1(true);  // Motor 1 para frente
      moverMotor2(false); // Motor 2 para trás
      break;
    case 'R':
      moverMotor1(false); // Motor 1 para trás
      moverMotor2(true);  // Motor 2 para frente
      break;
  }
}

void moverMotor1(bool paraFrente) {
  bool direcaoReal = paraFrente ^ motor1Invertido;
  if (direcaoReal) {
    ledcWrite(chM1F, velocidade);
    ledcWrite(chM1T, 0);
  } else {
    ledcWrite(chM1F, 0);
    ledcWrite(chM1T, velocidade);
  }
}

void moverMotor2(bool paraFrente) {
  bool direcaoReal = paraFrente ^ motor2Invertido;
  if (direcaoReal) {
    ledcWrite(chM2F, velocidade);
    ledcWrite(chM2T, 0);
  } else {
    ledcWrite(chM2F, 0);
    ledcWrite(chM2T, velocidade);
  }
}

void pararMotores() {
  ledcWrite(chM1F, 0);
  ledcWrite(chM1T, 0);
  ledcWrite(chM2F, 0);
  ledcWrite(chM2T, 0);
}
