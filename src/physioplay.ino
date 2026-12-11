// ============================================================================
// PHYSIOPLAY (ODS 3) - Sistema Gamificado de Apoio a Fisioterapia
// Arquivo Principal (.ino) - Logica de Estados, Pontuacao e Menu Serial/BT
// ============================================================================

#include "physioplay.h"

// Variaveis globais de estado da sessao
EstadoJogo estado = AGUARDANDO_CHAVE;

int fase = 1;
int pontos = 0;
int recorde = 0;
int combo = 0;

bool naFaixaLeve = false;
bool alertaSobrecarga = false;
bool pausadoPorDistancia = false;

unsigned long inicioFaseMs = 0;
unsigned long inicioLeveMs = 0;

// Inicia ou reinicia os contadores de uma fase de exercicios
void comecarFase(unsigned long agora) {
  pontos = 0;
  combo = 0;
  naFaixaLeve = false;
  alertaSobrecarga = false;
  pausadoPorDistancia = false;
  inicioLeveMs = 0;
  inicioFaseMs = agora;
  estado = JOGANDO;

  tocarSom(880, 180, agora);
  Serial.println();
  Serial.print(">>> FASE ");
  Serial.print(fase);
  Serial.println(" INICIADA | Forca baixa <= 34% (Verde) | Forca alta >= 85% (Vermelho)");
}

// Avanca ciclicamente entre as fases 1, 2 e 3
void avancarParaProximaFase(unsigned long agora) {
  fase++;
  if (fase > 3) {
    fase = 1;
  }
  comecarFase(agora);
}

void setup() {
  Serial.begin(9600);
  configurarHardware();

  Serial.println("=== PHYSIOPLAY (ODS 3) - BLUETOOTH ATIVO ===");
  Serial.println("Alterne a chave (D2) para iniciar a Fase 1.");
}

void loop() {
  unsigned long agora = millis();
  atualizarSom(agora);

  bool alternou = chaveAlternada(agora);
  int forca = lerPercentualFiltrado(PINO_FORCA);
  int flexao = lerPercentualFiltrado(PINO_FLEXAO);
  int distanciaCm = lerDistanciaSeguro(agora);

  // Monitora variacoes nos potenciometros apenas durante o jogo ativo
  if (estado == JOGANDO) {
    verificarMovimentoPotenciometros(forca, flexao, agora);
  }

  bool forcaBaixa = (forca <= FORCA_BAIXA_MAX);
  bool forcaAltaPrej = (forca >= FORCA_ALTA_PREJ);
  bool distanciaValida = (distanciaCm >= DIST_MIN_CM && distanciaCm <= DIST_MAX_CM);

  // LED Vermelho indica imediatamente risco de sobrecarga muscular
  digitalWrite(PINO_LED_VERM, forcaAltaPrej ? HIGH : LOW);

  // --------------------------------------------------------------------------
  // ESTADO 1: AGUARDANDO INICIO PELA CHAVE DESLIZANTE
  // --------------------------------------------------------------------------
  if (estado == AGUARDANDO_CHAVE) {
    digitalWrite(PINO_LED_VERDE, LOW);
    if (alternou) {
      comecarFase(agora);
    }
    return;
  }

  // --------------------------------------------------------------------------
  // ESTADO 3: FASE CONCLUIDA (MENU INTERATIVO BLUETOOTH / SERIAL)
  // --------------------------------------------------------------------------
  if (estado == FASE_CONCLUIDA) {
    digitalWrite(PINO_LED_VERDE, LOW);

    if (Serial.available() > 0) {
      char comandoBT = Serial.read();

      // Ignora caracteres de quebra de linha do Monitor Serial
      if (comandoBT == '\n' || comandoBT == '\r') {
        return;
      }

      if (comandoBT == '1') {
        Serial.println();
        Serial.println("[BT] === RELATORIO DA FASE ===");
        Serial.print("Fase concluida: ");
        Serial.println(fase);
        Serial.print("Pontos obtidos: ");
        Serial.println(pontos);
        Serial.print("Recorde atual:  ");
        Serial.println(recorde);
        Serial.println("==============================");
        avancarParaProximaFase(agora);
      } else if (comandoBT == '2') {
        Serial.println();
        Serial.println("[BT] Pulando resultados e avancando...");
        avancarParaProximaFase(agora);
      } else {
        Serial.println("[BT] Opcao invalida! Digite '1' (Ver resultados e continuar) ou '2' (Continuar direto).");
      }
    } else if (alternou) {
      avancarParaProximaFase(agora);
    }
    return;
  }

  // --------------------------------------------------------------------------
  // ESTADO 2: JOGANDO (VALIDACAO DE DISTANCIA, FORCA E PONTUACAO)
  // --------------------------------------------------------------------------
  if (!distanciaValida) {
    digitalWrite(PINO_LED_VERDE, LOW);
    naFaixaLeve = false;
    inicioLeveMs = 0;
    combo = 0;

    if (!pausadoPorDistancia) {
      pausadoPorDistancia = true;
      Serial.print("[PAUSADO] Distancia fora da faixa (");
      Serial.print(distanciaCm);
      Serial.print(" cm). Ajuste entre ");
      Serial.print(DIST_MIN_CM);
      Serial.print(" e ");
      Serial.print(DIST_MAX_CM);
      Serial.println(" cm.");
    }
    return;
  } else if (pausadoPorDistancia) {
    pausadoPorDistancia = false;
    Serial.print("[RETOMADO] Distancia valida (");
    Serial.print(distanciaCm);
    Serial.println(" cm). Continue o movimento.");
  }

  // Avalia sobrecarga vs. execucao terapeutica controlada
  if (forcaAltaPrej) {
    digitalWrite(PINO_LED_VERDE, LOW);
    naFaixaLeve = false;
    inicioLeveMs = 0;
    combo = 0;

    if (!alertaSobrecarga) {
      alertaSobrecarga = true;
      tocarSom(220, 220, agora);
      Serial.print("[ALERTA] Forca prejudicial (");
      Serial.print(forca);
      Serial.println("%)! LED VERMELHO ativo - combo zerado.");
    }
  } else {
    alertaSobrecarga = false;
    bool executandoLeve = forcaBaixa && (flexao >= FLEXAO_MIN_VALIDA);
    digitalWrite(PINO_LED_VERDE, executandoLeve ? HIGH : LOW);

    if (executandoLeve) {
      if (!naFaixaLeve) {
        naFaixaLeve = true;
        inicioLeveMs = agora;
      } else if ((agora - inicioLeveMs) >= TEMPO_PONTO_MS) {
        combo++;
        int ganho = 15 * ((combo >= 3) ? 2 : 1);
        pontos += ganho;
        if (pontos > recorde) {
          recorde = pontos;
        }
        inicioLeveMs = agora;
        tocarSom(1046, 120, agora);

        Serial.print("[PONTO] +");
        Serial.print(ganho);
        Serial.print(" | Combo x");
        Serial.print(combo);
        Serial.print(" | Pontos: ");
        Serial.print(pontos);
        Serial.print(" | Recorde: ");
        Serial.print(recorde);
        Serial.print(" | Forca: ");
        Serial.print(forca);
        Serial.print("% | Flexao: ");
        Serial.print(flexao);
        Serial.print("% | Dist: ");
        Serial.print(distanciaCm);
        Serial.println("cm");
      }
    } else {
      naFaixaLeve = false;
      inicioLeveMs = 0;
    }
  }

  // Verifica encerramento do tempo da fase (20 segundos)
  if ((agora - inicioFaseMs) >= DURACAO_FASE_MS) {
    digitalWrite(PINO_LED_VERDE, LOW);
    estado = FASE_CONCLUIDA;
    tocarSom(523, 300, agora);

    // Limpa caracteres residuais do buffer serial
    while (Serial.available() > 0) {
      Serial.read();
    }

    Serial.println();
    Serial.println("--- FIM DA FASE (CONEXAO BLUETOOTH) ---");
    Serial.println("O que deseja fazer?");
    Serial.println("[1] Ver resultados e continuar para proxima fase");
    Serial.println("[2] Continuar sem ver os resultados");
  }
}
