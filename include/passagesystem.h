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
int kortregister_lagg_till(Kortregister *registerkort,
                           const char *kortnummer,
                           bool behorig,
                           const char *registreringsdatum);
void kortregister_frigor(Kortregister *registerkort);

#endif