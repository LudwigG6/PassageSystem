#include "passagesystem.h"
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    Passage passage;

    kortregister_init(&passage);
    kortregister_set(&passage, 12345, "Admin", "2024-06-01");

    printf("Kortnummer: %d\n", passage.kortnummer);
    printf("Behörighet: %s\n", passage.behorighet);

    kortregister_remove(&passage);

    return 0;
}
