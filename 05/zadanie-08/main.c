#include <stdio.h>

int main(void)
{
    int tab[3][3][3][3][3];
    int zbior, zestaw, kostka, warstwa, wiersz;
    int nowa_wartosc;
    int i, j;
    
    for (zbior = 0; zbior < 3; zbior++){
        for (zestaw = 0; zestaw < 3; zestaw++){
            for (kostka = 0; kostka < 3; kostka++){
                for (warstwa = 0; warstwa < 3; warstwa++){
                    for (wiersz = 0; wiersz < 3; wiersz++){
                        tab[zbior][zestaw][kostka][warstwa][wiersz] = 0;
                    }
                }
            }
        }
    }
    printf("Podaj indeksy (0-2):\n");
    printf("Zbior: ");
    scanf("%d", &zbior);

    printf("Zestaw: ");
    scanf("%d", &zestaw);

    printf("Kostka: ");
    scanf("%d", &kostka);

    printf("Warstwa: ");
    scanf("%d", &warstwa);

    printf("Wiersz: ");
    scanf("%d", &wiersz);

    printf("Nowa wartosc: ");
    scanf("%d", &nowa_wartosc);

    tab[zbior][zestaw][kostka][warstwa][wiersz] = nowa_wartosc;
    
    printf("\nWybrana warstwa:\n");
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf("%4d",
                   tab[zbior][zestaw][kostka][i][j]);
        }
        printf("\n");
    }

    return 0;
}
