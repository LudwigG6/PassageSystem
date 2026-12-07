#include "passagesystem.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Kortregister registerkort;
    size_t i;
    char val[16];

    kortregister_init(&registerkort);

    if (!kortregister_lagg_till(&registerkort, "0012345", true, "2024-06-01")) {
        fprintf(stderr, "Failed to add card 1\n");
        kortregister_frigor(&registerkort);
        return EXIT_FAILURE;
    }
    if (!kortregister_lagg_till(&registerkort, "0012346", false, "2024-06-02")) {
        fprintf(stderr, "Failed to add card 2\n");
        kortregister_frigor(&registerkort);
        return EXIT_FAILURE;
    }
    while (1){
        printf("\nMeny:\n");
        printf("0. Avsluta\n");
        printf("1. Visa kortregister\n");
        printf("val: ");
        if (fgets(val, sizeof val, stdin) == NULL){
            break;
        }
        if (val[0] == '1' &&(val[1] == '\n' || val[1] == '\0')){
            for (i = 0; i < registerkort.antal; i++) {
                printf("Kortnummer: %s\n", registerkort.kort[i].kortnummer);
                printf("Behörig: %s\n", registerkort.kort[i].behorig ? "Ja" : "Nej");
                printf("Registreringsdatum: %s\n", registerkort.kort[i].registreringsdatum);
            }
        } else if (val[0] == '0' && (val[1] == '\n' || val[1] == '\0')) {
            break;
        } else {
            printf("Ogiltigt val. Försök igen.\n");
        }
    }

    kortregister_frigor(&registerkort);
    return EXIT_SUCCESS;
}
