#include "passagesystem.h"
#include <stdio.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

void kortregister_init(Kortregister *registerkort)
{
    registerkort->kort = NULL;
    registerkort->antal = 0;
    registerkort->kapacitet = 0;
}
void kortregister_frigor(Kortregister *registerkort)
{
    free(registerkort->kort);
    registerkort->kort = NULL;
    registerkort->antal = 0;
    registerkort->kapacitet = 0;
}
int kortregister_lagg_till(Kortregister *registerkort, const char *kortnummer, bool behorig, const char *registreringsdatum)
{
    size_t kortnummer_langd;
    size_t datum_langd;

    if (registerkort == NULL || kortnummer == NULL || registreringsdatum == NULL)
    {
        return 0;
    }

    kortnummer_langd = strlen(kortnummer);
    datum_langd = strlen(registreringsdatum);
    if (kortnummer_langd == 0 || kortnummer_langd > MAX_KORTNUMMER ||
        datum_langd == 0 || datum_langd > MAX_DATUM)
    {
        return 0;
    }

    for (size_t i = 0; i < registerkort->antal; i++)
    {
        if (strcmp(registerkort->kort[i].kortnummer, kortnummer) == 0)
        {
            return 0;
        }
    }

    if (registerkort->antal >= registerkort->kapacitet)
    {
        size_t ny_kapacitet = (registerkort->kapacitet == 0) ? 1 : registerkort->kapacitet * 2;
        Passage *nytt_kort;

        if (registerkort->kapacitet == 0)
        {
            nytt_kort = malloc(ny_kapacitet * sizeof(*nytt_kort));
        }
        else
        {
            nytt_kort = realloc(registerkort->kort, ny_kapacitet * sizeof(*nytt_kort));
        }

        if (nytt_kort == NULL)
        {
            return 0;
        }
        registerkort->kort = nytt_kort;
        registerkort->kapacitet = ny_kapacitet;
    }

    Passage *nytt_passage = &registerkort->kort[registerkort->antal];
    memcpy(nytt_passage->kortnummer, kortnummer, kortnummer_langd + 1);
    nytt_passage->behorig = behorig;
    memcpy(nytt_passage->registreringsdatum, registreringsdatum, datum_langd + 1);

    registerkort->antal++;
    return 1;
}
int kortregister_andra_behorighet(Kortregister *registerkort, const char *kortnummer, bool ny_behorighet)
{
    size_t i;
    if (registerkort == NULL || kortnummer == NULL)
    {
        return 0;
    }
    for (i = 0; i < registerkort->antal; i++)
    {
        if (strcmp(registerkort->kort[i].kortnummer, kortnummer) == 0)
        {
            registerkort->kort[i].behorig = ny_behorighet;
            return 1;
        }
    }
    return 0;
}
int kortregister_spara(const Kortregister *registerkort, const char *filnamn)
{
    FILE *fil;
    size_t i;

    if (registerkort == NULL || filnamn == NULL)
    {
        return 0;
    }

    fil = fopen(filnamn, "w");
    if (fil == NULL)
    {
        return 0;
    }

    for (i = 0; i < registerkort->antal; i++)
    {
        if (fprintf(fil, "%s\n%d\n%s\n",
                    registerkort->kort[i].kortnummer,
                    registerkort->kort[i].behorig ? 1 : 0,
                    registerkort->kort[i].registreringsdatum) < 0)
        {
            fclose(fil);
            return 0;
        }
    }

    if (fclose(fil) != 0)
    {
        return 0;
    }
    return 1;
}

static int las_filrad(FILE *fil, char *buffer, size_t storlek)
{
    size_t langd;
    int tecken;

    if (buffer == NULL || storlek < 2 || storlek > INT_MAX)
    {
        return -1;
    }

    if (fgets(buffer, (int)storlek, fil) == NULL)
    {
        return ferror(fil) ? -1 : 0;
    }
    if (ferror(fil))
    {
        return -1;
    }

    langd = strlen(buffer);
    if (langd > 0 && buffer[langd - 1] == '\n')
    {
        buffer[--langd] = '\0';
        if (langd > 0 && buffer[langd - 1] == '\r')
        {
            buffer[--langd] = '\0';
        }
        return 1;
    }

    if (feof(fil))
    {
        if (langd > 0 && buffer[langd - 1] == '\r')
        {
            buffer[--langd] = '\0';
        }
        return 1;
    }

    while ((tecken = fgetc(fil)) != '\n' && tecken != EOF)
    {
    }
    return -1;
}

int kortregister_las(Kortregister *registerkort, const char *filnamn)
{
    FILE *fil;
    char kortnummer[MAX_KORTNUMMER + 2];
    char behorig_rad[4];
    char datum[MAX_DATUM + 2];
    int status;
    bool behorig;
    size_t i;

    if (registerkort == NULL || filnamn == NULL)
    {
        return 0;
    }

    fil = fopen(filnamn, "r");
    if (fil == NULL)
    {
        return errno == ENOENT;
    }

    while ((status = las_filrad(fil, kortnummer, sizeof kortnummer)) == 1)
    {
        if (las_filrad(fil, behorig_rad, sizeof behorig_rad) != 1 ||
            las_filrad(fil, datum, sizeof datum) != 1)
        {
            fclose(fil);
            return 0;
        }

        if (strcmp(behorig_rad, "0") == 0)
        {
            behorig = false;
        }
        else if (strcmp(behorig_rad, "1") == 0)
        {
            behorig = true;
        }
        else
        {
            fclose(fil);
            return 0;
        }

        if (strlen(datum) != MAX_DATUM)
        {
            fclose(fil);
            return 0;
        }

        for (i = 0; i < MAX_DATUM; i++)
        {
            if (i == 4 || i == 7)
            {
                if (datum[i] != '-')
                {
                    fclose(fil);
                    return 0;
                }
            }
            else if (datum[i] < '0' || datum[i] > '9')
            {
                fclose(fil);
                return 0;
            }
        }

        if (!kortregister_lagg_till(registerkort, kortnummer, behorig, datum))
        {
            fclose(fil);
            return 0;
        }
    }

    if (status < 0)
    {
        fclose(fil);
        return 0;
    }

    return fclose(fil) == 0;
}
