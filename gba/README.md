# APHRODITE — GBA prototype

Original homebrew project targeting Game Boy Advance. This is an early prototype, not the finished full game.

## Included
- Auralia starter-town placeholder map in GBA Mode 3.
- Four-direction movement and a Brillu companion follower.
- Basic quest interaction and a simple encounter.
- Design data for nine regions, three starter concepts, 30 original creature concepts and 60 side-quest outlines.

## Controls
- D-pad: move.
- A near the house: interact with the first quest.
- Start in the grass: encounter.
- A in battle: attack.
- B in battle: run.

## Build
The GitHub Actions workflow at .github/workflows/build-aphrodite-gba.yml builds this folder using devkitARM and uploads APHRODITE.gba as an artifact. Open the Actions tab and select the successful run to download the artifact.

The creature and quest lists are design data; they are not yet all connected to playable systems. Full maps, capture/party, save/load, evolution, Mega Evolution, complete story, art and sound still need development.
