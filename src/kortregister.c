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
    if (registerkort->antal >= registerkort->kapacitet) {
        size_t ny_kapacitet = (registerkort->kapacitet == 0) ? 1 : registerkort->kapacitet * 2;
        Passage *nytt_kort = realloc(registerkort->kort, ny_kapacitet * sizeof(Passage));
        if (nytt_kort == NULL) {
            return 0;
        }
        registerkort->kort = nytt_kort;
        registerkort->kapacitet = ny_kapacitet;
    }

    Passage *nytt_passage = &registerkort->kort[registerkort->antal];
    strncpy(nytt_passage->kortnummer, kortnummer, MAX_KORTNUMMER);
    nytt_passage->behorig = behorig;
    strncpy(nytt_passage->registreringsdatum, registreringsdatum, MAX_DATUM);

    registerkort->antal++;
    return 1;
}
