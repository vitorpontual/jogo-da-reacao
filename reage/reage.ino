#include <LiquidCrystal_I2C.h> // Inclui a biblioteca para controlar o display LCD via comunicação I2C
#include <Wire.h> // Inclui a biblioteca para comunicação I2C (necessária para o LCD)

LiquidCrystal_I2C lcd(0x27, 16, 2); // Cria o objeto 'lcd' no endereço I2C 0x27, com 16 colunas e 2 linhas

// -- PINOS --

const int BTN_P1 = 2; // VERRDE // Define o pino digital 2 para o botão do Jogador 1
const int BTN_P2 = 3; // VERMELHO // Define o pino digital 3 para o botão do Jogador 2
const int LEDR = 9; // LED VERMELHO // Define o pino digital 9 para o LED vermelho
const int LEDG = 8; // LED VERDE // Define o pino digital 8 para o LED verde
const int BUZ = 13; // Define o pino digital 13 para o buzzer (emissor de som)

// -- CONSTANTES DO JOGO ---

const int TOTAL_LEVELS = 4; // Niveis de jogos que o jogador pode jogar // Define o número máximo de níveis do jogo como 4

enum gameState { // Estado para escolher o estado o modo de jogo // Cria uma enumeração para representar os possíveis estados/telas do jogo
    MENU, // Estado do menu inicial
    SINGLEPLAYER, // Estado do modo de jogo para 1 jogador
    MULTIPLAYER // Estado do modo de jogo para 2 jogadores
};
 
// -- VARIÁVEIS GLOBAIS --
gameState currentState = MENU; // Armazena o estado atual do jogo, começando no MENU
int currentLevel = 1; // Armazena o nível atual do jogador, iniciando no nível 1
unsigned long startTime = 0; // Armazena o momento (em milissegundos) em que a rodada começou

// Variáveis Singleplayer
int pointsP1 = 0; // Usado em ambos // Armazena a pontuação do Jogador 1

// Varíáveis Multiplayer
int pointsP2 = 0; // Armazena a pontuação do Jogador 2
bool p1AlreadyPlay = false, p2AlreadyPlay = false; // Flags booleanas que indicam se P1 e P2 já apertaram o botão na rodada atual
int timePressP1 = 0, timePressP2 = 0; // Armazenam o tempo de reação (em ms) de P1 e P2 quando apertam o botão

// Estado anterior dos botões (para detectar apenas o clique, não se está segurando)
 bool p1PreviousState = false, p2PreviousState = false; // Guardam o estado dos botões na leitura anterior do loop

 void setup() { // Função de configuração executada uma única vez ao ligar ou resetar a placa
    Serial.begin(9600); // Inicia a comunicação serial na velocidade de 9600 bps (bits por segundo)

    lcd.init(); // Inicializa o display LCD
    lcd.backlight(); // Liga a luz de fundo (backlight) do display LCD

    pinMode(LEDG, OUTPUT); // Configura o pino do LED verde como saída
    pinMode(LEDR, OUTPUT); // Configura o pino do LED vermelho como saída
    pinMode(BUZ, OUTPUT); // Configura o pino do buzzer como saída
    pinMode(BTN_P1, INPUT_PULLUP); // Configura o pino do botão P1 como entrada com resistor pull-up interno ativado
    pinMode(BTN_P2, INPUT_PULLUP); // Configura o pino do botão P2 como entrada com resistor pull-up interno ativado
    
    lcd.setCursor(0,0); // Posiciona o cursor do LCD na coluna 0, linha 0
    lcd.print("Carregando"); // Exibe o texto "Carregando.." no display[]
    for (int i = 0; i < 5; i++) { // Animação dos Pontos
        lcd.setCursor(10 + i, 0);
        lcd.print('.');
        delay(1000);
    }
        
    showMenu(); // Chama a função responsável por exibir o menu inicial
 } // Fim da função setup()

 void loop() { // Função principal que roda continuamente em ciclo infinito
    bool p1Press = (digitalRead(BTN_P1) == LOW); // Lê o botão P1; será 'true' se estiver pressionado (LOW devido ao pull-up)
    bool p2Press = (digitalRead(BTN_P2) == LOW); // Lê o botão P2; será 'true' se estiver pressionado (LOW devido ao pull-up)

    // Detecta se houve um mudança de estado (botão acabou de ser apertado)

    bool clickP1 = p1Press && !p1PreviousState; // Verdadeiro apenas no exato instante em que P1 aperta o botão (borda de subida lógica)
    bool clickP2 = p2Press && !p2PreviousState; // Verdadeiro apenas no exato instante em que P2 aperta o botão

    // Atualiza o histoórico

    p1PreviousState = p1Press; // Salva o estado atual do botão P1 para ser comparado no próximo ciclo do loop
    p2PreviousState = p2Press; // Salva o estado atual do botão P2 para ser comparado no próximo ciclo do loop

    // --- ESTADO ---

    if (currentState == MENU) { // Verifica se o jogo está atualmente no estado MENU
        if (clickP1) { // Caso contrário, verifica se apenas o Jogador 1 clicou
            currentState = SINGLEPLAYER; // Muda o estado do jogo para SINGLEPLAYER
            digitalWrite(LEDG, HIGH);
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("Modo SOLO"); // Exibe "Modo SOLO" na primeira linha do LCD
            lcd.setCursor(0, 1); // Posiciona o cursor na coluna 0, linha 1 (segunda linha)
            lcd.print("SELECIONADO"); // Exibe "SELECIONADO" na segunda linha do LCD
            delay(1000); // Pausa a execução do programa por 1000 milissegundos (1 segundo)
            startRound(); // Chama a função que inicia a rodada do jogo
        } else if (clickP2) { // Caso contrário, verifica se apenas o Jogador 2 clicou
            currentState = MULTIPLAYER; // Muda o estado do jogo para MULTIPLAYER
            digitalWrite(LEDR, HIGH);
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("Modo MULTIPLAYER"); // Exibe "Modo MULTIPLAYER" na primeira linha
            lcd.setCursor(0, 1); // Posiciona o cursor na coluna 0, linha 1
            lcd.print("SELECIONADO"); // Exibe "SELECIONADO" na segunda linha
            delay(3000); // Pausa a execução do programa por 3000 milissegundos (3 segundos)
            startRound(); // Chama a função que inicia a rodada do jogo
        } // Fim das verificações de clique no MENU
    } // Fim do bloco if(currentState == MENU)
    else if (currentState == SINGLEPLAYER) { // Caso contrário, verifica se o jogo está no modo SINGLEPLAYER
        unsigned long timePass = millis() - startTime; // Calcula o tempo decorrido desde o início da rodada

        if (clickP1) { // Verifica se o Jogador 1 apertou o botão
            rateSinglePlayer(timePass, checkHitSingle(timePass, currentLevel)); // Avalia a jogada passando o tempo decorrido e verificando se acertou o alvo do nível

        } else if ( timePass > limFinalSingle(currentLevel)) { // Se não clicou, verifica se o tempo ultrapassou o limite máximo permitido para o nível
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("Tempo esgotado"); // Exibe a mensagem de tempo esgotado
            checkHitSingle(timePass, false); // Registra a falha na função de verificação
            delay(2000); // Aguarda 2 segundos para o jogador ler a mensagem
            backMenu(); // Chama a função para retornar ao menu principal
        } // Fim das verificações do modo SINGLEPLAYER
    } // Fim do bloco else if(currentState == SINGLEPLAYER)

    else if (currentState == MULTIPLAYER) { // Caso contrário, verifica se o jogo está no modo MULTIPLAYER
        unsigned long timePass = millis() - startTime; // Calcula quanto tempo se passou desde o início da rodada

        // Registra o tempo do p1 se ele apertar e ainda não tiver jogado
        if (clickP1 && !p1AlreadyPlay) { // Verifica se P1 clicou e ainda não havia registrado jogada nesta rodada
            timePressP1 = timePass; // Salva o tempo exato em que P1 apertou o botão
            p1AlreadyPlay = true; // Marca que P1 já realizou sua jogada
            lcd.clear(); // Limpa o display LCD
            lcd.setCursor(4, 1); // Posiciona o cursor na coluna 4, linha 1
            lcd.print("P1 apertou!"); // Exibe no LCD que o P1 apertou
        } // Fim do bloco de registro do P1
        // Registra o tempo do p2 se ele apertar e ainda não tiver jogado
        if (clickP2 && !p2AlreadyPlay) { // Verifica se P2 clicou e ainda não havia registrado jogada nesta rodada
            timePressP2 = timePass; // Salva o tempo exato em que P2 apertou o botão
            p2AlreadyPlay = true; // Marca que P2 já realizou sua jogada
            lcd.clear(); // Limpa o display LCD
            lcd.setCursor(4,1); // Posiciona o cursor na coluna 4, linha 1
            lcd.print("P2 apertou!"); // Exibe no LCD que o P2 apertou
            // Linha comentada para debug serial
        } // Fim do bloco de registro do P2

        // Se ambos já apertaram, finaliza a rodada e compara
        if (p1AlreadyPlay && p2AlreadyPlay) { // Verifica se tanto P1 quanto P2 já apertaram seus botões
            rateMultiplayer(timePressP1, timePressP2); // Chama a função que compara os tempos e avalia quem venceu a rodada
        } // Fim da verificação de conclusão de ambos os jogadores

        int target = gainTimeTargetDuo(currentLevel); // Obtém o tempo alvo da rodada multiplayer para o nível atual
        if (timePass > target + 10000 && (!p1AlreadyPlay || !p2AlreadyPlay)) { // Verifica se passou 10 segundos além do alvo e pelo menos um jogador ainda não apertou
            lcd.clear(); // Limpa o display LCD
            lcd.setCursor(0, 0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("Alguem dormiu"); // Exibe a mensagem informando demora na primeira linha
            lcd.setCursor(0,1); // Posiciona o cursor na coluna 0, linha 1
            lcd.print("Cancelada!!!"); // Exibe o cancelamento da partida na segunda linha
            delay(2000); // Aguarda 2 segundos para exibição da mensagem
            backMenu(); // Retorna ao menu principal
        } // Fim da verificação de inatividade (timeout) no multiplayer
    } // Fim do bloco else if(currentState == MULTIPLAYER)
 } // Fim da função loop()