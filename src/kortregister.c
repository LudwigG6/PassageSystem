#include "passagesystem.h"
#include <stdlib.h>
#include <string.h>

void kortregister_init(Kortregister *registerkort){
    registerkort->kort = NULL;
    registerkort->antal = 0;
    registerkort->kapacitet = 0;
}
void kortregister_frigor(Kortregister *registerkort){
    free(registerkort->kort);
    registerkort->kort = NULL;
    registerkort->antal = 0;
    registerkort->kapacitet = 0;
}
int kortregister_lagg_till(Kortregister *registerkort, const char *kortnummer, bool behorig, const char *registreringsdatum){
    size_t kortnummer_langd;
    size_t datum_langd;

    if (registerkort == NULL || kortnummer == NULL || registreringsdatum == NULL) {
        return 0;
    }

    kortnummer_langd = strlen(kortnummer);
    datum_langd = strlen(registreringsdatum);
    if (kortnummer_langd == 0 || kortnummer_langd > MAX_KORTNUMMER ||
        datum_langd == 0 || datum_langd > MAX_DATUM) {
        return 0;
    }

    for (size_t i = 0; i < registerkort->antal; i++) {
        if (strcmp(registerkort->kort[i].kortnummer, kortnummer) == 0) {
            return 0;
        }
    }

    if (registerkort->antal >= registerkort->kapacitet) {
        size_t ny_kapacitet = (registerkort->kapacitet == 0) ? 1 : registerkort->kapacitet * 2;
        Passage *nytt_kort;

        if (registerkort->kapacitet == 0) {
            nytt_kort = malloc(ny_kapacitet * sizeof(*nytt_kort));
        } else {
            nytt_kort = realloc(registerkort->kort, ny_kapacitet * sizeof(*nytt_kort));
        }

        if (nytt_kort == NULL) {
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
int kortregister_andra_behorighet(Kortregister *registerkort, const char *kortnummer, bool ny_behorighet){
    size_t i;
    if (registerkort == NULL || kortnummer == NULL) {
        return 0;
    }
    for (i=0; i < registerkort->antal; i++) {
        if (strcmp(registerkort->kort[i].kortnummer, kortnummer) == 0) {
            registerkort->kort[i].behorig = ny_behorighet;
            return 1;
        }
    }
    return 0;
}
