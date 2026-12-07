#include "passagesystem.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Kortregister registerkort;
    size_t i;

    kortregister_init(&registerkort);

    if (!kortregister_lagg_till(&registerkort, "0012345", true, "2024-06-01")) {
        fprintf(stderr, "Failed to add card 1\n");
        kortregister_frigor(&registerkort);
        return EXIT_FAILURE;
    }

    for (i=0; i < registerkort.antal; i++) {
        printf("Kortnummer: %s\n", registerkort.kort[i].kortnummer);
        printf("Behörig: %s\n", registerkort.kort[i].behorig ? "Ja" : "Nej");
        printf("Registreringsdatum: %s\n", registerkort.kort[i].registreringsdatum);
    }

    kortregister_frigor(&registerkort);
    return EXIT_SUCCESS;
}
