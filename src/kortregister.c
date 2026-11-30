#include "passagesystem.h"
#include <stdlib.h>

void kortregister_init(Passage* passage){
    passage->kortnummer = 0;
    passage->behorighet = "";
    passage->registreringsdatum = "";
}
void kortregister_set(Passage*passage, int kortnummer, const char*behorighet, const char*registreringsdatum){
    passage->kortnummer = kortnummer;
    passage->behorighet = behorighet;
    passage->registreringsdatum = registreringsdatum;
}
void kortregister_remove(Passage* passage){
    passage->kortnummer = 0;
    passage->behorighet = "";
    passage->registreringsdatum = "";
}