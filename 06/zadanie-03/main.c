#include <stdio.h>
#include <stdlib.h>

struct Punkt
{
    int x;
    int y;
};

int odleglosc_miejska(struct Punkt p1, struct Punkt p2)
{
    return abs(p1.x - p2.x) + abs(p1.y - p2.y);
}

int main(void)
{
    struct Punkt a;
    struct Punkt b;
    int wynik;

    printf("Podaj wspolrzedne pierwszego punktu (x y od -1000 do 1000): ");
    if(scanf("%d %d", &a.x, &a.y) != 2)
    {
        printf("Blad wejscia!\n");
        return 1;
    }

    if(a.x < -1000 || a.x > 1000 || a.y < -1000 || a.y > 1000)
    {
        printf("Wspolrzedne poza zakresem [-1000, 1000]!\n");
        return 1;
    }

    printf("Podaj wspolrzedne drugiego punktu (x y od -1000 do 1000): ");
    if(scanf("%d %d", &b.x, &b.y) != 2)
    {
        printf("Blad wejscia!\n");
        return 1;
    }

    if(b.x < -1000 || b.x > 1000 || b.y < -1000 || b.y > 1000)
    {
        printf("Wspolrzedne poza zakresem [-1000, 1000]!\n");
        return 1;
    }

    wynik = odleglosc_miejska(a, b);
    printf("Odleglosc miejska: %d\n", wynik);

    return 0;
}
