#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int wylosowana, podana;
    int proby = 0;

    srand((unsigned int)time(NULL));
    wylosowana = rand() % 100 + 1;

    printf("Odgadnij liczbe (1-100)!\n");

    do {
        printf("Podana liczba: ");
        if (scanf("%d", &podana) != 1) {
            printf("To nie jest poprawna liczba!\n");
            return 1;
        }

        if (podana < 1 || podana > 100) {
            printf("Podaj liczbe z zakresu 1-100!\n");
        } else {
            proby++;
            if (wylosowana > podana) {
                printf("Wylosowana liczba jest wieksza.\n");
            } else if (wylosowana < podana) {
                printf("Wylosowana liczba jest mniejsza.\n");
            } else {
                printf("Brawo! Odgadles w %d probach.\n", proby);
            }
        }
    } while (wylosowana != podana);
    return 0;
}
