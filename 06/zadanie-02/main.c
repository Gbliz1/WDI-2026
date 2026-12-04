#include <stdio.h>

int main(void) {
    int macierz[3][3];
    int macierz_T[3][3];
    int i,j;
    printf("Podaj liczby:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf(" Podaj liczbe [%d] [%d]",i,j);
            scanf("%d", &macierz[i][j]);
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf(" %d", macierz[i][j]);
        }
        printf("\n");
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            macierz_T[i][j] = macierz[j][i];
        }
    }
    printf("Macierz transponowana:\n");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            printf(" %d", macierz_T[i][j]);
        }
        printf("\n");
    }
    return 0;
}
