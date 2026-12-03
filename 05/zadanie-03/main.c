#include <stdio.h>

int main(void)
{
    int liczba, temp;
    int suma = 0;
    int iloczyn = 1;
    int cyfra;

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);

    temp = liczba;

    if (liczba == 0)
    {
        suma = 0;
        iloczyn = 0;
    }
    else
    {
        while (temp > 0)
        {
            cyfra = temp % 10;
            suma += cyfra;
            iloczyn *= cyfra;
            temp /= 10;
        }
    }

    if (suma == liczba)
        printf("Spelnia warunek I.\n");
    else
        printf("Nie spelnia warunku I.\n");

    if (iloczyn == liczba)
        printf("Spelnia warunek II.\n");
    else
        printf("Nie spelnia warunku II.\n");

    return 0;
}
