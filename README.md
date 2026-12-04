# REAGE! — Jogo de Reflexo e Precisão Temporal com Arduino

Projeto desenvolvido para a disciplina de **Sistemas Digitais**, consistindo em um jogo embarcado de reação e percepção de tempo implementado em **Arduino (C++)**. O sistema utiliza máquina de estados finitos (FSM), leitura de entradas digitais com detecção de borda, temporização não-bloqueante via `millis()` e feedback visual e sonoro em display LCD I2C, LEDs e buzzer.

---

## Visão Geral do Projeto

O **REAGE!** desafia a noção de tempo e o reflexo dos jogadores através de **4 níveis progressivos** em dois modos de operação:
* **Modo Singleplayer (Solo):** O jogador deve acionar seu botão dentro de uma janela de tempo cada vez mais estreita a cada nível, culminando no desafio final de acertar exatamente **1,000 segundo**.
* **Modo Multiplayer (Duo):** Dois jogadores competem simultaneamente para ver quem consegue pressionar seu respectivo botão mais próximo do tempo alvo da rodada. Vence a rodada quem tiver a menor margem de erro absoluta.

---

## Componentes de Hardware (BOM)

| Quantidade | Componente | Especificação / Observação |
| :---: | :--- | :--- |
| 1x | Placa Microcontroladora | Arduino Uno / Nano (ou compatível ATmega328P) |
| 1x | Display LCD 16x2 | Com módulo adaptador I2C (Endereço padrão `0x27`) |
| 2x | Push-Buttons (Chaves Tácteis) | Botões para Jogador 1 (Verde) e Jogador 2 (Vermelho) |
| 1x | LED Verde (5mm) | Feedback visual para P1 e acertos |
| 1x | LED Vermelho (5mm) | Feedback visual para P2 e erros |
| 2x | Resistores 220Ω ou 330Ω | Limitação de corrente para os LEDs |
| 1x | Buzzer Passivo/Ativo | Feedback sonoro de derrota/alerta |
| 1x | Protoboard | Para interconexão dos circuitos |
| 17x | Jumpers | Para conexão dos circutios |

---

## Pinagem e Esquema de Ligação

Os botões foram configurados com resistor de **`INPUT_PULLUP` interno** do microcontrolador, dispensando resistores externos nas chaves (acionamento em nível lógico baixo — `LOW`).

### Entradas e Saídas Digitais
| Pino Arduino | Constante no Código | Componente | Ligação Física |
| :---: | :--- | :--- | :--- |
| **D2** | `BTN_P1` | Botão Jogador 1 (Verde) | Pino D2 $\leftrightarrow$ Botão $\leftrightarrow$ GND |
| **D3** | `BTN_P2` | Botão Jogador 2 (Vermelho) | Pino D3 $\leftrightarrow$ Botão $\leftrightarrow$ GND |
| **D8** | `LEDG` | LED Verde | Pino D8 $\rightarrow$ Resistor $\rightarrow$ Anodo (+) / Catodo (-) $\rightarrow$ GND |
| **D9** | `LEDR` | LED Vermelho | Pino D9 $\rightarrow$ Resistor $\rightarrow$ Anodo (+) / Catodo (-) $\rightarrow$ GND |
| **D13** | `BUZ` | Buzzer | Pino D13 $\rightarrow$ Positivo (+) / Negativo (-) $\rightarrow$ GND |

### Comunicação I2C (Display LCD 16x2)
| Pino Módulo I2C | Pino Arduino Uno/Nano | Função |
| :---: | :---: | :--- |
| **GND** | `GND` | Terra (Referência 0V) |
| **VCC** | `5V` | Alimentação 5V |
| **SDA** | `A4` | Linha de Dados Seriais I2C |
| **SCL** | `A5` | Linha de Clock Serial I2C |

---

## Regras e Níveis do Jogo

### 1. Modo Singleplayer (`P1: Solo`)
O jogador avança pelos 4 níveis consecutivos. Se errar o intervalo ou estourar o tempo limite (*timeout*), é eliminado e retorna ao menu inicial.

| Nível | Janela de Acerto (Alvo) | Tempo Máximo (Timeout) |
| :---: | :--- | :--- |
| **Nível 1** | `3,000 s` a `7,000 s` | `8,000 s` |
| **Nível 2** | `3,000 s` a `5,000 s` | `6,000 s` |
| **Nível 3** | `2,500 s` a `3,000 s` | `4,000 s` |
| **Nível 4** | Exatamente `1,000 s` | `4,000 s` |

### 2. Modo Multiplayer (`P2: Duo`)
Ambos os jogadores têm até **10 segundos após o tempo alvo** para pressionar seus botões (caso contrário, a partida é cancelada por inatividade). O sistema calcula o erro absoluto ($\vert{}t_{alvo} - t_{jogador}\vert{}$) e atribui 1 ponto ao jogador mais preciso em cada rodada:

| Rodada | Tempo Alvo |
| :---: | :--- |
| **Nível 1** | `5,000 s` |
| **Nível 2** | `4,000 s` |
| **Nível 3** | `3,000 s` |
| **Nível 4** | `1,000 s` |

---

## Estrutura do Código

O firmware é modularizado em 4 arquivos na mesma pasta do sketch principal (`.ino`) para facilitar a manutenção e legibilidade:

1. **Arquivo Principal (`Reage_Main.ino`):**
   * Declaração de bibliotecas (`Wire.h`, `LiquidCrystal_I2C.h`), pinos, constantes, variáveis globais e a `enum gameState` (`MENU`, `SINGLEPLAYER`, `MULTIPLAYER`).
   * Funções `setup()` (inicialização de periféricos e tela de carregamento) e `loop()` (leitura com detecção de borda de clique e controle da máquina de estados).
2. **Avaliação de Resultados (`Avaliacao.ino`):**
   * `rateSinglePlayer()`: Verifica vitória/derrota na rodada, controla LEDs/buzzer e avança de nível.
   * `rateMultiplayer()`: Calcula margens de erro, exibe tempos individuais, atualiza o placar geral e determina o campeão após os 4 níveis.
3. **Lógica de Tempos e Utilitários (`Logica_Tempos.ino`):**
   * `diffCalculator()`: Calcula a diferença absoluta em milissegundos sem números negativos.
   * `limFinalSingle()`, `checkHitSingle()` e `gainTimeTargetDuo()`: Parametrizam as regras temporais de cada nível.
4. **Telas e Fluxo de Rodada (`Telas_Fluxo.ino`):**
   * `showMenu()` e `backMenu()`: Gerenciam a interface inicial e o reset seguro das variáveis de estado.
   * `startRound()`: Apresenta as instruções do nível, executa a contagem regressiva visual (LCD + alternância de LEDs) e registra o marco inicial `startTime = millis()`.

---

## Como Compilar e Executar

1. Instale a **Arduino IDE** (versão 1.8.x ou 2.x).
2. Instale a biblioteca **`LiquidCrystal I2C`** (por Frank de Brabander) através do Gerenciador de Bibliotecas (`Sketch > Incluir Biblioteca > Gerenciar Bibliotecas`).
3. Coloque os 4 arquivos `.ino` dentro de uma única pasta com o mesmo nome do arquivo principal.
4. Conecte o Arduino ao computador via cabo USB, selecione a **Placa** e a **Porta Serial (COM)** corretas em `Ferramentas` e clique em **Carregar (Upload)**.
5. *(Opcional)* Caso o display acenda mas não exiba caracteres, ajuste o potenciômetro azul de contraste na parte traseira do módulo I2C ou verifique se o endereço I2C do seu módulo é `0x3F` em vez de `0x27`.