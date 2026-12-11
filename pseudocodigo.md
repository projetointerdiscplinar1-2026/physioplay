# Pseudocódigo — PhysioPlay (ODS 3)

```text
ALGORITMO PhysioPlay

CONSTANTES:
    FORCA_BAIXA_MAX      <- 34      // Limite maximo (%) para forca leve
    FORCA_ALTA_PREJ      <- 85      // Limite minimo (%) para alerta de sobrecarga
    FLEXAO_MIN_VALIDA    <- 15      // Amplitude minima (%) de flexao
    DIST_MIN_CM          <- 15      // Distancia minima valida (cm)
    DIST_MAX_CM          <- 120     // Distancia maxima valida (cm)
    TEMPO_PONTO_MS       <- 1200    // Tempo de sustentacao para pontuar (ms)
    DURACAO_FASE_MS      <- 20000   // Duracao total da fase (ms)

VARIAVEIS:
    estado               <- AGUARDANDO_CHAVE
    fase                 <- 1
    pontos               <- 0
    recorde              <- 0
    combo                <- 0
    tempoInicioFase      <- 0
    tempoInicioLeve      <- 0

INICIO
    Inicializar comunicacao Serial (9600 bps)
    Configurar pinos de entrada (Chave, Potenciometros) e saida (LEDs, Buzzer)
    Exibir mensagem de boas-vindas no Monitor Serial

    ENQUANTO (Verdadeiro) FACA
        tempoAtual <- ObterTempoAtualEmMilissegundos()
        AtualizarTemporizadorSonoro(tempoAtual)

        chaveMudou  <- VerificarChaveComDebounce(tempoAtual)
        forca       <- LerMedia6AmostrasPercentual(PINO_FORCA)
        flexao      <- LerMedia6AmostrasPercentual(PINO_FLEXAO)
        distancia   <- LerDistanciaUltrassonica(tempoAtual)

        // Controle imediato de seguranca (LED Vermelho)
        SE (forca >= FORCA_ALTA_PREJ) ENTAO
            Acender(LED_VERMELHO)
        SENAO
            Apagar(LED_VERMELHO)
        FIM SE

        // --- MAQUINA DE ESTADOS ---
        ESCOLHA (estado)

            CASO AGUARDANDO_CHAVE:
                Apagar(LED_VERDE)
                SE (chaveMudou = Verdadeiro) ENTAO
                    IniciarFase(fase, tempoAtual)
                    estado <- JOGANDO
                FIM SE

            CASO JOGANDO:
                ImprimirMovimentoSeVariou(forca, flexao, tempoAtual)

                // 1. Validacao ergonomica de distancia
                SE (distancia < DIST_MIN_CM OU distancia > DIST_MAX_CM) ENTAO
                    Apagar(LED_VERDE)
                    combo <- 0
                    tempoInicioLeve <- 0
                    ExibirAvisoPausaDistancia()
                    CONTINUAR PARA PROXIMO CICLO
                FIM SE

                // 2. Validacao de sobrecarga muscular
                SE (forca >= FORCA_ALTA_PREJ) ENTAO
                    Apagar(LED_VERDE)
                    combo <- 0
                    tempoInicioLeve <- 0
                    TocarSomAlerta(220 Hz)
                    ExibirAlertaSobrecarga()
                SENAO
                    // 3. Execucao terapeutica ideal
                    SE (forca <= FORCA_BAIXA_MAX E flexao >= FLEXAO_MIN_VALIDA) ENTAO
                        Acender(LED_VERDE)
                        SE (tempoInicioLeve = 0) ENTAO
                            tempoInicioLeve <- tempoAtual
                        SENAO SE ((tempoAtual - tempoInicioLeve) >= TEMPO_PONTO_MS) ENTAO
                            combo <- combo + 1
                            multiplicador <- SE (combo >= 3) ENTAO 2 SENAO 1
                            pontos <- pontos + (15 * multiplicador)
                            SE (pontos > recorde) ENTAO
                                recorde <- pontos
                            FIM SE
                            tempoInicioLeve <- tempoAtual
                            TocarSomPonto(1046 Hz)
                            ExibirPontuacaoAtual()
                        FIM SE
                    SENAO
                        Apagar(LED_VERDE)
                        tempoInicioLeve <- 0
                    FIM SE
                FIM SE

                // 4. Verificacao de fim do tempo da fase
                SE ((tempoAtual - tempoInicioFase) >= DURACAO_FASE_MS) ENTAO
                    Apagar(LED_VERDE)
                    TocarSomFimFase(523 Hz)
                    ExibirMenuBluetoothPosFase()
                    estado <- FASE_CONCLUIDA
                FIM SE

            CASO FASE_CONCLUIDA:
                SE (ExisteComandoSerialDisponivel()) ENTAO
                    opcao <- LerCaractereSerial()
                    SE (opcao = '1') ENTAO
                        ExibirRelatorioDaFase(fase, pontos, recorde)
                        AvancarFase()
                        estado <- JOGANDO
                    SENAO SE (opcao = '2') ENTAO
                        AvancarFase()
                        estado <- JOGANDO
                    SENAO
                        ExibirMensagemOpcaoInvalida()
                    FIM SE
                SENAO SE (chaveMudou = Verdadeiro) ENTAO
                    AvancarFase()
                    estado <- JOGANDO
                FIM SE

        FIM ESCOLHA
    FIM ENQUANTO
FIM
