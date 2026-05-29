#include <stdio.h>
 
#define FOR 1
#define BACK -1
#define STATIC 0
#define TRUE 1
#define FALSE 0


int main(){

    int pinMtx[3][3] = {
        {1,0,0},
        {0,0,0},
        {0,0,2}
    };

    int pinMtxF[3][3] = {
        {0,0,0},
        {0,0,0},
        {0,0,0}
    };

    int x = 0;
    int y = 0;
    int posI = 0;
    int posJ = 0;

    int x2 = 0;
    int y2 = 0;
    int posI2 = 0;
    int posJ2 = 0;

    int conf1 = FALSE;
    int conf2 = FALSE;

    int rodada = 1;
    int qntRodada = 12;

    int vit1 = FALSE;
    int vit2 = FALSE;

    while (rodada < qntRodada || vit1 || vit2) {

        if((pinMtxF[0][0] == 1 && pinMtxF[0][1] == 1 && pinMtxF[0][2] == 1) ||
           (pinMtxF[1][0] == 1 && pinMtxF[1][1] == 1 && pinMtxF[1][2] == 1) ||
           (pinMtxF[2][0] == 1 && pinMtxF[2][1] == 1 && pinMtxF[2][2] == 1) ||
           (pinMtxF[0][0] == 1 && pinMtxF[1][0] == 1 && pinMtxF[2][0] == 1) ||
           (pinMtxF[0][1] == 1 && pinMtxF[1][1] == 1 && pinMtxF[2][1] == 1) ||
           (pinMtxF[0][2] == 1 && pinMtxF[1][2] == 1 && pinMtxF[2][2] == 1) ||
           (pinMtxF[0][0] == 1 && pinMtxF[1][1] == 1 && pinMtxF[2][2] == 1)){

            vit1 = TRUE;

           } else if((pinMtxF[0][0] == 2 && pinMtxF[0][1] == 2 && pinMtxF[0][2] == 2) ||
                     (pinMtxF[1][0] == 2 && pinMtxF[1][1] == 2 && pinMtxF[1][2] == 2) ||
                     (pinMtxF[2][0] == 2 && pinMtxF[2][1] == 2 && pinMtxF[2][2] == 2) ||
                     (pinMtxF[0][0] == 2 && pinMtxF[1][0] == 2 && pinMtxF[2][0] == 2) ||
                     (pinMtxF[0][1] == 2 && pinMtxF[1][1] == 2 && pinMtxF[2][1] == 2) ||
                     (pinMtxF[0][2] == 2 && pinMtxF[1][2] == 2 && pinMtxF[2][2] == 2) ||
                     (pinMtxF[0][0] == 2 && pinMtxF[1][1] == 2 && pinMtxF[2][2] == 2)){
                    
                        vit2 = TRUE;
           }
        
           if(rodada % 2 != 0){
            do {
                printf("\nX1: ");
                scanf("%d", &x);
                printf("Y1: ");
                scanf("%d", &y);

                printf("\n");

                for(int i = 0; i < 3; i++){
                    for(int j = 0; j < 3; j++){
                        if(pinMtx[i][j] == 1){
                            if(conf1 == TRUE){
                                pinMtxF[i][j] = 1;
                                conf1 = FALSE;
                                } 
                            posI = i;
                            posJ = j;
                        }
                    }
                }

                // IF's do jogador 1
                if(x == FOR && y == STATIC && pinMtx[posI][posJ+FOR] != 2 && posJ < 2){
                    pinMtx[posI][posJ] = 0;
                    pinMtx[posI][posJ+FOR] = 1;
                }

                if(x == BACK && y == STATIC && pinMtx[posI][posJ+BACK] != 2 && posJ > 0){
                    pinMtx[posI][posJ] = 0;
                    pinMtx[posI][posJ+BACK] = 1;
                }

                if(x == STATIC && y == FOR && pinMtx[posI-FOR][posJ] != 2 && posI > 0){
                    pinMtx[posI][posJ] = 0;
                    pinMtx[posI-FOR][posJ] = 1;
                }

                if(x == STATIC && y == BACK && pinMtx[posI-BACK][posJ] != 2 && posI < 2){
                    pinMtx[posI][posJ] = 0;
                    pinMtx[posI-BACK][posJ] = 1;
                }

                for(int i = 0; i < 3; i++){
                    printf("\n");
                    for(int j = 0; j < 3; j++){
                        printf("%d ", pinMtx[i][j]);
                    }
                }


                if(conf1 != TRUE){
                    printf("\nConfirmar: ");
                    scanf("%d", &conf1);
                }
                
                
            } while (conf1 != TRUE);
        } else {
            do {
                printf("\nX2: ");
                scanf("%d", &x2);
                printf("Y2: ");
                scanf("%d", &y2);
                
                printf("\n");

                for(int i = 0; i < 3; i++){
                    for(int j = 0; j < 3; j++){
                        if(pinMtx[i][j] == 2){
                            if(conf2 == TRUE){
                                pinMtxF[i][j] = 2;
                                conf2 = FALSE;
                            } 
                            posI2 = i;
                            posJ2 = j;
                            
                        }
                    }
                }


                //IF's do jogador 2
                if(x2 == FOR && y2 == STATIC && pinMtx[posI2][posJ2+FOR] != 1 && posJ2 < 2){
                    pinMtx[posI2][posJ2] = 0;
                    pinMtx[posI2][posJ2+FOR] = 2;
                }

                if(x2 == BACK && y2 == STATIC && pinMtx[posI2][posJ2+BACK] != 1 && posJ2 > 0){
                    pinMtx[posI2][posJ2] = 0;
                    pinMtx[posI2][posJ2+BACK] = 2;
                }

                if(x2 == STATIC && y2 == FOR && pinMtx[posI2-FOR][posJ2] != 1 && posI2 > 0){
                    pinMtx[posI2][posJ2] = 0;
                    pinMtx[posI2-FOR][posJ2] = 2;
                }

                if(x2 == STATIC && y2 == BACK && pinMtx[posI2-BACK][posJ2] != 1 && posI2 < 2){
                    pinMtx[posI2][posJ2] = 0;
                    pinMtx[posI2-BACK][posJ2] = 2;
                }

                for(int i = 0; i < 3; i++){
                    printf("\n");
                    for(int j = 0; j < 3; j++){
                        printf("%d ", pinMtx[i][j]);
                    }
                }

                if(conf2 != TRUE){
                    printf("\nConfirmar: ");
                    scanf("%d", &conf2);
                }

            } while (conf2 != TRUE);
        }

        
     rodada++;
    }

    printf("\n Matriz final: \n");
    for(int i = 0; i < 3; i++){
            printf("\n");
            for(int j = 0; j < 3; j++){
                printf("%d ", pinMtxF[i][j]);
            }
        }

    return 0;
}