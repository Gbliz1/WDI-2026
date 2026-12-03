#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int tab[10][10][10];
    int i,j,k;

    srand((unsigned)time(NULL));

    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            for (k = 0; k < 10; k++)
            {
                tab[i][j][k] = rand()%10;
            }
        }
    }

    for (i = 0; i < 10; i++)
    {
        printf("Warstwa %d:\n", i + 1);

        for (j = 0; j < 10; j++)
        {
            for (k = 0; k < 10; k++)
            {
                printf("| %d ", tab[i][j][k]);
            }
            printf("|\n");
        }

        printf("\n");
    }

    return 0;
}
