#include <stdio.h>

int main(void)
{
    int n, liczby[12], indeksy[12];
    int i, j, suma = 0, suma_grupy;
    int polowa, znaleziono = 0;

    scanf("%d", &n);

    if (n < 2 || n > 12 || n % 2 != 0)
    {
        printf("brak\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        scanf("%d", &liczby[i]);

        if (liczby[i] < 1 || liczby[i] > 30)
        {
            printf("brak\n");
            return 0;
        }

        suma += liczby[i];
    }

    if (suma % 2 != 0)
    {
        printf("brak\n");
        return 0;
    }

    polowa = n / 2;

    for (i = 0; i < polowa; i++)
    {
        indeksy[i] = i;
    }

    while (1)
    {
        suma_grupy = 0;

        for (i = 0; i < polowa; i++)
        {
            suma_grupy += liczby[indeksy[i]];
        }

        if (suma_grupy == suma / 2)
        {
            znaleziono = 1;
            break;
        }

        i = polowa - 1;

        while (i > 0 && indeksy[i] == n - polowa + i)
        {
            i--;
        }

        if (i == 0)
        {
            break;
        }

        indeksy[i]++;

        for (j = i + 1; j < polowa; j++)
        {
            indeksy[j] = indeksy[j - 1] + 1;
        }
    }

    if (znaleziono)
    {
        for (i = 0; i < polowa; i++)
        {
            printf("%d", indeksy[i] + 1);

            if (i < polowa - 1)
            {
                printf(" ");
            }
        }

        printf("\n");
    }
    else
    {
        printf("brak\n");
    }

    return 0;
}
