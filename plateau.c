#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "echecs.h"

void initialiser_partie(Partie *partie) {
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            partie->grille[i][j] = '.';
        }
    }

    /* Disposition symetrique sur les colonnes C, D, E, F (indices 2, 3, 4, 5)
       Ligne 0 = rang 8 (Noirs), Ligne 7 = rang 1 (Blancs) */
    partie->grille[0][2] = 't';
    partie->grille[0][3] = 'c';
    partie->grille[0][4] = 'f';
    partie->grille[0][5] = 'd';

    partie->grille[7][2] = 'T';
    partie->grille[7][3] = 'C';
    partie->grille[7][4] = 'F';
    partie->grille[7][5] = 'D';

    partie->joueur_actuel = 1;
    partie->coups_sans_prise = 0;
}

void afficher_plateau(const Partie *partie) {
    printf("\n    A   B   C   D   E   F   G   H\n");
    printf("  +---+---+---+---+---+---+---+---+\n");

    for (int i = 0; i < TAILLE; i++) {
        int rang = TAILLE - i;
        printf("%d |", rang);
        for (int j = 0; j < TAILLE; j++) {
            printf(" %c |", partie->grille[i][j]);
        }
        printf(" %d\n", rang);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }

    printf("    A   B   C   D   E   F   G   H\n\n");
}

/* Convertit une coordonnees du type "E2" ou "e2" en (ligne, col) dans [0..7] */
int parser_position(const char *saisie, int *ligne, int *col) {
    if (!saisie || strlen(saisie) < 2) {
        return 0;
    }

    char col_char = (char)toupper((unsigned char)saisie[0]);
    char lig_char = saisie[1];

    if (col_char < 'A' || col_char > 'H' || lig_char < '1' || lig_char > '8') {
        return 0;
    }

    *col = col_char - 'A';
    *ligne = TAILLE - (lig_char - '0');
    return 1;
}

int est_blanc(char piece) {
    return (piece == 'T' || piece == 'C' || piece == 'F' || piece == 'D');
}

int est_noir(char piece) {
    return (piece == 't' || piece == 'c' || piece == 'f' || piece == 'd');
}

int appartient_au_joueur(char piece, int joueur) {
    if (joueur == 1) return est_blanc(piece);
    if (joueur == 2) return est_noir(piece);
    return 0;
}
