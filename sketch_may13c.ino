#define TRIG_PIN 5
#define ECHO_PIN 18

#define BUZZER_PIN 25
#define LED_PIN 26

long duracao;

float distancia;
float distanciaAnterior = 0;

// Distância máxima para detectar objeto
float distanciaDeteccao = 40.0;

// Sensibilidade do movimento
float limiteMovimento = 3.0;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);

  // PWM do buzzer
  ledcAttach(BUZZER_PIN, 2000, 8);

  digitalWrite(LED_PIN, LOW);
}

void loop() {

  // ==========================
  // PULSO ULTRASSÔNICO
  // ==========================

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // ==========================
  // LEITURA DA DISTÂNCIA
  // ==========================

  duracao = pulseIn(ECHO_PIN, HIGH);

  distancia = duracao * 0.034 / 2;

  // ==========================
  // MONITOR SERIAL
  // ==========================

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  // ==========================
  // OBJETO DETECTADO
  // ==========================

  if (distancia > 0 && distancia <= distanciaDeteccao) {

    // Liga LED como iluminação
    digitalWrite(LED_PIN, HIGH);

    Serial.println("OBJETO DETECTADO");

    // ==========================
    // DETECÇÃO DE MOVIMENTO
    // ==========================

    float diferenca = abs(distancia - distanciaAnterior);

    Serial.print("Movimento: ");
    Serial.println(diferenca);

    // Se o objeto se mover
    if (diferenca > limiteMovimento) {

      Serial.println("MOVIMENTO DETECTADO!");

      // Apito do buzzer
      ledcWriteTone(BUZZER_PIN, 3000);

      delay(150);

      ledcWriteTone(BUZZER_PIN, 0);

      delay(150);
    }

    else {

      // Sem movimento
      ledcWriteTone(BUZZER_PIN, 0);
    }
  }

  // ==========================
  // SEM OBJETO
  // ==========================

  else {

    digitalWrite(LED_PIN, LOW);

    ledcWriteTone(BUZZER_PIN, 0);

    Serial.println("SEM OBJETO");
  }

  // Guarda distância anterior
  distanciaAnterior = distancia;

  delay(100);
}