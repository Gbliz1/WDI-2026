#include <stdio.h>

void wczytaj(int tab[6][6], int w, int k)
{
    int i, j;
    for(i = 0; i < w; i++)
    {
        for(j = 0; j < k; j++)
        {
            printf("Podaj element [%d][%d]: ", i, j);
            scanf("%d", &tab[i][j]);
        }
    }
}

void wyswietl(int tab[6][6], int w, int k)
{
    int i, j;

    for(i = 0; i < w; i++)
    {
        for(j = 0; j < k; j++)
        {
            printf("%4d", tab[i][j]);
        }
        printf("\n");
    }
}

int main(void)
{
    int tab[6][6];
    int w, k;

    printf("Podaj liczbe wierszy (max 6): ");
    scanf("%d", &w);

    printf("Podaj liczbe kolumn (max 6): ");
    scanf("%d", &k);

    if(w > 6 || k > 6)
    {
        printf("Za duzy rozmiar macierzy!\n");
        return 0;
    }

    wczytaj(tab, w, k);

    printf("\nMacierz:\n");
    wyswietl(tab, w, k);

    return 0;
}
