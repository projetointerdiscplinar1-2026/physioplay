# physioplay

# PhysioPlay — Fisioterapia Gamificada (ODS 3)

Protótipo de um sistema embarcado gamificado desenvolvido em **Arduino (C++)** e validado em ambiente de simulação (**Tinkercad**) como projeto de Trabalho Interdisciplinar do 1º semestre de Ciência da Computação.

O projeto está alinhado ao **Objetivo de Desenvolvimento Sustentável 3 (ODS 3 — Saúde e Bem-Estar)** da ONU, buscando tornar exercícios de reabilitação física mais seguros, acessíveis e engajadores por meio de monitoramento biomecânico e *biofeedback* em tempo real.

## Funcionalidades do MVP

- **Monitoramento de Força e Flexão:** Leitura filtrada via sensores analógicos (`A1` e `A2`) para medir a intensidade do esforço e a amplitude do movimento.
- **Prevenção de Sobrecarga:** Alerta visual imediato (LED Vermelho) e sonoro (Buzzer) caso a força aplicada ultrapasse o limite seguro (`>= 85%`), zerando o combo de pontuação para evitar lesões.
- **Execução Terapêutica e Gamificação:** Contabilização de repetições válidas (LED Verde) quando o exercício é executado com força controlada (`<= 34%`) e amplitude mínima (`>= 15%`), com sistema de fases, pontuação, multiplicador de combo (`2x`) e recorde.
- **Controle Postural por Distância:** Pausa automática do treino via sensor ultrassônico PING))) (`D4`) caso o usuário saia da faixa ergonômica (`15 cm` a `120 cm`).
- **Telemetria e Simulação Bluetooth:** Envio de logs em tempo real e menu interativo de resultados ao fim de cada fase via Monitor Serial (`9600 bps`).

## Tecnologias e Componentes (Simulação)

- **Microcontrolador:** Arduino Uno R3
- **Sensores:** 2 Potenciômetros (Força e Flexão) e 1 Sensor Ultrassônico PING)))
- **Atuadores e Controle:** LED Verde, LED Vermelho, Buzzer Piezoelétrico e Chave Deslizante
- **Linguagem / Ambiente:** C++ (Arduino) e Tinkercad Circuits

## Conteúdo do Repositório

- `relatório.pdf` — Documentação técnica completa do projeto, arquitetura, testes e resultados.
- Pseudocódigo
- Código
- Pitch de apresentação

## Integrantes do Grupo

- Caio Alexandre Medeiros Azevedo
- Mateus Lino Meireles
- Matheus Starling Marcelos
- Otávio Guimarães
