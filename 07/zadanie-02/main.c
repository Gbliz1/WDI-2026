#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    char kod[5], proba[100];
    char historia[1000][5];
    int x, y, i, j, liczba_prob = 0;
    int uzyte_kod[4], uzyte_proba[4];

    srand(time(NULL));

    for (i = 0; i < 4; i++)
    {
        kod[i] = '0' + rand() % 10;
    }
    kod[4] = '\0';

    printf("=== KOD SEJFU ===\n");
    printf("Odgadnij czterocyfrowy kod!\n");

    while (1)
    {
        printf("\nPodaj kod: ");
        scanf("%99s", proba);

        x = 0;
        y = 0;

        for (i = 0; i < 4; i++)
        {
            uzyte_kod[i] = 0;
            uzyte_proba[i] = 0;
        }
        
        for (i = 0; i < 4; i++)
        {
            if (kod[i] == proba[i])
            {
                x++;
                uzyte_kod[i] = 1;
                uzyte_proba[i] = 1;
            }
        }

        for (i = 0; i < 4; i++)
        {
            if (uzyte_proba[i] == 0)
            {
                for (j = 0; j < 4; j++)
                {
                    if (uzyte_kod[j] == 0 && proba[i] == kod[j])
                    {
                        y++;
                        uzyte_kod[j] = 1;
                        uzyte_proba[i] = 1;
                        break;
                    }
                }
            }
        }

        liczba_prob++;

        printf("%d | %d\n", x, y);

        if (x == 4)
        {
            printf("\nBrawo! Odgadles kod %s!\n", kod);
            printf("Liczba prob: %d\n", liczba_prob);
            break;
        }

        printf("\nPoprzednie proby:\n");

        for (i = 0; i < liczba_prob - 1; i++)
        {
            printf("%s\n", historia[i]);
        }

        if (liczba_prob < 1000)
        {
            for (i = 0; i < 5; i++)
            {
                historia[liczba_prob - 1][i] = proba[i];
            }
        }
    }

    return 0;
}
