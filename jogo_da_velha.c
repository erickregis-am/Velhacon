#include <stdio.h>
 
#define FOR 1
#define BACK -1
#define STATIC 0
#define TRUE 1
#define FALSE 0

int main(){

    // Matriz de Movimentação (onde as peças andam)
    int pinMtx[3][3] = {
        {1,0,0},
        {0,0,0},
        {0,0,2}
    };

    // Matriz Final (onde as posições confirmadas são salvas para análise)
    int pinMtxF[3][3] = {
        {0,0,0},
        {0,0,0},
        {0,0,0}
    };

    int x = 0; int y = 0;
    int posI = 0; int posJ = 0;

    int x2 = 0; int y2 = 0;
    int posI2 = 0; int posJ2 = 0;

    int conf1 = FALSE;
    int conf2 = FALSE;

    int rodada = 1;
    int qntRodada = 12;

    int vit1 = FALSE;
    int vit2 = FALSE;

    // CORREÇÃO 1: O jogo roda ENQUANTO a rodada for menor que o limite E ninguém tiver vencido ainda
    while (rodada <= qntRodada && !vit1 && !vit2) {

        // Bloco de Análise de Vitória (Lê a pinMtxF atualizada na rodada anterior)
        if((pinMtxF[0][0] == 1 && pinMtxF[0][1] == 1 && pinMtxF[0][2] == 1) ||
           (pinMtxF[1][0] == 1 && pinMtxF[1][1] == 1 && pinMtxF[1][2] == 1) ||
           (pinMtxF[2][0] == 1 && pinMtxF[2][1] == 1 && pinMtxF[2][2] == 1) ||
           (pinMtxF[0][0] == 1 && pinMtxF[1][0] == 1 && pinMtxF[2][0] == 1) ||
           (pinMtxF[0][1] == 1 && pinMtxF[1][1] == 1 && pinMtxF[2][1] == 1) ||
           (pinMtxF[0][2] == 1 && pinMtxF[1][2] == 1 && pinMtxF[2][2] == 1) ||
           (pinMtxF[0][0] == 1 && pinMtxF[1][1] == 1 && pinMtxF[2][2] == 1) ||
           (pinMtxF[0][2] == 1 && pinMtxF[1][1] == 1 && pinMtxF[2][0] == 1)){ // CORREÇÃO 3: Adicionada diagonal secundária

            vit1 = TRUE;
            break; // Interrompe o jogo imediatamente

        } else if((pinMtxF[0][0] == 2 && pinMtxF[0][1] == 2 && pinMtxF[0][2] == 2) ||
                  (pinMtxF[1][0] == 2 && pinMtxF[1][1] == 2 && pinMtxF[1][2] == 2) ||
                  (pinMtxF[2][0] == 2 && pinMtxF[2][1] == 2 && pinMtxF[2][2] == 2) ||
                  (pinMtxF[0][0] == 2 && pinMtxF[1][0] == 2 && pinMtxF[2][0] == 2) ||
                  (pinMtxF[0][1] == 2 && pinMtxF[1][1] == 2 && pinMtxF[2][1] == 2) ||
                  (pinMtxF[0][2] == 2 && pinMtxF[1][2] == 2 && pinMtxF[2][2] == 2) ||
                  (pinMtxF[0][0] == 2 && pinMtxF[1][1] == 2 && pinMtxF[2][2] == 2) ||
                  (pinMtxF[0][2] == 2 && pinMtxF[1][1] == 2 && pinMtxF[2][0] == 2)){ // CORREÇÃO 3: Adicionada diagonal secundária
                    
            vit2 = TRUE;
            break; // Interrompe o jogo imediatamente
        }

        int emptyBlocks = 0;
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                if(pinMtxF[i][j] == 0){
                    emptyBlocks++;
                }
            }
        }

        if(emptyBlocks == 0 && !vit1 && !vit2){
            printf("\n=================================");
            printf("\nFIM DE JOGO! Deu velha! O tabuleiro esta cheio.");
            printf("\n=================================\n");
            break; // Sai do loop principal, encerrando o jogo
        }
        
        // TURNO DO JOGADOR 1
        if(rodada % 2 != 0){
            conf1 = FALSE; // Reseta a confirmação para a nova rodada
            int under1 = 0;
            do {
                // Encontra a posição atual do pino 1 na matriz de movimentação
                for(int i = 0; i < 3; i++){
                    for(int j = 0; j < 3; j++){
                        if(pinMtx[i][j] == 1){
                            posI = i;
                            posJ = j;
                        }
                    }
                }

                printf("\n[Jogador 1] Insira o movimento (X e Y): \n");
                printf("X1: "); scanf("%d", &x);
                printf("Y1: "); scanf("%d", &y);

                // Processa o movimento na matriz de movimentação (pinMtx)
                if(x == FOR && y == STATIC && posJ < 2){
                    pinMtx[posI][posJ] = under1;
                    under1 = pinMtx[posI][posJ+FOR];
                    pinMtx[posI][posJ+FOR] = 1;
                    posJ += FOR; // Atualiza a posição local para o print correto
                }
                else if(x == BACK && y == STATIC && posJ > 0){
                    pinMtx[posI][posJ] = under1;
                    under1 = pinMtx[posI][posJ+BACK];
                    pinMtx[posI][posJ+BACK] = 1;
                    posJ += BACK;
                }
                else if(x == STATIC && y == FOR && posI > 0){
                    pinMtx[posI][posJ] = under1;
                    under1 = pinMtx[posI-FOR][posJ];
                    pinMtx[posI-FOR][posJ] = 1;
                    posI -= FOR;
                }
                else if(x == STATIC && y == BACK && posI < 2){
                    pinMtx[posI][posJ] = under1;
                    under1 = pinMtx[posI-BACK][posJ];
                    pinMtx[posI-BACK][posJ] = 1;
                    posI -= BACK;
                }

                // Mostra o tabuleiro de movimentação atualizado
                printf("\nTabuleiro de Movimentacao:");
                for(int i = 0; i < 3; i++){
                    printf("\n");
                    for(int j = 0; j < 3; j++){
                        printf("%d ", pinMtx[i][j]);
                    }
                }

                printf("\nConfirmar jogada (1 - Sim / 0 - Nao): ");
                scanf("%d", &conf1);
                
                // CORREÇÃO 2: SALVAMENTO EXCLUSIVO NA MATRIZ FINAL
                // Se o jogador confirmou, salvamos a posição final na pinMtxF IMEDIATAMENTE
                if(conf1 == TRUE){
                    if(under1 == 2){
                        printf("CONFIRMAÇÃO INVÁLIDA!");
                        conf1 = FALSE;
                    } else{
                        pinMtxF[posI][posJ] = 1;
                    }
                }
                
            } while (conf1 != TRUE);

        } else { 
            // TURNO DO JOGADOR 2
            conf2 = FALSE; // Reseta a confirmação
            int under2 = 0;
            do {
                for(int i = 0; i < 3; i++){
                    for(int j = 0; j < 3; j++){
                        if(pinMtx[i][j] == 2){
                            posI2 = i;
                            posJ2 = j;
                        }
                    }
                }

                printf("\n[Jogador 2] Insira o movimento (X e Y): \n");
                printf("X2: "); scanf("%d", &x2);
                printf("Y2: "); scanf("%d", &y2);

                if(x2 == FOR && y2 == STATIC && posJ2 < 2){
                    pinMtx[posI2][posJ2] = under2;
                    under2 = pinMtx[posI2][posJ2+FOR];
                    pinMtx[posI2][posJ2+FOR] = 2;
                    posJ2 += FOR;
                }
                else if(x2 == BACK && y2 == STATIC && posJ2 > 0){
                    pinMtx[posI2][posJ2] = under2;
                    under2 = pinMtx[posI2][posJ2+BACK];
                    pinMtx[posI2][posJ2+BACK] = 2;
                    posJ2 += BACK;
                }
                else if(x2 == STATIC && y2 == FOR && posI2 > 0){
                    pinMtx[posI2][posJ2] = under2;
                    under2 = pinMtx[posI2-FOR][posJ2];
                    pinMtx[posI2-FOR][posJ2] = 2;
                    posI2 -= FOR;
                }
                else if(x2 == STATIC && y2 == BACK && posI2 < 2){
                    pinMtx[posI2][posJ2] = under2;
                    under2 = pinMtx[posI2-BACK][posJ2];
                    pinMtx[posI2-BACK][posJ2] = 2;
                    posI2 -= BACK;
                }

                printf("\nTabuleiro de Movimentacao:");
                for(int i = 0; i < 3; i++){
                    printf("\n");
                    for(int j = 0; j < 3; j++){
                        printf("%d ", pinMtx[i][j]);
                    }
                }

                printf("\nConfirmar jogada (1 - Sim / 0 - Nao): ");
                scanf("%d", &conf2);

                // CORREÇÃO 2: SALVAMENTO EXCLUSIVO NA MATRIZ FINAL
                if(conf2 == TRUE){
                    if(under2 == 1){
                        printf("CONFIRMAÇÃO INVÁLIDA!");
                        conf2 = FALSE;
                    } else{
                        pinMtxF[posI2][posJ2] = 2;
                    }
                }

            } while (conf2 != TRUE);
        }

        // Mostra a parcial da Matriz Final de Análise após o turno terminar
        printf("\n\n--- MATRIZ DE ANALISE (Rastro ate agora) ---");
        for(int i = 0; i < 3; i++){
            printf("\n");
            for(int j = 0; j < 3; j++){
                printf("%d ", pinMtxF[i][j]);
            }
        }
        printf("\n--------------------------------------------\n");

        rodada++;
    }

    // FIM DO JOGO: Tela final de resultados
    printf("\n=================================");
    if (vit1) {
        printf("\nFIM DE JOGO! O JOGADOR 1 VENCEU!");
    } else if (vit2) {
        printf("\nFIM DE JOGO! O JOGADOR 2 VENCEU!");
    } else {
        printf("\nFIM DE JOGO! Empate (limite de rodadas atingido).");
    }
    printf("\n=================================");

    printf("\n\nMatriz Final de Analise Completa: \n");
    for(int i = 0; i < 3; i++){
        printf("\n");
        for(int j = 0; j < 3; j++){
            printf("%d ", pinMtxF[i][j]);
        }
    }
    printf("\n");

    return 0;
}