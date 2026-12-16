#include <stdio.h>

int main(void)
{
    int masa;
    int odwazniki[4] = {1, 3, 9, 27};
    int i, j, k, l;
    int lewa, prawa, liczba;
    int min = 5;
    int najlepsze[4] = {0, 0, 0, 0};
    int ustawienie[4];

    printf("Podaj mase przedmiotu (1-40): ");
    scanf("%d", &masa);

    if (masa < 1 || masa > 40)
    {
        printf("Nieprawidlowa masa!\n");
        return 1;
    }

    for (i = -1; i <= 1; i++)
    {
        for (j = -1; j <= 1; j++)
        {
            for (k = -1; k <= 1; k++)
            {
                for (l = -1; l <= 1; l++)
                {
                    ustawienie[0] = i;
                    ustawienie[1] = j;
                    ustawienie[2] = k;
                    ustawienie[3] = l;

                    lewa = masa;
                    prawa = 0;
                    liczba = 0;

                    for (int a = 0; a < 4; a++)
                    {
                        if (ustawienie[a] == -1)
                        {
                            lewa += odwazniki[a];
                            liczba++;
                        }
                        else if (ustawienie[a] == 1)
                        {
                            prawa += odwazniki[a];
                            liczba++;
                        }
                    }

                    if (lewa == prawa && liczba < min)
                    {
                        min = liczba;

                        for (int a = 0; a < 4; a++)
                        {
                            najlepsze[a] = ustawienie[a];
                        }
                    }
                }
            }
        }
    }

    printf("Lewa: ");
    for (i = 0; i < 4; i++)
    {
        if (najlepsze[i] == -1)
            printf("%d ", odwazniki[i]);
    }

    printf("\nPrawa: ");
    for (i = 0; i < 4; i++)
    {
        if (najlepsze[i] == 1)
            printf("%d ", odwazniki[i]);
    }

    printf("\nLiczba odwaznikow: %d\n", min);

    return 0;
}
