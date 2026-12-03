#include <stdio.h>
#include <ctype.h>

int main(void)
{
    char wyraz[21];
    int i;
    int liczba_samoglosek = 0;

    printf("Podaj jedno slowo: ");
    scanf("%20s", wyraz);

    for (i = 0; wyraz[i] != '\0'; i++)
    {
        char znak;

        znak = tolower(wyraz[i]);

        if (znak == 'a' || znak == 'e' || znak == 'i' || znak == 'o' || znak == 'u' || znak == 'y')
        {
            liczba_samoglosek++;
        }
    }

    printf("Liczba samoglosek: %d\n", liczba_samoglosek);

    return 0;
}
