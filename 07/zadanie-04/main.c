#include <stdio.h>

int main(void)
{
    int n, cel, k;
    int osoby[30], odpadaja[30];
    int i, j, ile, pozycja, liczba_odpadnietych;

    scanf("%d %d", &n, &cel);

    if (n < 2 || n > 30 || cel < 1 || cel > n)
    {
        printf("Nieprawidlowe dane\n");
        return 1;
    }

    for (k = 1; k <= n; k++)
    {
        for (i = 0; i < n; i++)
        {
            osoby[i] = i + 1;
        }

        ile = n;
        pozycja = 0;
        liczba_odpadnietych = 0;

        while (ile > 1)
        {
            pozycja = (pozycja + k - 1) % ile;

            odpadaja[liczba_odpadnietych] = osoby[pozycja];
            liczba_odpadnietych++;

       
            for (j = pozycja; j < ile - 1; j++)
            {
                osoby[j] = osoby[j + 1];
            }

            ile--;

            if (pozycja == ile)
            {
                pozycja = 0;
            }
        }

        if (osoby[0] == cel)
        {
            printf("Krok: %d\n", k);

            printf("Odpadaja: ");
            for (i = 0; i < liczba_odpadnietych; i++)
            {
                printf("%d ", odpadaja[i]);
            }

            printf("\nPozostaje: %d\n", osoby[0]);

            return 0;
        }
    }

    printf("brak\n");

    return 0;
}
