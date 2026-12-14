#include <stdio.h>
#include "echecs.h"

int sauvegarder_partie(const Partie *partie, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (!f) {
        return 0;
    }

    fprintf(f, "%d %d\n", partie->joueur_actuel, partie->coups_sans_prise);
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            fprintf(f, "%c", partie->grille[i][j]);
        }
        fprintf(f, "\n");
    }

    fclose(f);
    return 1;
}

int charger_partie(Partie *partie, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "r");
    if (!f) {
        return 0;
    }

    int joueur = 0;
    int sans_prise = 0;
    if (fscanf(f, "%d %d", &joueur, &sans_prise) != 2) {
        fclose(f);
        return 0;
    }

    if (joueur != 1 && joueur != 2) {
        fclose(f);
        return 0;
    }

    char ligne_buf[TAILLE + 4];
    for (int i = 0; i < TAILLE; i++) {
        if (fscanf(f, "%9s", ligne_buf) != 1) {
            fclose(f);
            return 0;
        }
        for (int j = 0; j < TAILLE; j++) {
            char c = ligne_buf[j];
            if (c != '.' && !est_blanc(c) && !est_noir(c)) {
                fclose(f);
                return 0;
            }
            partie->grille[i][j] = c;
        }
    }

    partie->joueur_actuel = joueur;
    partie->coups_sans_prise = sans_prise;

    fclose(f);
    return 1;
}
