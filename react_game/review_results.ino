// --- AVALIAÇÃO DE RESULTADOS ---

void rateSinglePlayer(int time, bool hit){ // Função que avalia o resultado da rodada no modo Singleplayer, recebendo o tempo e se o jogador acertou
    lcd.clear(); // Limpa todo o conteúdo da tela do LCD
    lcd.setCursor(0,0); // Posiciona o cursor do LCD na coluna 0, linha 0
    lcd.print("Tempo do P1: "); // Exibe o texto "Tempo do P1: " na primeira linha
    lcd.setCursor(8, 1); // Posiciona o cursor do LCD na coluna 8, linha 1
    lcd.print(time/ 1000.0, 3); // Converte o tempo de milissegundos para segundos e exibe com 3 casas decimais
    lcd.print(" s"); // Exibe a unidade " s" (segundos) logo após o número
    delay(2000); // Pausa a execução por 2000 milissegundos (2 segundos) para leitura

    if (hit) { // Verifica se o jogador acertou dentro do intervalo de tempo permitido
        digitalWrite(LEDG, HIGH); // Acende o LED verde indicando acerto
        lcd.clear(); lcd.setCursor(0 ,0); lcd.print("ACERTOU!!"); // Limpa o LCD, posiciona o cursor em (0,0) e exibe "ACERTOU!!"
        //Serial.println("ACERTOU!"); // Linha comentada para debug serial
        delay(2000); // Aguarda 2 segundos
        currentLevel++; // Incrementa o nível atual do jogador em 1

        if (currentLevel > TOTAL_LEVELS) { // Verifica se o jogador ultrapassou o número máximo de níveis do jogo
            digitalWrite(LEDR, HIGH); // Acende o LED vermelho (junto com o verde que já está aceso)
            digitalWrite(LEDG, HIGH); // Garante que o LED verde esteja aceso para efeito visual de vitória
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0 ,0); lcd.print("PARABENS"); // Posiciona o cursor em (0,0) e exibe "PARABENS"
            lcd.setCursor(0, 1); lcd.print("Venceu TUDO!!"); // Posiciona o cursor em (0,1) e exibe "Venceu TUDO!!"
            //Serial.println("\nPARABENS! Voce venceu todos os niveis!"); // Linha comentada para debug serial
            delay(4000); // Pausa por 4 segundos para celebrar a vitória
            backMenu(); // Chama a função que reinicia as variáveis e volta ao menu principal
        } else { // Caso ainda existam níveis a serem jogados
            startRound(); // Inicia a próxima rodada no novo nível
        } // Fim da verificação de conclusão de todos os níveis
    } else { // Caso o jogador tenha errado (clicou fora do tempo ou estourou o limite)
        digitalWrite(LEDR, HIGH); // Acende o LED vermelho indicando erro/derrota
        lcd.clear(); // Limpa a tela do LCD
        lcd.setCursor(4, 0); lcd.print("Melhore"); // Posiciona o cursor na coluna 4, linha 0 e exibe "Melhore"
        lcd.setCursor(2, 1); lcd.print("VOCE PERDEU"); // Posiciona o cursor na coluna 2, linha 1 e exibe "VOCE PERDEU"
        //Serial.println("VOCE PERDEU! Fim de jogo."); // Linha comentada para debug serial
        tone(BUZ, 280, 3000); // Emite um som grave de 280 Hz no buzzer por 3000 milissegundos (3 segundos)
        delay(3000); // Aguarda 3 segundos enquanto o som toca e a mensagem é exibida
        backMenu(); // Retorna ao menu principal
    } // Fim do bloco if (hit)
} // Fim da função rateSinglePlayer()

void rateMultiplayer() { // Função que compara os tempos e define o vencedor da rodada no modo Multiplayer
    int target = gainTimeTargetDuo(currentLevel); // Obtém o tempo alvo (em ms) estipulado para o nível atual no modo dupla
    int missP1 = diffCalculator(target, timePressP1); // Calcula a diferença absoluta (margem de erro) entre o alvo e o tempo do P1
    int missP2 = diffCalculator(target, timePressP2); // Calcula a diferença absoluta (margem de erro) entre o alvo e o tempo do P2
    lcd.clear(); // Limpa a tela do LCD
    lcd.setCursor(0, 0); lcd.print("P1: "); lcd.print(timePressP1 / 1000.0, 3); lcd.print("s"); // Exibe na linha 0 o tempo em que P1 apertou (em segundos, com 3 casas)
    lcd.setCursor(0, 1); lcd.print("(Margem "); lcd.print(missP1/ 1000.0, 3); lcd.print("s)"); // Exibe na linha 1 o quanto P1 errou em relação ao tempo alvo
    delay(2000); // Aguarda 2 segundos para os jogadores verem o resultado de P1

    lcd.clear(); // Limpa a tela do LCD
    lcd.setCursor(0, 0); lcd.print("P2: "); lcd.print(timePressP2 / 1000.0, 3); lcd.print("s"); // Exibe na linha 0 o tempo em que P2 apertou (em segundos, com 3 casas)
    lcd.setCursor(0, 1); lcd.print("(Margem "); lcd.print(missP2/ 1000.0, 3); lcd.print("s)"); // Exibe na linha 1 o quanto P2 errou em relação ao tempo alvo
    delay(2000); // Aguarda 2 segundos para os jogadores verem o resultado de P2

    if (missP1 < missP2) { // Verifica se a margem de erro do P1 foi menor que a do P2 (P1 chegou mais perto do alvo)
        lcd.clear(); // Limpa a tela do LCD
        lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
        lcd.print("P1 mais preciso!"); // Exibe mensagem informando que P1 teve maior precisão
        lcd.setCursor(0,1); // Posiciona o cursor na coluna 0, linha 1
        lcd.print("Ponto para P1"); // Informa que P1 ganhou o ponto da rodada
        pointsP1++; // Adiciona 1 ponto à pontuação geral do Jogador 1
        delay(2000); // Aguarda 2 segundos
        digitalWrite(LEDG, HIGH); // Acende o LED verde (cor referente ao P1)
    } else if (missP2 < missP1) { // Caso contrário, verifica se a margem de erro do P2 foi menor que a do P1
        lcd.clear(); // Limpa a tela do LCD
        lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
        lcd.print("P2 mais preciso!"); // Exibe mensagem informando que P2 teve maior precisão
        lcd.setCursor(0,1); // Posiciona o cursor na coluna 0, linha 1
        lcd.print("Ponto para P2"); // Informa que P2 ganhou o ponto da rodada
        delay(2000); // Aguarda 2 segundos
        pointsP2++; // Adiciona 1 ponto à pontuação geral do Jogador 2
        digitalWrite(LEDR, HIGH); // Acende o LED vermelho (cor referente ao P2)
    } else { // Caso ambos tenham exatamente a mesma margem de erro
        lcd.clear(); // Limpa a tela do LCD
        lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
        lcd.print(">>> EMPATE!"); // Exibe mensagem de empate na linha 0
        lcd.setCursor(0,1); // Posiciona o cursor na coluna 0, linha 1
        lcd.print("Ninguem PONTUA!"); // Informa que nenhum jogador ganhou ponto nesta rodada
        digitalWrite(LEDG, HIGH); // Acende o LED verde
        digitalWrite(LEDR, HIGH); // Acende o LED vermelho junto com o verde para sinalizar empate
    } // Fim da comparação de precisão entre P1 e P2

    lcd.clear(); // Limpa a tela do LCD
    lcd.setCursor(0,0); // Posiciona o cursor na coluna 0, linha 0
    lcd.print("PLACAR GERAL"); // Exibe o cabeçalho "PLACAR GERAL"
    lcd.setCursor(0,1); // Posiciona o cursor na coluna 0, linha 1
    lcd.print("P1->"); // Exibe o rótulo do Jogador 1
    lcd.print(pointsP1); // Exibe a pontuação atual do Jogador 1
    lcd.setCursor(6, 1); // Posiciona o cursor na coluna 6, linha 1
    lcd.print("P2->"); // Exibe o rótulo do Jogador 2
    lcd.print(pointsP2); // Exibe a pontuação atual do Jogador 2
    delay(4000); // Aguarda 4 segundos para os jogadores conferirem o placar geral
    currentLevel++; // Avança para o próximo nível/rodada

    //Verificar se o jogo acabou
    if (currentLevel <= TOTAL_LEVELS) { // Verifica se o nível atual ainda está dentro do limite total de rodadas
        startRound(); // Inicia a próxima rodada do duelo
    } else { // Caso todas as rodadas tenham sido concluídas
        lcd.clear(); // Limpa a tela do LCD
        lcd.setCursor(0, 0); // Posiciona o cursor na coluna 0, linha 0
        lcd.print("RESULTADO FINAL"); // Exibe "RESULTADO FINAL" na primeira linha
        delay(2000); // Aguarda 2 segundos criando suspense antes de mostrar o campeão
        //Serial.println("\n=== RESULTADO FINAL DO DUELO ==="); // Linha comentada para debug serial
        if (pointsP1 > pointsP2) { // Verifica se o Jogador 1 terminou com mais pontos que o Jogador 2
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(5 , 0); // Posiciona o cursor na coluna 5, linha 0
            lcd.print("PLAYER 1"); // Exibe "PLAYER 1" centralizado na linha superior
            lcd.setCursor(4, 1); // Posiciona o cursor na coluna 4, linha 1
            lcd.print("VENCEU"); // Exibe "VENCEU" na linha inferior

        }else if (pointsP2 > pointsP1) { // Caso contrário, verifica se o Jogador 2 terminou com mais pontos que o Jogador 1
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(5 , 0); // Posiciona o cursor na coluna 5, linha 0
            lcd.print("PLAYER 2"); // Exibe "PLAYER 2" centralizado na linha superior
            lcd.setCursor(4, 1); // Posiciona o cursor na coluna 4, linha 1
            lcd.print("VENCEU"); // Exibe "VENCEU" na linha inferior
        }//Serial.println("PLAYER 2 VENCEU O JOGO"); // Fecha o bloco do P2 e mantém comentário de debug serial na mesma linha
        else { // Caso ambos tenham terminado a partida com a mesma pontuação
            lcd.clear(); // Limpa a tela do LCD
            lcd.setCursor(0, 0); // Posiciona o cursor na coluna 1, linha 0
            lcd.print("O JOGO TERMINOU"); // Exibe "O JOGO TERMINOU" na linha superior
            lcd.setCursor(0, 1); // Posiciona o cursor na coluna 2, linha 1
            lcd.print("EMPATADO"); // Exibe "EMPATADO" na linha inferior
        delay(5000); // Aguarda 5 segundos exibindo o resultado final da partida
        backMenu(); // Retorna ao menu inicial e reseta o estado do jogo
        }
    } // Fim da verificação de fim de jogo
} // Fim da função rateMultiplayer()1