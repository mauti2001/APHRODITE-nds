# APHRODITE — Il segreto delle origini

Gioco originale per Nintendo DS, sviluppato in C con devkitPro/libnds.

## Versione attuale

La build iniziale contiene:
- scelta del compagno iniziale: Brillu, Ignix o Idrolix;
- citta' di Auralia con esplorazione tramite croce direzionale;
- incontri e combattimenti con creature selvatiche;
- cattura delle creature con le sfere e squadra fino a tre membri;
- Emporio delle Sfere per acquistare sfere e curare la squadra;
- Atelier Aurora per cambiare abito;
- monete, punti salute e schermata squadra/diario.

Questa e' una prima versione giocabile basata su interfaccia testuale DS. La grafica a sprite, le mappe complete e gli effetti audio sono passaggi successivi: non sono ancora presenti in questa build.

## Comandi

- Croce direzionale: muovi il personaggio o cambia selezione.
- A: conferma / interagisci.
- X: apri la squadra in citta'.
- B: torna indietro nei negozi e nei menu.

In citta':
- dirigiti verso nord per incontrare creature;
- raggiungi il lato destro per l'emporio;
- raggiungi la zona centrale per l'atelier;
- raggiungi la zona in basso a sinistra per curare la squadra.

## Compilazione

Nel terminale con devkitPro/devkitARM configurato:

```sh
make clean
make
```

Il file generato e' `APHRODITE.nds`.

## Build automatica

Il workflow GitHub Actions `.github/workflows/build-nds.yml` compila il gioco e pubblica la ROM come artifact `APHRODITE-NDS` quando la build termina correttamente.
