#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PILKARZY 20
#define MAX_DRUZYN 4
#define MAX_W_DRUZYNIE 5
#define MAX_MECZOW 6
#define MAX_NAPIS 30

enum Kategoria
{
    BRAK_KAT = 0,
    TRAMPKARZ,
    JUNIOR,
    SENIOR
};

enum StanMeczu
{
    ZAPLANOWANY = 0,
    ROZEGRANY,
    ODWOLANY
};

enum Rezultat
{
    BRAK_REZULTATU = 0,
    WYGRANA,
    PRZEGRANA,
    REMIS
};

struct WynikMeczu
{
    int gole1;
    int gole2;
    enum Rezultat rezultat1;
};

union SzczegolyMeczu
{
    struct WynikMeczu wynik;
    char powod[MAX_NAPIS];
};

struct Pilkarz
{
    int aktywny;
    char imie[MAX_NAPIS];
    char nazwisko[MAX_NAPIS];
    int wiek;
    enum Kategoria kategoria;
    int id_druzyny;
};

struct Druzyna
{
    int aktywna;
    char nazwa[MAX_NAPIS];
    enum Kategoria kategoria;
    int pilkarze[MAX_W_DRUZYNIE];
    int liczba_pilkarzy;
};

struct Mecz
{
    int aktywny;
    int druzyna1;
    int druzyna2;
    enum StanMeczu stan;
    union SzczegolyMeczu dane;
};

struct Liga
{
    int aktywna;
    enum Kategoria kategoria;
    int druzyny[MAX_DRUZYN];
    int liczba_druzyn;
    struct Mecz mecze[MAX_MECZOW];
    int liczba_meczow;
};

const char *nazwa_kategorii(enum Kategoria kat)
{
    switch(kat)
    {
        case TRAMPKARZ: return "TRAMPKARZ";
        case JUNIOR:    return "JUNIOR";
        case SENIOR:    return "SENIOR";
        default:        return "BRAK";
    }
}

const char *nazwa_stanu(enum StanMeczu stan)
{
    switch(stan)
    {
        case ZAPLANOWANY: return "ZAPLANOWANY";
        case ROZEGRANY:   return "ROZEGRANY";
        case ODWOLANY:    return "ODWOLANY";
        default:          return "NIEZNANY";
    }
}

const char *nazwa_rezultatu(enum Rezultat rez)
{
    switch(rez)
    {
        case WYGRANA:   return "WYGRANA";
        case PRZEGRANA: return "PRZEGRANA";
        case REMIS:     return "REMIS";
        default:        return "BRAK";
    }
}

enum Kategoria ustal_kategorie(int wiek)
{
    if(wiek >= 10 && wiek <= 14)
    {
        return TRAMPKARZ;
    }
    if(wiek >= 15 && wiek <= 18)
    {
        return JUNIOR;
    }
    if(wiek >= 19)
    {
        return SENIOR;
    }
    return BRAK_KAT;
}

void wyczysc_bufor(void)
{
    int c;
    while((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void wczytaj_napis(const char *komunikat, char *bufor, int rozmiar)
{
    int len;
    printf("%s", komunikat);
    if(fgets(bufor, rozmiar, stdin) != NULL)
    {
        len = (int)strlen(bufor);
        if(len > 0 && bufor[len - 1] == '\n')
        {
            bufor[len - 1] = '\0';
        }
        else
        {
            wyczysc_bufor();
        }
    }
}

void wypisz_pilkarza(int idx, const struct Pilkarz *p)
{
    printf("[%d] %s %s, wiek: %d, kat: %s, druzyna: ",
           idx, p->imie, p->nazwisko, p->wiek, nazwa_kategorii(p->kategoria));
    if(p->id_druzyny == -1)
    {
        printf("brak\n");
    }
    else
    {
        printf("nr %d\n", p->id_druzyny);
    }
}

void wypisz_druzyne(int idx, const struct Druzyna *d, const struct Pilkarz pilkarze[])
{
    int i;
    printf("[%d] %s (kat: %s, pilkarzy: %d/%d)\n",
           idx, d->nazwa, nazwa_kategorii(d->kategoria), d->liczba_pilkarzy, MAX_W_DRUZYNIE);
    for(i = 0; i < d->liczba_pilkarzy; i++)
    {
        int pid = d->pilkarze[i];
        printf("    - (%d) %s %s (%d lat)\n",
               pid, pilkarze[pid].imie, pilkarze[pid].nazwisko, pilkarze[pid].wiek);
    }
}

void wypisz_mecz(int nr, const struct Mecz *m, const struct Druzyna druzyny[])
{
    printf("Mecz %d: %s vs %s | Stan: %s",
           nr,
           druzyny[m->druzyna1].nazwa,
           druzyny[m->druzyna2].nazwa,
           nazwa_stanu(m->stan));

    if(m->stan == ROZEGRANY)
    {
        printf(" | Wynik: %d:%d (druzyna 1: %s)",
               m->dane.wynik.gole1,
               m->dane.wynik.gole2,
               nazwa_rezultatu(m->dane.wynik.rezultat1));
    }
    else if(m->stan == ODWOLANY)
    {
        printf(" | Powod: %s", m->dane.powod);
    }
    printf("\n");
}

void test_przykladow(void)
{
    struct Pilkarz p;
    struct Druzyna d;
    struct Mecz m1;
    struct Mecz m2;

    printf("--- Test struktur (4.1 i 4.2) ---\n");

    p.aktywny = 1;
    strcpy(p.imie, "Jan");
    strcpy(p.nazwisko, "Kowalski");
    p.wiek = 16;
    p.kategoria = ustal_kategorie(p.wiek);
    p.id_druzyny = 0;

    d.aktywna = 1;
    strcpy(d.nazwa, "Orly");
    d.kategoria = p.kategoria;
    d.liczba_pilkarzy = 1;
    d.pilkarze[0] = 0;

    wypisz_pilkarza(0, &p);
    wypisz_druzyne(0, &d, &p);

    m1.aktywny = 1;
    m1.druzyna1 = 0;
    m1.druzyna2 = 1;
    m1.stan = ROZEGRANY;
    m1.dane.wynik.gole1 = 3;
    m1.dane.wynik.gole2 = 1;
    m1.dane.wynik.rezultat1 = WYGRANA;

    m2.aktywny = 1;
    m2.druzyna1 = 0;
    m2.druzyna2 = 2;
    m2.stan = ODWOLANY;
    strcpy(m2.dane.powod, "Ulewa");

    printf("Mecz rozegrany: %d:%d (%s)\n",
           m1.dane.wynik.gole1, m1.dane.wynik.gole2, nazwa_rezultatu(m1.dane.wynik.rezultat1));
    printf("Mecz odwolany: %s\n\n", m2.dane.powod);
}

int policz_pilkarzy(const struct Pilkarz pilkarze[])
{
    int i, ile = 0;
    for(i = 0; i < MAX_PILKARZY; i++)
    {
        if(pilkarze[i].aktywny)
        {
            ile++;
        }
    }
    return ile;
}

int policz_druzyny(const struct Druzyna druzyny[])
{
    int i, ile = 0;
    for(i = 0; i < MAX_DRUZYN; i++)
    {
        if(druzyny[i].aktywna)
        {
            ile++;
        }
    }
    return ile;
}

void dodaj_pilkarza(struct Pilkarz pilkarze[])
{
    int i, wiek;
    enum Kategoria kat;

    if(policz_pilkarzy(pilkarze) >= MAX_PILKARZY)
    {
        printf("Osiagnieto limit %d pilkarzy!\n", MAX_PILKARZY);
        return;
    }

    printf("Podaj wiek (min 10): ");
    if(scanf("%d", &wiek) != 1)
    {
        wyczysc_bufor();
        printf("Bledny wiek!\n");
        return;
    }
    wyczysc_bufor();

    kat = ustal_kategorie(wiek);
    if(kat == BRAK_KAT)
    {
        printf("Wiek musi wynosic co najmniej 10 lat!\n");
        return;
    }

    for(i = 0; i < MAX_PILKARZY; i++)
    {
        if(!pilkarze[i].aktywny)
        {
            pilkarze[i].aktywny = 1;
            wczytaj_napis("Podaj imie: ", pilkarze[i].imie, MAX_NAPIS);
            wczytaj_napis("Podaj nazwisko: ", pilkarze[i].nazwisko, MAX_NAPIS);
            pilkarze[i].wiek = wiek;
            pilkarze[i].kategoria = kat;
            pilkarze[i].id_druzyny = -1;
            printf("Dodano pilkarza pod indeksem %d (%s).\n", i, nazwa_kategorii(kat));
            return;
        }
    }
}

void edytuj_pilkarza(struct Pilkarz pilkarze[], const struct Druzyna druzyny[])
{
    int idx, wiek;
    enum Kategoria nowa_kat;

    printf("Podaj indeks pilkarza do edycji: ");
    if(scanf("%d", &idx) != 1 || idx < 0 || idx >= MAX_PILKARZY || !pilkarze[idx].aktywny)
    {
        wyczysc_bufor();
        printf("Niepoprawny pilkarz!\n");
        return;
    }

    printf("Podaj nowy wiek (min 10): ");
    if(scanf("%d", &wiek) != 1)
    {
        wyczysc_bufor();
        printf("Bledny wiek!\n");
        return;
    }
    wyczysc_bufor();

    nowa_kat = ustal_kategorie(wiek);
    if(nowa_kat == BRAK_KAT)
    {
        printf("Wiek musi wynosic co najmniej 10 lat!\n");
        return;
    }

    if(pilkarze[idx].id_druzyny != -1 && druzyny[pilkarze[idx].id_druzyny].kategoria != nowa_kat)
    {
        printf("Zmiana wieku zmienilaby kategorie pilkarza na niezgodna z jego druzyna! Najpierw wypisz go z druzyny.\n");
        return;
    }

    wczytaj_napis("Podaj nowe imie: ", pilkarze[idx].imie, MAX_NAPIS);
    wczytaj_napis("Podaj nowe nazwisko: ", pilkarze[idx].nazwisko, MAX_NAPIS);
    pilkarze[idx].wiek = wiek;
    pilkarze[idx].kategoria = nowa_kat;
    printf("Zaktualizowano dane pilkarza.\n");
}

void usun_pilkarza(struct Pilkarz pilkarze[])
{
    int idx;
    printf("Podaj indeks pilkarza do usuniecia: ");
    if(scanf("%d", &idx) != 1 || idx < 0 || idx >= MAX_PILKARZY || !pilkarze[idx].aktywny)
    {
        wyczysc_bufor();
        printf("Niepoprawny pilkarz!\n");
        return;
    }
    wyczysc_bufor();

    if(pilkarze[idx].id_druzyny != -1)
    {
        printf("Pilkarz nalezy do druzyny %d! Najpierw usun go z tej druzyny.\n", pilkarze[idx].id_druzyny);
        return;
    }

    pilkarze[idx].aktywny = 0;
    printf("Usunieto pilkarza.\n");
}

void dodaj_druzyne(struct Druzyna druzyny[])
{
    int i, kat_nr;

    if(policz_druzyny(druzyny) >= MAX_DRUZYN)
    {
        printf("Osiagnieto limit %d druzyn!\n", MAX_DRUZYN);
        return;
    }

    printf("Wybierz kategorie (1 - TRAMPKARZ, 2 - JUNIOR, 3 - SENIOR): ");
    if(scanf("%d", &kat_nr) != 1 || kat_nr < 1 || kat_nr > 3)
    {
        wyczysc_bufor();
        printf("Niepoprawna kategoria!\n");
        return;
    }
    wyczysc_bufor();

    for(i = 0; i < MAX_DRUZYN; i++)
    {
        if(!druzyny[i].aktywna)
        {
            druzyny[i].aktywna = 1;
            wczytaj_napis("Podaj nazwe druzyny: ", druzyny[i].nazwa, MAX_NAPIS);
            druzyny[i].kategoria = (enum Kategoria)kat_nr;
            druzyny[i].liczba_pilkarzy = 0;
            printf("Utworzono druzyne pod indeksem %d.\n", i);
            return;
        }
    }
}

void dopisz_pilkarza_do_druzyny(struct Druzyna druzyny[], struct Pilkarz pilkarze[])
{
    int did, pid;

    printf("Podaj indeks druzyny: ");
    if(scanf("%d", &did) != 1 || did < 0 || did >= MAX_DRUZYN || !druzyny[did].aktywna)
    {
        wyczysc_bufor();
        printf("Niepoprawna druzyna!\n");
        return;
    }

    if(druzyny[did].liczba_pilkarzy >= MAX_W_DRUZYNIE)
    {
        wyczysc_bufor();
        printf("W tej druzynie jest juz maksymalnie %d pilkarzy!\n", MAX_W_DRUZYNIE);
        return;
    }

    printf("Podaj indeks pilkarza: ");
    if(scanf("%d", &pid) != 1 || pid < 0 || pid >= MAX_PILKARZY || !pilkarze[pid].aktywny)
    {
        wyczysc_bufor();
        printf("Niepoprawny pilkarz!\n");
        return;
    }
    wyczysc_bufor();

    if(pilkarze[pid].id_druzyny != -1)
    {
        printf("Ten pilkarz nalezy juz do druzyny %d!\n", pilkarze[pid].id_druzyny);
        return;
    }

    if(pilkarze[pid].kategoria != druzyny[did].kategoria)
    {
        printf("Niezgodnosc kategorii! Pilkarz: %s, druzyna: %s.\n",
               nazwa_kategorii(pilkarze[pid].kategoria),
               nazwa_kategorii(druzyny[did].kategoria));
        return;
    }

    druzyny[did].pilkarze[druzyny[did].liczba_pilkarzy] = pid;
    druzyny[did].liczba_pilkarzy++;
    pilkarze[pid].id_druzyny = did;
    printf("Przypisano pilkarza do druzyny.\n");
}

void usun_pilkarza_z_druzyny(struct Druzyna druzyny[], struct Pilkarz pilkarze[])
{
    int did, pid, i, pos;

    printf("Podaj indeks druzyny: ");
    if(scanf("%d", &did) != 1 || did < 0 || did >= MAX_DRUZYN || !druzyny[did].aktywna)
    {
        wyczysc_bufor();
        printf("Niepoprawna druzyna!\n");
        return;
    }

    printf("Podaj indeks pilkarza: ");
    if(scanf("%d", &pid) != 1 || pid < 0 || pid >= MAX_PILKARZY || !pilkarze[pid].aktywny)
    {
        wyczysc_bufor();
        printf("Niepoprawny pilkarz!\n");
        return;
    }
    wyczysc_bufor();

    pos = -1;
    for(i = 0; i < druzyny[did].liczba_pilkarzy; i++)
    {
        if(druzyny[did].pilkarze[i] == pid)
        {
            pos = i;
            break;
        }
    }

    if(pos == -1)
    {
        printf("Tego pilkarza nie ma w tej druzynie.\n");
        return;
    }

    for(i = pos; i < druzyny[did].liczba_pilkarzy - 1; i++)
    {
        druzyny[did].pilkarze[i] = druzyny[did].pilkarze[i + 1];
    }
    druzyny[did].liczba_pilkarzy--;
    pilkarze[pid].id_druzyny = -1;
    printf("Usunieto pilkarza z druzyny.\n");
}

void utworz_lige(struct Liga *liga, const struct Druzyna druzyny[])
{
    int kat_nr, i, j, k;
    enum Kategoria kat;
    struct Mecz pom;

    printf("Wybierz kategorie ligi (1 - TRAMPKARZ, 2 - JUNIOR, 3 - SENIOR): ");
    if(scanf("%d", &kat_nr) != 1 || kat_nr < 1 || kat_nr > 3)
    {
        wyczysc_bufor();
        printf("Niepoprawna kategoria!\n");
        return;
    }
    wyczysc_bufor();

    kat = (enum Kategoria)kat_nr;
    liga->aktywna = 1;
    liga->kategoria = kat;
    liga->liczba_druzyn = 0;
    liga->liczba_meczow = 0;

    for(i = 0; i < MAX_DRUZYN; i++)
    {
        if(druzyny[i].aktywna && druzyny[i].kategoria == kat)
        {
            liga->druzyny[liga->liczba_druzyn] = i;
            liga->liczba_druzyn++;
        }
    }

    if(liga->liczba_druzyn < 2)
    {
        printf("Za malo druzyn w kategorii %s (minimum 2).\n", nazwa_kategorii(kat));
        liga->aktywna = 0;
        return;
    }

    for(i = 0; i < liga->liczba_druzyn; i++)
    {
        for(j = i + 1; j < liga->liczba_druzyn; j++)
        {
            if(liga->liczba_meczow < MAX_MECZOW)
            {
                liga->mecze[liga->liczba_meczow].aktywny = 1;
                liga->mecze[liga->liczba_meczow].druzyna1 = liga->druzyny[i];
                liga->mecze[liga->liczba_meczow].druzyna2 = liga->druzyny[j];
                liga->mecze[liga->liczba_meczow].stan = ZAPLANOWANY;
                liga->liczba_meczow++;
            }
        }
    }

    for(i = liga->liczba_meczow - 1; i > 0; i--)
    {
        k = rand() % (i + 1);
        pom = liga->mecze[i];
        liga->mecze[i] = liga->mecze[k];
        liga->mecze[k] = pom;
    }

    printf("Utworzono lige %s: druzyn %d, wygenerowano meczow %d.\n",
           nazwa_kategorii(kat), liga->liczba_druzyn, liga->liczba_meczow);
}

void rozstrzygnij_lub_odwolaj_mecz(struct Liga *liga, const struct Druzyna druzyny[])
{
    int idx, akcja, g1, g2, i;

    if(!liga->aktywna || liga->liczba_meczow == 0)
    {
        printf("Najpierw utworz lige i wygeneruj mecze!\n");
        return;
    }

    for(i = 0; i < liga->liczba_meczow; i++)
    {
        wypisz_mecz(i, &liga->mecze[i], druzyny);
    }

    printf("Podaj numer meczu (0..%d): ", liga->liczba_meczow - 1);
    if(scanf("%d", &idx) != 1 || idx < 0 || idx >= liga->liczba_meczow)
    {
        wyczysc_bufor();
        printf("Niepoprawny numer meczu!\n");
        return;
    }

    if(liga->mecze[idx].stan != ZAPLANOWANY)
    {
        wyczysc_bufor();
        printf("Ten mecz ma juz ustalony stan koncowy (%s)!\n", nazwa_stanu(liga->mecze[idx].stan));
        return;
    }

    printf("1 - wpisz wynik (ROZEGRANY), 2 - odwolaj mecz (ODWOLANY): ");
    if(scanf("%d", &akcja) != 1 || (akcja != 1 && akcja != 2))
    {
        wyczysc_bufor();
        printf("Niepoprawny wybor!\n");
        return;
    }
    wyczysc_bufor();

    if(akcja == 1)
    {
        printf("Podaj gole gospodarzy i gosci: ");
        if(scanf("%d %d", &g1, &g2) != 2 || g1 < 0 || g2 < 0)
        {
            wyczysc_bufor();
            printf("Niepoprawny wynik!\n");
            return;
        }
        wyczysc_bufor();

        liga->mecze[idx].stan = ROZEGRANY;
        liga->mecze[idx].dane.wynik.gole1 = g1;
        liga->mecze[idx].dane.wynik.gole2 = g2;
        if(g1 > g2)
        {
            liga->mecze[idx].dane.wynik.rezultat1 = WYGRANA;
        }
        else if(g1 < g2)
        {
            liga->mecze[idx].dane.wynik.rezultat1 = PRZEGRANA;
        }
        else
        {
            liga->mecze[idx].dane.wynik.rezultat1 = REMIS;
        }
        printf("Zapisano wynik meczu.\n");
    }
    else
    {
        liga->mecze[idx].stan = ODWOLANY;
        wczytaj_napis("Podaj powod odwolania: ", liga->mecze[idx].dane.powod, MAX_NAPIS);
        printf("Odwolano mecz.\n");
    }
}

void wypisz_terminarz(const struct Liga *liga, const struct Druzyna druzyny[])
{
    int i;
    if(!liga->aktywna)
    {
        printf("Liga nie jest jeszcze utworzona.\n");
        return;
    }

    printf("\n=== TERMINARZ I WYNIKI (Liga: %s) ===\n", nazwa_kategorii(liga->kategoria));
    for(i = 0; i < liga->liczba_meczow; i++)
    {
        wypisz_mecz(i, &liga->mecze[i], druzyny);
    }
}

int main(void)
{
    struct Pilkarz pilkarze[MAX_PILKARZY];
    struct Druzyna druzyny[MAX_DRUZYN];
    struct Liga liga;
    int i, wybor;

    srand((unsigned int)time(NULL));

    for(i = 0; i < MAX_PILKARZY; i++)
    {
        pilkarze[i].aktywny = 0;
        pilkarze[i].id_druzyny = -1;
    }
    for(i = 0; i < MAX_DRUZYN; i++)
    {
        druzyny[i].aktywna = 0;
        druzyny[i].liczba_pilkarzy = 0;
    }
    liga.aktywna = 0;
    liga.liczba_druzyn = 0;
    liga.liczba_meczow = 0;

    test_przykladow();

    do
    {
        printf("\n=== EWIDENCJA LIGI PILKARSKIEJ ===\n");
        printf("1. Dodaj pilkarza\n");
        printf("2. Edytuj pilkarza\n");
        printf("3. Usun pilkarza\n");
        printf("4. Pokaz pilkarzy\n");
        printf("5. Dodaj druzyne\n");
        printf("6. Dopisz pilkarza do druzyny\n");
        printf("7. Usun pilkarza z druzyny\n");
        printf("8. Pokaz druzyny\n");
        printf("9. Utworz lige i wylosuj mecze\n");
        printf("10. Rozstrzygnij lub odwolaj mecz\n");
        printf("11. Pokaz terminarz i wyniki\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");

        if(scanf("%d", &wybor) != 1)
        {
            wyczysc_bufor();
            printf("Blad wejscia!\n");
            continue;
        }
        wyczysc_bufor();

        switch(wybor)
        {
            case 1:  dodaj_pilkarza(pilkarze); break;
            case 2:  edytuj_pilkarza(pilkarze, druzyny); break;
            case 3:  usun_pilkarza(pilkarze); break;
            case 4:
                for(i = 0; i < MAX_PILKARZY; i++)
                {
                    if(pilkarze[i].aktywny)
                    {
                        wypisz_pilkarza(i, &pilkarze[i]);
                    }
                }
                break;
            case 5:  dodaj_druzyne(druzyny); break;
            case 6:  dopisz_pilkarza_do_druzyny(druzyny, pilkarze); break;
            case 7:  usun_pilkarza_z_druzyny(druzyny, pilkarze); break;
            case 8:
                for(i = 0; i < MAX_DRUZYN; i++)
                {
                    if(druzyny[i].aktywna)
                    {
                        wypisz_druzyne(i, &druzyny[i], pilkarze);
                    }
                }
                break;
            case 9:  utworz_lige(&liga, druzyny); break;
            case 10: rozstrzygnij_lub_odwolaj_mecz(&liga, druzyny); break;
            case 11: wypisz_terminarz(&liga, druzyny); break;
            case 0:  printf("Koniec programu.\n"); break;
            default: printf("Niepoprawny wybor!\n"); break;
        }
    }
    while(wybor != 0);

    return 0;
}
