#ifndef PHYSIOPLAY_H
#define PHYSIOPLAY_H

#include <Arduino.h>

// ============================================================================
// MAPEAMENTO DE PINOS DO HARDWARE (ARDUINO UNO R3)
// ============================================================================
const byte PINO_CHAVE     = 2;   // Chave deslizante (Inicia / Avanca fase)
const byte PINO_PING      = 4;   // Sensor ultrassonico PING))) (Distancia)
const byte PINO_LED_VERDE = 7;   // LED Verde (Execucao leve / faixa ideal)
const byte PINO_BUZZER    = 8;   // Buzzer piezo (Feedback sonoro)
const byte PINO_LED_VERM  = 10;  // LED Vermelho (Alerta de sobrecarga)
const byte PINO_FORCA     = A1;  // Potenciometro 1 (Simula forca aplicada)
const byte PINO_FLEXAO    = A2;  // Potenciometro 2 (Simula amplitude de flexao)

// ============================================================================
// PARAMETROS BIOMECANICOS E TEMPORIZACAO DO JOGO
// ============================================================================
const int FORCA_BAIXA_MAX       = 34;     // <= 34%: Forca leve controlada
const int FORCA_ALTA_PREJ       = 85;     // >= 85%: Forca excessiva prejudicial
const int FLEXAO_MIN_VALIDA     = 15;     // >= 15%: Amplitude minima valida
const int DIST_MIN_CM           = 15;     // Distancia minima ergonomica (cm)
const int DIST_MAX_CM           = 120;    // Distancia maxima ergonomica (cm)
const int MARGEM_MOVIMENTO_PCT  = 4;      // Variacao minima (%) para log serial

const unsigned long INTERVALO_MOV_MS  = 350;    // Intervalo entre logs de movimento
const unsigned long TEMPO_PONTO_MS    = 1200;   // Tempo sustentado para pontuar
const unsigned long DURACAO_FASE_MS   = 20000;  // Duracao de cada fase (20s)
const unsigned long DEBOUNCE_CHAVE_MS = 180;    // Filtro de ruido da chave fisica

// ============================================================================
// MAQUINA DE ESTADOS DO SISTEMA
// ============================================================================
enum EstadoJogo {
  AGUARDANDO_CHAVE,
  JOGANDO,
  FASE_CONCLUIDA
};

// ============================================================================
// PROTOTIPOS DAS FUNCOES DE CONTROLE E SENSORES
// ============================================================================
void configurarHardware();
void tocarSom(int freq, unsigned long duracaoMs, unsigned long agora);
void atualizarSom(unsigned long agora);
bool chaveAlternada(unsigned long agora);
int lerPercentualFiltrado(byte pino);
int lerDistanciaSeguro(unsigned long agora);
void verificarMovimentoPotenciometros(int forca, int flexao, unsigned long agora);

#endif
