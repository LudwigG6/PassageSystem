#include "passagesystem.h"
#include "inmating.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void skriv_ut_kortregister(const Kortregister *registerkort)
{
    size_t i;

    if (registerkort->antal == 0)
    {
        printf("Kortregistret är tomt.\n");
        return;
    }

    for (i = 0; i < registerkort->antal; i++)
    {
        printf("Kortnummer: %s\n", registerkort->kort[i].kortnummer);
        printf("Behörig: %s\n", registerkort->kort[i].behorig ? "Ja" : "Nej");
        printf("Registreringsdatum: %s\n", registerkort->kort[i].registreringsdatum);
    }
}
static void simulera_kortskanning(const Kortregister *registerkort, const char *kortnummer)
{
    size_t i;
    bool kort_hittades = false;

    for (i = 0; i < registerkort->antal; i++)
    {
        if (strcmp(registerkort->kort[i].kortnummer, kortnummer) == 0)
        {
            kort_hittades = true;
            if (registerkort->kort[i].behorig)
            {
                printf("Grön status: kortet är godkänt.\n");
            }
            else
            {
                printf("Röd status: kortet är inte behörigt.\n");
            }
            break;
        }
    }
    if (!kort_hittades)
    {
        printf("Röd status: okänt kort.\n");
    }
}

static void oppna_dorr_pa_distans(void)
{
    clock_t start = clock();

    if (start == (clock_t)-1)
    {
        fprintf(stderr, "Kunde inte mäta väntetiden.\n");
        return;
    }
    printf("Grön status: dörren är öppen.\n");
    while (clock() - start < 3 * CLOCKS_PER_SEC)
    {
        // Väntar i 3 sekunder
    }
    printf("statuslampan är släckt.\n");
}

static void registrera_nytt_kort(Kortregister *registerkort, char *kortnummer, bool behorig)
{
    time_t nu = time(NULL);
    struct tm *lokal_tid;
    char registreringsdatum[MAX_DATUM + 1];

    if (nu == (time_t)-1)
    {
        fprintf(stderr, "kunde inte läsa aktuell tid\n");
        return;
    }

    lokal_tid = localtime(&nu);
    if (lokal_tid == NULL || strftime(registreringsdatum, sizeof registreringsdatum, "%Y-%m-%d", lokal_tid) == 0)
    {
        fprintf(stderr, "kunde inte formatera aktuell tid\n");
        return;
    }
    if (kortregister_lagg_till(registerkort, kortnummer, behorig, registreringsdatum))
    {
        printf("Kortet lades till i registret.\n");
    }
    else
    {
        printf("Kortet kunde inte läggas till i registret.\n");
    }
}

static bool tolka_behorighet(const char *svar, bool *behorig)
{
    if (svar == NULL || behorig == NULL || strlen(svar) != 1)
    {
        return false;
    }
    if (svar[0] == 'j' || svar[0] == 'J')
    {
        *behorig = true;
        return true;
    }
    else if (svar[0] == 'n' || svar[0] == 'N')
    {
        *behorig = false;
        return true;
    }
    return false;
}

static Inmatningsstatus hantera_behorighetsandring(Kortregister *registerkort)
{
    char kortnummer[MAX_KORTNUMMER + 2];
    char svar[8];
    bool ny_behorighet;
    Inmatningsstatus status;

    printf("Kortnummer att ändra behörighet för: ");
    status = inmatning_las_rad(kortnummer, sizeof kortnummer);
    if (status != INMATNING_OK)
    {
        return status;
    }

    printf("Ny behörighet (J/N): ");
    status = inmatning_las_rad(svar, sizeof svar);
    if (status != INMATNING_OK)
    {
        return status;
    }
    if (!tolka_behorighet(svar, &ny_behorighet))
    {
        printf("Svara j eller n.\n");
        return INMATNING_OK;
    }

    if (kortregister_andra_behorighet(registerkort, kortnummer, ny_behorighet))
    {
        printf("Behörigheten ändrades.\n");
    }
    else
    {
        printf("Kortet hittades inte i registret.\n");
    }

    return INMATNING_OK;
}

static Inmatningsstatus hantera_lagg_till_kort(Kortregister *registerkort)
{
    char kortnummer[MAX_KORTNUMMER + 2];
    char svar[8];
    bool behorig;
    Inmatningsstatus status;

    printf("Kortnummer: ");
    status = inmatning_las_rad(kortnummer, sizeof kortnummer);
    if (status != INMATNING_OK)
    {
        return status;
    }

    printf("Ska kortet ha behörighet? (J/N): ");
    status = inmatning_las_rad(svar, sizeof svar);
    if (status != INMATNING_OK)
    {
        return status;
    }

    if (!tolka_behorighet(svar, &behorig))
    {
        printf("Svara j eller n.\n");
        return INMATNING_OK;
    }

    registrera_nytt_kort(registerkort, kortnummer, behorig);
    return INMATNING_OK;
}

int main(void)
{
    Kortregister registerkort;
    Inmatningsstatus inmatningsstatus;
    char val[16];
    char nytt_kortnummer[MAX_KORTNUMMER + 2];

    const char *filnamn = "kortregister.txt";
    kortregister_init(&registerkort);
    if (!kortregister_las(&registerkort, filnamn))
    {
        fprintf(stderr, "Fel: kunde inte läsa kortregister.txt.\n");
        kortregister_frigor(&registerkort);
        return EXIT_FAILURE;
    }

    while (1)
    {
        printf("\nMeny:\n");
        printf("0. Avsluta\n");
        printf("1. Visa kortregister\n");
        printf("2. Lägg till kort\n");
        printf("3. ändra kortbehörighet\n");
        printf("4. simulera kortskanning\n");
        printf("5. Öppna dörren på distans\n");
        printf("val: ");
        inmatningsstatus = inmatning_las_rad(val, sizeof val);
        if (inmatningsstatus == INMATNING_EOF)
        {
            break;
        }
        if (inmatningsstatus == INMATNING_FOR_LANG)
        {
            printf("Inmatningen var för lång. Försök igen.\n");
            continue;
        }
        if (inmatningsstatus == INMATNING_FEL)
        {
            fprintf(stderr, "Fel vid inläsning.\n");
            break;
        }
        if (val[0] == '1' && (val[1] == '\n' || val[1] == '\0'))
        {
            skriv_ut_kortregister(&registerkort);
        }
        else if (val[0] == '2' && (val[1] == '\n' || val[1] == '\0'))
        {
            inmatningsstatus = hantera_lagg_till_kort(&registerkort);

            if (inmatningsstatus == INMATNING_EOF)
            {
                break;
            }
            if (inmatningsstatus == INMATNING_FOR_LANG)
            {
                printf("Inmatningen var för lång. Försök igen.\n");
                continue;
            }
            if (inmatningsstatus == INMATNING_FEL)
            {
                fprintf(stderr, "Fel vid inläsning.\n");
                break;
            }
        }
        else if (val[0] == '3' && (val[1] == '\n' || val[1] == '\0'))
        {
            inmatningsstatus = hantera_behorighetsandring(&registerkort);

            if (inmatningsstatus == INMATNING_EOF)
            {
                break;
            }
            if (inmatningsstatus == INMATNING_FOR_LANG)
            {
                printf("Inmatningen var för lång. Försök igen.\n");
                continue;
            }
            if (inmatningsstatus == INMATNING_FEL)
            {
                fprintf(stderr, "Fel vid inläsning.\n");
                break;
            }
        }
        else if (val[0] == '4' && (val[1] == '\n' || val[1] == '\0'))
        {
            printf("Kortnummer att skanna: ");
            inmatningsstatus = inmatning_las_rad(nytt_kortnummer, sizeof nytt_kortnummer);

            if (inmatningsstatus == INMATNING_EOF)
            {
                break;
            }
            if (inmatningsstatus == INMATNING_FOR_LANG)
            {
                printf("Inmatningen var för lång. Försök igen.\n");
                continue;
            }
            if (inmatningsstatus == INMATNING_FEL)
            {
                fprintf(stderr, "Fel vid inläsning.\n");
                break;
            }

            simulera_kortskanning(&registerkort, nytt_kortnummer);
        }
        else if (val[0] == '5' && (val[1] == '\n' || val[1] == '\0'))
        {
            oppna_dorr_pa_distans();
        }

        else if (val[0] == '0' && (val[1] == '\n' || val[1] == '\0'))
        {
            break;
        }
        else
        {
            printf("Ogiltigt val. Försök igen.\n");
        }
    }
    if (!kortregister_spara(&registerkort, filnamn))
    {
        fprintf(stderr, "Fel: kunde inte spara kortregister.txt.\n");
        kortregister_frigor(&registerkort);
        return EXIT_FAILURE;
    }
    kortregister_frigor(&registerkort);
    return EXIT_SUCCESS;
}
