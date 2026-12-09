#include "inmating.h"
#include <stdio.h>

Inmatningsstatus inmatning_las_rad(char *buffer, size_t storlek){
    size_t i = 0;
    int tecken;

    if (buffer == NULL || storlek == 0) {
        return INMATNING_FEL;
    }
    while ((tecken = getchar()) != '\n' && tecken != EOF) {
    if (i + 1 >= storlek) {
        while ((tecken = getchar()) != '\n' && tecken != EOF) {
        }
        if (tecken == EOF && ferror(stdin)) {
            return INMATNING_FEL;
        }
        buffer[0] = '\0';
        return INMATNING_FOR_LANG;
    }

    buffer[i++] = (char)tecken;
    }

    if (tecken == EOF && ferror(stdin)) {
        return INMATNING_FEL;
    }
    if (tecken == EOF && i == 0) {
        return INMATNING_EOF;
    }

    if (i > 0 && buffer[i - 1] == '\r') {
        i--;
    }
    buffer[i] = '\0';

    return INMATNING_OK;
}