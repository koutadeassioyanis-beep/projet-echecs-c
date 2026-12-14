# Jeu d'échecs en C (4 pièces)

Projet développé en langage C sur un plateau 8x8 avec les 4 pièces suivantes :
- **Tour** (`T` / `t`)
- **Cavalier** (`C` / `c`)
- **Fou** (`F` / `f`)
- **Reine / Dame** (`D` / `d`)

## Compilation et exécution

```bash
make
./echecs
```

Ou sans `make` :
```bash
gcc -Wall -Wextra -std=c11 main.c plateau.c regles.c sauvegarde.c -o echecs
./echecs
```

## Commandes en cours de partie
- `D1 D4` : déplace la pièce de D1 vers D4
- `save` : sauvegarde la partie en cours dans `sauvegarde_echecs.txt`
- `quit` : retourne au menu principal
