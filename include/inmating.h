#ifndef INMATING_H
#define INMATING_H

#include <stddef.h>

typedef enum {
    INMATNING_OK,
    INMATNING_FOR_LANG,
    INMATNING_EOF,
    INMATNING_FEL
} Inmatningsstatus;

Inmatningsstatus inmatning_las_rad(char *buffer, size_t storlek);

#endif
