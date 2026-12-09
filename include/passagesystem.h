#ifndef PASSAGESYSTEM_H
#define PASSAGESYSTEM_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_KORTNUMMER 20
#define MAX_DATUM 10

typedef struct {
    char kortnummer[MAX_KORTNUMMER + 1];
    bool behorig;
    char registreringsdatum[MAX_DATUM + 1];
} Passage;

typedef struct {
    Passage *kort;
    size_t antal;
    size_t kapacitet;
} Kortregister;

void kortregister_init(Kortregister *registerkort);
int kortregister_lagg_till(Kortregister *registerkort, const char *kortnummer, bool behorig, const char *registreringsdatum);
int kortregister_andra_behorighet(Kortregister *registerkort, const char *kortnummer, bool ny_behorighet);
void kortregister_frigor(Kortregister *registerkort);
int kortregister_spara(const Kortregister *registerkort, const char *filnamn);
int kortregister_las(Kortregister *registerkort, const char *filnamn);

#endif