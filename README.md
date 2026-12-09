# PassageSystem

Ett enkelt passagesystem skrivet i C. Programmet hanterar kort, behörigheter och simulerade kortskanningar.

## Bygga och köra

Kräver GCC och GNU Make.

```sh
make
make run
```

## Funktioner

- Visa kortregistret.
- Lägga till kort med behörighet och automatiskt registreringsdatum.
- Ändra ett korts behörighet.
- Simulera kortskanning för godkända, obehöriga och okända kort.
- Simulera fjärröppning av dörren.

## Manuell testning

1. Kör programmet med `make run`.
2. Lägg till ett kort med `J` och kontrollera att det visas i registret.
3. Lägg till ett kort med `N` och kontrollera att skanningen nekar tillträde.
4. Ändra kortets behörighet till `J` och skanna igen.
5. Skanna ett kortnummer som inte finns i registret.
6. Avsluta med menyval `0`.

## Projektstruktur

- `src/main.c` – meny och användarinteraktion.
- `src/kortregister.c` – hantering av kortregistret.
- `include/passagesystem.h` – datatyper och funktionsdeklarationer.
- `Makefile` – bygger och startar programmet.