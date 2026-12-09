// --- TELAS E FLUXOS ---
bool stateLED = false; // Declara uma variável booleana global (atualmente não utilizada no trecho) para controlar o estado de um LED

void showMenu() { // Função responsável por exibir a tela inicial (menu) do jogo
    digitalWrite(LEDG, LOW); // Apaga o LED verde
    digitalWrite(LEDR, LOW); // Apaga o LED vermelho

    lcd.clear(); // Limpa todo o conteúdo da tela do display LCD
    lcd.setCursor(5, 0); // Posiciona o cursor do LCD na coluna 5, linha 0
    lcd.print("REAGE!"); // Exibe o título "REAGE!" centralizado na linha superior
    lcd.setCursor(0, 1); // Posiciona o cursor do LCD na coluna 0, linha 1
    lcd.print("P1:Solo  P2:Duo"); // Exibe as opções de seleção de modo na linha inferior
} // Fim da função showMenu()

void backMenu(){ // Função que reinicia o estado do jogo e retorna ao menu principal
    currentState = MENU; // Define o estado atual do jogo de volta para MENU
    currentLevel = 1; // Reinicia o nível atual para o nível 1
    pointsP1 = 0; // Zera a pontuação do Jogador 1
    pointsP2 = 0; // Zera a pontuação do Jogador 2

    // Evita que segurar o botão reinicie imediatamente
    digitalWrite(LEDR, LOW); // Garante que o LED vermelho esteja apagado
    digitalWrite(LEDG, LOW); // Garante que o LED verde esteja apagado
    p1PreviousState = (digitalRead(BTN_P1) == LOW); // Atualiza o estado anterior de P1 com a leitura atual para evitar clique fantasma
    p2PreviousState = (digitalRead(BTN_P2) == LOW); // Atualiza o estado anterior de P2 com a leitura atual para evitar clique fantasma

    showMenu(); // Chama a função para desenhar novamente o menu na tela
} // Fim da função backMenu()

void startRound() { // Função que prepara e inicia uma nova rodada de jogo
    digitalWrite(LEDG, LOW); // Apaga o LED verde
    digitalWrite(LEDR, LOW); // Apaga o LED vermelho

    lcd.clear(); // Limpa a tela do display LCD
    lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
    lcd.print("=== Level "); // Exibe o texto "=== Level "
    lcd.print(currentLevel); // Exibe o número do nível atual
    lcd.print(" ==="); // Exibe " ===" completando o cabeçalho do nível
    delay(1500); // Pausa a execução por 1500 milissegundos (1,5 segundos)

    if (currentState == SINGLEPLAYER) { // Verifica se o modo de jogo atual é Singleplayer
        if (currentLevel == 1) { // Se estiver no nível 1
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0, 0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("Intervalo 3 a 7"); // Informa que o intervalo de acerto é entre 3 e 7 segundos
            lcd.setCursor(0, 1);
            lcd.print("Ta Facil");
        } // Fecha o bloco do nível 1 e mantém comentário de debug serial
        else if (currentLevel == 2) { // Caso contrário, se estiver no nível 2
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0, 0); // Posiciona o cursor na coluna 0, linha 0 
            lcd.print("Invertvalo 3 a 5"); // Informa que o intervalo de acerto é entre 3 e 5 segundos
            lcd.setCursor(0, 1);        
            lcd.print("Desista");
        }// Fecha o bloco do nível 2 e mantém comentário de debug serial
        else if (currentLevel == 3) { // Caso contrário, se estiver no nível 3
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0, 0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("Invertvalo entre"); // Exibe a primeira linha da instrução do nível 3
            lcd.setCursor(0, 1); // Posiciona o cursor na coluna 0, linha 1
            lcd.print("2,5 a 3s"); // Exibe o intervalo de 2,5 a 3 segundos na linha inferior
        }// Fecha o bloco do nível 3 e mantém comentário de debug serial
        else { // Caso esteja em qualquer outro nível (nível 4 / final)
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0 ,0); // Posiciona o cursor na coluna 0, linha 0
            lcd.print("APERTO PERFEITO"); // Exibe o desafio final na linha superior
            lcd.setCursor(4,1); // Posiciona o cursor na coluna 4, linha 1
            lcd.print("1 SEGUNDO"); // Exibe o objetivo de 1 segundo na linha inferior
        }
    } else if (currentState == MULTIPLAYER) {
        unsigned long target = gainTimeTargetDuo(currentLevel);
        lcd.clear();
        lcd.setCursor(0 ,0);
        lcd.print("TEMPO ALVO: "); lcd.print(target/ 1000.2); lcd.print(" s");
        lcd.setCursor(0, 1);
        lcd.print("Vai Legal!");
    }

    // Contagem Regressiva
    delay(3000);
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Prepare-se");
    for (int i = 0; i < 5; i++){ // Animação
        lcd.setCursor(i+11, 0);
        lcd.print(".");
        delay(400);
    }
    lcd.clear();

    int count = 0;
    for (int i = 5; i >= 1; i-= 1){
        lcd.setCursor(count, 0); // Pula 2 colunas e printa na tela 5 4 3 2 1 ...
        count += 2;
        lcd.print(i);    
        digitalWrite(LEDG, HIGH); // Acende o Led Verder
        digitalWrite(LEDR, LOW); // Apaga o Led Vermelho
        delay(500);
        digitalWrite(LEDR, HIGH); // Acende o Led Vermelho
        digitalWrite(LEDG, LOW); // Apaga o Led Verde
        delay(500);
    }

    digitalWrite(LEDR, LOW); // Apaga os 2 Leds
    digitalWrite(LEDG, LOW);
    lcd.clear();
    lcd.setCursor(4 ,0);
    lcd.print("Valendo!!! ");
    lcd.setCursor(2,1);
    lcd.print("QUEBRA TUDO!");
    digitalWrite(LEDR, HIGH);
    digitalWrite(LEDG, HIGH);
    delay(2000);
    digitalWrite(LEDR, LOW);
    digitalWrite(LEDG, LOW);
    lcd.clear();
    startTime = millis();

   // Reset das váriaveis para a rodada
   p1AlreadyPlay = false;
   p2AlreadyPlay = false;
   p1PreviousState = (digitalRead(BTN_P1) == LOW);
   p2PreviousState = (digitalRead(BTN_P2) == LOW);  

}

