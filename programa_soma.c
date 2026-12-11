#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int verboso = 0;
    int inicio_args = 1;

    if (argc > 1 && strcmp(argv[1], "-v") == 0) {
        verboso = 1;
        inicio_args = 2;
    }

    int vars[100] = {0}; 

    for (int i = inicio_args; i < argc; i++) {
        vars[i - inicio_args + 1] = atoi(argv[i]);
    }

    int prog[][3] = {
        {0, 3, 0},  // 0: INC Z1        -> Z1 = 1 (Cria o "GOTO" incondicional)
        
        // LOOP PARA SOMAR X1 EM Y
        {2, 1, 3},  // 1: JNZ X1, 3     -> Se X1 != 0, pula para linha 3
        {2, 3, 6},  // 2: JNZ Z1, 6     -> (GOTO) Vai para a linha 6 (inicio do X2)
        {1, 1, 0},  // 3: DEC X1        -> X1 = X1 - 1
        {0, 0, 0},  // 4: INC Y         -> Y = Y + 1
        {2, 3, 1},  // 5: JNZ Z1, 1     -> (GOTO) Volta para a linha 1

        // LOOP PARA SOMAR X2 EM Y
        {2, 2, 8},  // 6: JNZ X2, 8     -> Se X2 != 0, pula para linha 8
        {2, 3, 11}, // 7: JNZ Z1, 11    -> (GOTO) Vai para a linha 11 (Fim do programa)
        {1, 2, 0},  // 8: DEC X2        -> X2 = X2 - 1
        {0, 0, 0},  // 9: INC Y         -> Y = Y + 1
        {2, 3, 6}   // 10: JNZ Z1, 6    -> (GOTO) Volta para a linha 6
    };

    int tamanho_programa = 11;
    int pc = 0;


    while (pc < tamanho_programa) {
        int op = prog[pc][0];
        int v = prog[pc][1];
        int alvo = prog[pc][2];

        if (op == 0) {          // INC
            vars[v]++;
            pc++;               // Vai para a próxima linha
        } 
        else if (op == 1) {     // DEC
            if (vars[v] > 0) vars[v]--; // Não deixa ficar negativo
            pc++;
        } 
        else if (op == 2) {     // JNZ (IF V != 0 GOTO)
            if (vars[v] != 0) pc = alvo; // Pula para o alvo
            else pc++;                   // Senão, só avança
        }

        if (verboso) {
            printf("Linha %02d | Y=%d, X1=%d, X2=%d, Z1=%d\n", pc - 1, vars[0], vars[1], vars[2], vars[3]);
        }
    }

    printf("\nSoma (Y): %d\n", vars[0]);
    return 0;
}