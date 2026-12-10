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
int pomnoz_macierze(int A[6][6], int wA, int kA,
                    int B[6][6], int wB, int kB,
                    int C[6][6])
{
    int i, j, k;
    int suma;

    if(wA < 1 || kA < 1 || wB < 1 || kB < 1 ||
       wA > 6 || kA > 6 || wB > 6 || kB > 6 ||
       kA != wB)
    {
        return -1;
    }

    for(i = 0; i < wA; i++)
    {
        for(j = 0; j < kB; j++)
        {
            suma = 0;
            for(k = 0; k < kA; k++)
            {
                suma += A[i][k] * B[k][j];
            }
            C[i][j] = suma;
        }
    }

    return 0;
}

int main(void)
{
    int A[6][6];
    int B[6][6];
    int C[6][6];
    int wA, kA, wB, kB;
    int w_tmp, k_tmp;
    int ma_A, ma_B;
    int wybor;

    wA = 0;
    kA = 0;
    wB = 0;
    kB = 0;
    ma_A = 0;
    ma_B = 0;

    do
    {
        printf("\n=== KALKULATOR MACIERZY (max 6x6) ===\n");
        printf("1. Wczytaj macierz A\n");
        printf("2. Wczytaj macierz B\n");
        printf("3. Wyswietl macierz A i B\n");
        printf("4. Pomnoz macierze (A * B)\n");
        printf("5. Pomnoz macierze (B * A)\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");

        if(scanf("%d", &wybor) != 1)
        {
            printf("Blad wejscia!\n");
            return 1;
        }

        switch(wybor)
        {
            case 1:
                printf("Podaj liczbe wierszy A (max 6): ");
                scanf("%d", &w_tmp);
                printf("Podaj liczbe kolumn A (max 6): ");
                scanf("%d", &k_tmp);

                if(w_tmp < 1 || w_tmp > 6 || k_tmp < 1 || k_tmp > 6)
                {
                    printf("Niepoprawny rozmiar macierzy!\n");
                }
                else
                {
                    wA = w_tmp;
                    kA = k_tmp;
                    wczytaj(A, wA, kA);
                    ma_A = 1;
                }
                break;

            case 2:
                printf("Podaj liczbe wierszy B (max 6): ");
                scanf("%d", &w_tmp);
                printf("Podaj liczbe kolumn B (max 6): ");
                scanf("%d", &k_tmp);

                if(w_tmp < 1 || w_tmp > 6 || k_tmp < 1 || k_tmp > 6)
                {
                    printf("Niepoprawny rozmiar macierzy!\n");
                }
                else
                {
                    wB = w_tmp;
                    kB = k_tmp;
                    wczytaj(B, wB, kB);
                    ma_B = 1;
                }
                break;

            case 3:
                if(ma_A)
                {
                    printf("\nMacierz A (%dx%d):\n", wA, kA);
                    wyswietl(A, wA, kA);
                }
                else
                {
                    printf("\nMacierz A nie zostala wczytana.\n");
                }

                if(ma_B)
                {
                    printf("\nMacierz B (%dx%d):\n", wB, kB);
                    wyswietl(B, wB, kB);
                }
                else
                {
                    printf("\nMacierz B nie zostala wczytana.\n");
                }
                break;

            case 4:
                if(!ma_A || !ma_B)
                {
                    printf("Najpierw wczytaj obie macierze!\n");
                }
                else if(pomnoz_macierze(A, wA, kA, B, wB, kB, C) == 0)
                {
                    printf("\nWynik mnozenia A * B (%dx%d):\n", wA, kB);
                    wyswietl(C, wA, kB);
                }
                else
                {
                    printf("Mnozenie A * B niemozliwe (liczba kolumn A != liczba wierszy B)!\n");
                }
                break;

            case 5:
                if(!ma_A || !ma_B)
                {
                    printf("Najpierw wczytaj obie macierze!\n");
                }
                else if(pomnoz_macierze(B, wB, kB, A, wA, kA, C) == 0)
                {
                    printf("\nWynik mnozenia B * A (%dx%d):\n", wB, kA);
                    wyswietl(C, wB, kA);
                }
                else
                {
                    printf("Mnozenie B * A niemozliwe (liczba kolumn B != liczba wierszy A)!\n");
                }
                break;

            case 0:
                printf("Koniec programu.\n");
                break;

            default:
                printf("Niepoprawny wybor!\n");
                break;
        }
    }
    while(wybor != 0);

    return 0;
}
