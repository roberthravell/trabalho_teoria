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

        // REPETE A SOMA DE X2, UMA VEZ PARA CADA UNIDADE DE X1
        {2, 1, 3},  // 1: JNZ X1, 3     -> Se X1 != 0, inicia uma repeticao
        {2, 3, 15}, // 2: JNZ Z1, 15    -> (GOTO) Vai para o fim do programa
        {1, 1, 0},  // 3: DEC X1        -> X1 = X1 - 1

        // SOMA X2 EM Y E GUARDA UMA COPIA EM Z2
        {2, 2, 6},  // 4: JNZ X2, 6     -> Se X2 != 0, soma uma unidade
        {2, 3, 10}, // 5: JNZ Z1, 10    -> (GOTO) Vai restaurar X2
        {1, 2, 0},  // 6: DEC X2        -> X2 = X2 - 1
        {0, 4, 0},  // 7: INC Z2        -> Guarda a unidade em Z2
        {0, 0, 0},  // 8: INC Y         -> Y = Y + 1
        {2, 3, 4},  // 9: JNZ Z1, 4     -> (GOTO) Volta para o loop de soma

        // RESTAURA X2 A PARTIR DE Z2
        {2, 4, 12}, // 10: JNZ Z2, 12   -> Se Z2 != 0, restaura uma unidade
        {2, 3, 1},  // 11: JNZ Z1, 1    -> (GOTO) Inicia a proxima repeticao
        {1, 4, 0},  // 12: DEC Z2        -> Z2 = Z2 - 1
        {0, 2, 0},  // 13: INC X2        -> Restaura uma unidade em X2
        {2, 3, 10}  // 14: JNZ Z1, 10   -> (GOTO) Volta para o loop de restauracao
    };

    int tamanho_programa = 15;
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
            printf("Linha %02d | Y=%d, X1=%d, X2=%d, Z1=%d, Z2=%d\n",
                   pc - 1, vars[0], vars[1], vars[2], vars[3], vars[4]);
        }
    }

    printf("\nMultiplicacao (Y): %d\n", vars[0]);
    return 0;
}