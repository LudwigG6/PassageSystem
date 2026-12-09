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

int main(void)
{
    Kortregister registerkort;
    Inmatningsstatus inmatningsstatus;
    char val[16];
    char nytt_kortnummer[MAX_KORTNUMMER + 2];
    char behorig_val[8];

    kortregister_init(&registerkort);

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
            bool behorig;

            printf("Kortnummer: ");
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
            printf("ska kortet ha behörighet? (J/N): ");
            inmatningsstatus = inmatning_las_rad(behorig_val, sizeof behorig_val);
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

            if (strlen(behorig_val) != 1 ||
                (behorig_val[0] != 'j' && behorig_val[0] != 'J' &&
                 behorig_val[0] != 'n' && behorig_val[0] != 'N'))
            {
                printf("Svara j eller n.\n");
                continue;
            }
            behorig = (behorig_val[0] == 'j' || behorig_val[0] == 'J');
            time_t nu = time(NULL);
            struct tm *lokal_tid;
            char registreringsdatum[MAX_DATUM + 1];

            if (nu == (time_t)-1)
            {
                fprintf(stderr, "kunde inte läsa aktuell tid\n");
                continue;
            }
            lokal_tid = localtime(&nu);
            if (lokal_tid == NULL || strftime(registreringsdatum, sizeof registreringsdatum, "%Y-%m-%d", lokal_tid) == 0)
            {
                fprintf(stderr, "kunde inte formatera aktuell tid\n");
                continue;
            }
            if (kortregister_lagg_till(&registerkort, nytt_kortnummer, behorig, registreringsdatum))
            {
                printf("Kortet lades till i registret.\n");
            }
            else
            {
                printf("Kortet kunde inte läggas till i registret.\n");
            }
        }
        else if (val[0] == '3' && (val[1] == '\n' || val[1] == '\0'))
        {
            bool ny_behorighet;

            printf("Kortnummer att ändra behörighet för: ");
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
            nytt_kortnummer[strcspn(nytt_kortnummer, "\r\n")] = '\0';
            printf("Ny behörighet (J/N): ");
            inmatningsstatus = inmatning_las_rad(behorig_val, sizeof behorig_val);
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
            behorig_val[strcspn(behorig_val, "\r\n")] = '\0';

            if (strlen(behorig_val) != 1 || (behorig_val[0] != 'j' && behorig_val[0] != 'n' && behorig_val[0] != 'J' && behorig_val[0] != 'N'))
            {
                printf("Svara j eller n.\n");
                continue;
            }
            ny_behorighet = (behorig_val[0] == 'j' || behorig_val[0] == 'J');
            if (kortregister_andra_behorighet(&registerkort, nytt_kortnummer, ny_behorighet))
            {
                printf("Behörigheten ändrades.\n");
            }
            else
            {
                printf("Kortet hittades inte i registret.\n");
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
            clock_t start = clock();

            if (start == (clock_t)-1)
            {
                fprintf(stderr, "Kunde inte mäta väntetiden.\n");
                continue;
            }
            printf("Grön status: dörren är öppen.\n");
            while (clock() - start < 3 * CLOCKS_PER_SEC)
            {
                // Väntar i 3 sekunder
            }
            printf("statuslampan är släckt.\n");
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

    kortregister_frigor(&registerkort);
    return EXIT_SUCCESS;
}
