#include "physioplay.h"

// Variaveis internas encapsuladas neste modulo
static int distanciaCm = 50;
static int ultimaForcaImpressa = -999;
static int ultimaFlexaoImpressa = -999;
static bool ultimoEstadoChave = HIGH;

static unsigned long ultimaMudancaChaveMs = 0;
static unsigned long ultimoPingMs = 0;
static unsigned long ultimoPrintMovMs = 0;
static unsigned long fimSomMs = 0;

// Configura os modos de entrada e saida dos pinos do Arduino
void configurarHardware() {
  pinMode(PINO_CHAVE, INPUT_PULLUP);
  pinMode(PINO_LED_VERDE, OUTPUT);
  pinMode(PINO_BUZZER, OUTPUT);
  pinMode(PINO_LED_VERM, OUTPUT);
  pinMode(PINO_FORCA, INPUT);
  pinMode(PINO_FLEXAO, INPUT);

  ultimoEstadoChave = digitalRead(PINO_CHAVE);
}

// Inicia um tom no buzzer sem travar a execucao do loop principal
void tocarSom(int freq, unsigned long duracaoMs, unsigned long agora) {
  tone(PINO_BUZZER, freq);
  fimSomMs = agora + duracaoMs;
}

// Desliga o buzzer automaticamente quando o tempo definido expira
void atualizarSom(unsigned long agora) {
  if (fimSomMs > 0 && agora >= fimSomMs) {
    noTone(PINO_BUZZER);
    fimSomMs = 0;
  }
}

// Detecta mudanca de estado na chave deslizante com protecao de debounce
bool chaveAlternada(unsigned long agora) {
  bool leitura = digitalRead(PINO_CHAVE);
  if (leitura != ultimoEstadoChave && (agora - ultimaMudancaChaveMs) >= DEBOUNCE_CHAVE_MS) {
    ultimoEstadoChave = leitura;
    ultimaMudancaChaveMs = agora;
    return true;
  }
  return false;
}

// Realiza media movel de 6 amostras analogicas e converte para escala 0-100%
int lerPercentualFiltrado(byte pino) {
  long soma = 0;
  for (int i = 0; i < 6; i++) {
    soma += analogRead(pino);
  }
  int pct = map((int)(soma / 6), 0, 1023, 0, 100);
  return constrain(pct, 0, 100);
}

// Mede a distancia em centimetros via sensor ultrassonico PING))) (3 pinos)
int lerDistanciaSeguro(unsigned long agora) {
  // Evita disparos excessivos respeitando intervalo minimo de 300ms
  if ((agora - ultimoPingMs) < 300) {
    return distanciaCm;
  }
  ultimoPingMs = agora;

  pinMode(PINO_PING, OUTPUT);
  digitalWrite(PINO_PING, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_PING, HIGH);
  delayMicroseconds(5);
  digitalWrite(PINO_PING, LOW);

  pinMode(PINO_PING, INPUT);
  unsigned long duracao = pulseIn(PINO_PING, HIGH, 25000);

  if (duracao == 0) {
    distanciaCm = 999;
  } else {
    distanciaCm = (int)(duracao / 29 / 2);
  }
  return distanciaCm;
}

// Envia telemetria via Serial sempre que houver variacao significativa nos sensores
void verificarMovimentoPotenciometros(int forca, int flexao, unsigned long agora) {
  if ((agora - ultimoPrintMovMs) < INTERVALO_MOV_MS) {
    return;
  }

  bool moveuForca = abs(forca - ultimaForcaImpressa) >= MARGEM_MOVIMENTO_PCT;
  bool moveuFlexao = abs(flexao - ultimaFlexaoImpressa) >= MARGEM_MOVIMENTO_PCT;

  if (moveuForca || moveuFlexao) {
    ultimaForcaImpressa = forca;
    ultimaFlexaoImpressa = flexao;
    ultimoPrintMovMs = agora;

    Serial.print("[MOVIMENTO] Forca (A1): ");
    Serial.print(forca);
    Serial.print("% | Flexao (A2): ");
    Serial.print(flexao);
    Serial.println("%");
  }
}
