// --- FUNÇÕES UTILS --- 
// Calcula a diferença absoluta de tempo sem risco de números negativos
int diffCalculator(int target, unsigned long gain) { // Declara a função que recebe o tempo alvo (target) e o tempo obtido pelo jogador (gain)
    if (target > gain) return target - gain; // Se o tempo alvo for maior que o obtido, retorna a subtração (target - gain) para garantir resultado positivo
    else if (gain > target ) return gain - target; // E se gain for maior que target, retorna (gain - target), obtendo a diferença absoluta 
    else return 0; // Caso contrário retorna zero
} // Fim da função diffCalculator()
// --- LÓGICA DE TEMPOS ---

// Retorna os limtes para o Singleplayer
int limFinalSingle(int level) { // Declara a função que define o tempo máximo de espera (timeout em ms) para cada nível do modo Singleplayer
    switch(level) { // Avalia o valor do nível atual passado como parâmetro
        case 1: return 10000; // Para o nível 1, retorna o limite de 10000 ms (10 segundos)
        case 2: return 7000; // Para o nível 2, retorna o limite de 7000 ms (7 segundos)
        case 3: return 5000; // Para o nível 3, retorna o limite de 5000 ms (5 segundos)
        case 4: return 4000; // Para o nível 4, retorna o limite de 4000 ms (4 segundos)
        default: return 10000; // Para qualquer outro valor inesperado de nível, retorna um limite padrão de 10000 ms (10 segundos)
    } // Fim da estrutura switch
} // Fim da função limFinalSingle()

bool checkHitSingle(unsigned long time, int level) { // Declara a função booleana que verifica se o clique no modo Singleplayer ocorreu dentro da janela válida
    switch (level) { // Avalia o nível atual para aplicar a regra de tempo correspondente
    case 1: return time >= 3000 && time <= 7000; // No nível 1, retorna verdadeiro se o tempo estiver entre 3000 ms (3s) e 7000 ms (7s)
    case 2: return 3000 <= time && time <= 5000; // No nível 2, retorna verdadeiro se o tempo estiver entre 3000 ms (3s) e 5000 ms (5s)
    case 3: return 2500 <= time && time <= 3000; // No nível 3, retorna verdadeiro se o tempo estiver entre 2500 ms (2,5s) e 3000 ms (3s)
    case 4: return 1000 == time ; // No nível 4, retorna verdadeiro apenas se o tempo for exatamente igual a 1000 ms (1 segundo)
    default: return false; // Para qualquer outro valor de nível, retorna falso
  } // Fim da estrutura switch
} // Fim da função checkHitSingle()

// Retorna o tmepo alvo exato para o Multiplayer
int gainTimeTargetDuo(int level) { // Declara a função que retorna o tempo alvo (em ms) que os jogadores devem tentar acertar no modo Multiplayer
    switch (level) { // Avalia o nível atual da partida
        case 1: return 5000; // No nível 1, o tempo alvo é 5000 ms (5 segundos)
        case 2: return 4000; // No nível 2, o tempo alvo é 4000 ms (4 segundos)
        case 3: return 3000; // No nível 3, o tempo alvo é 3000 ms (3 segundos)
        case 4: return 1000; // No nível 4, o tempo alvo é 1000 ms (1 segundo)
        default: return 10000; // Para qualquer outro valor inesperado de nível, define o tempo alvo padrão como 10000 ms (10 segundos)
    } // Fim da estrutura switch
} // Fim da função gainTimeTargetDuo()