#ifndef PASSAGESYSTEM_H
#define PASSAGESYSTEM_H

typedef struct {
    int kortnummer;
    const char *behorighet;
    const char *registreringsdatum;
} Passage;

void kortregister_init(Passage* passage);
void kortregister_set(Passage* passage, int kortnummer, const char* behorighet, const char* registreringsdatum);
void kortregister_remove(Passage* passage);


#endif // PASSAGESYSTEM_H