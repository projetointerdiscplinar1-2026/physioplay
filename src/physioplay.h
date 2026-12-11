#ifndef PHYSIOPLAY_H
#define PHYSIOPLAY_H

#include <Arduino.h>

// ============================================================================
// MAPEAMENTO DE PINOS DO HARDWARE (ARDUINO UNO R3)
// ============================================================================

const byte PINO_CHAVE     = 2;//Chave
const byte PINO_PING      = 4;//sensor de distancia
const byte PINO_LED_VERDE = 7;//led verde
const byte PINO_BUZZER    = 8;//buzzer
const byte PINO_LED_VERM  = 10;//led vermelho
const byte PINO_FORCA     = A1;//potenciometro 1 (%Forca)
const byte PINO_FLEXAO    = A2;//potenciometro 2 (%Flexao)

// ============================================================================
// PARAMETROS BIOMECANICOS E TEMPORIZACAO DO JOGO
// ============================================================================
const int FORCA_BAIXA_MAX       = 34;//abaixo de 34% = forçaa baixa
const int FORCA_ALTA_PREJ       = 85;//acima de 85% = força prejudicial
const int FLEXAO_MIN_VALIDA     = 15;
const int DIST_MIN_CM           = 15;//distancia máx/min para funcionar
const int DIST_MAX_CM           = 120;
const int MARGEM_MOVIMENTO_PCT  = 4;//variacao minima do movimento
const unsigned long INTERVALO_MOV_MS    = 350;//intervalo entre logs do movimento
const unsigned long TEMPO_PONTO_MS      = 1200;//duraçao de uma repetição em milissegundos
const unsigned long DURACAO_FASE_MS     = 20000;//duraçãao de uma fase/ serie em milissegundos
const unsigned long DEBOUNCE_CHAVE_MS   = 180;//filtro de ruido da chave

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
