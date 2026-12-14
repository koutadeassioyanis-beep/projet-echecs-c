#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include "echecs.h"

static int chemin_libre(const Partie *partie, int l1, int c1, int l2, int c2) {
    int dl = l2 - l1;
    int dc = c2 - c1;

    int pas_l = (dl == 0) ? 0 : (dl > 0 ? 1 : -1);
    int pas_c = (dc == 0) ? 0 : (dc > 0 ? 1 : -1);

    int curr_l = l1 + pas_l;
    int curr_c = c1 + pas_c;

    while (curr_l != l2 || curr_c != c2) {
        if (partie->grille[curr_l][curr_c] != '.') {
            return 0; /* Obstacle sur le trajet */
        }
        curr_l += pas_l;
        curr_c += pas_c;
    }

    return 1;
}

int coup_valide(const Partie *partie, int l1, int c1, int l2, int c2, char *message_erreur) {
    if (l1 < 0 || l1 >= TAILLE || c1 < 0 || c1 >= TAILLE ||
        l2 < 0 || l2 >= TAILLE || c2 < 0 || c2 >= TAILLE) {
        if (message_erreur) sprintf(message_erreur, "Coordonnees hors du plateau.");
        return 0;
    }

    if (l1 == l2 && c1 == c2) {
        if (message_erreur) sprintf(message_erreur, "La case d'arrivee doit etre differente de la case de depart.");
        return 0;
    }

    char piece = partie->grille[l1][c1];
    char cible = partie->grille[l2][c2];

    if (!appartient_au_joueur(piece, partie->joueur_actuel)) {
        if (message_erreur) sprintf(message_erreur, "Aucune de vos pieces ne se trouve sur la case de depart.");
        return 0;
    }

    if (appartient_au_joueur(cible, partie->joueur_actuel)) {
        if (message_erreur) sprintf(message_erreur, "Vous ne pouvez pas capturer votre propre piece.");
        return 0;
    }

    int dl = l2 - l1;
    int dc = c2 - c1;
    int abs_dl = abs(dl);
    int abs_dc = abs(dc);
    char type = (char)toupper((unsigned char)piece);

    switch (type) {
        case 'T': /* Tour : ligne ou colonne */
            if (dl != 0 && dc != 0) {
                if (message_erreur) sprintf(message_erreur, "La Tour se deplace uniquement en ligne ou en colonne.");
                return 0;
            }
            if (!chemin_libre(partie, l1, c1, l2, c2)) {
                if (message_erreur) sprintf(message_erreur, "Une piece bloque le chemin de la Tour.");
                return 0;
            }
            return 1;

        case 'F': /* Fou : diagonale */
            if (abs_dl != abs_dc) {
                if (message_erreur) sprintf(message_erreur, "Le Fou se deplace uniquement en diagonale.");
                return 0;
            }
            if (!chemin_libre(partie, l1, c1, l2, c2)) {
                if (message_erreur) sprintf(message_erreur, "Une piece bloque le chemin du Fou.");
                return 0;
            }
            return 1;

        case 'D': /* Dame (Reine) : ligne, colonne ou diagonale */
            if (dl != 0 && dc != 0 && abs_dl != abs_dc) {
                if (message_erreur) sprintf(message_erreur, "La Reine se deplace en ligne, colonne ou diagonale.");
                return 0;
            }
            if (!chemin_libre(partie, l1, c1, l2, c2)) {
                if (message_erreur) sprintf(message_erreur, "Une piece bloque le chemin de la Reine.");
                return 0;
            }
            return 1;

        case 'C': /* Cavalier : en L, peut sauter */
            if (!((abs_dl == 2 && abs_dc == 1) || (abs_dl == 1 && abs_dc == 2))) {
                if (message_erreur) sprintf(message_erreur, "Le Cavalier se deplace en 'L' (2 cases + 1 case).");
                return 0;
            }
            return 1;

        default:
            if (message_erreur) sprintf(message_erreur, "Type de piece inconnu.");
            return 0;
    }
}

int deplacer_piece(Partie *partie, int l1, int c1, int l2, int c2, char *message_erreur) {
    if (!coup_valide(partie, l1, c1, l2, c2, message_erreur)) {
        return 0;
    }

    char piece = partie->grille[l1][c1];
    char cible = partie->grille[l2][c2];

    partie->grille[l2][c2] = piece;
    partie->grille[l1][c1] = '.';

    if (cible != '.') {
        partie->coups_sans_prise = 0;
    } else {
        partie->coups_sans_prise++;
    }

    partie->joueur_actuel = (partie->joueur_actuel == 1) ? 2 : 1;
    return 1;
}

int compter_pieces(const Partie *partie, int joueur) {
    int total = 0;
    for (int i = 0; i < TAILLE; i++) {
        for (int j = 0; j < TAILLE; j++) {
            if (appartient_au_joueur(partie->grille[i][j], joueur)) {
                total++;
            }
        }
    }
    return total;
}

/*
 * Retourne :
 *  1 : victoire des Blancs
 *  2 : victoire des Noirs
 *  3 : match nul (40 coups sans capture)
 *  0 : partie en cours
 */
int verifier_fin_partie(const Partie *partie) {
    int blancs = compter_pieces(partie, 1);
    int noirs = compter_pieces(partie, 2);

    if (noirs == 0) return 1;
    if (blancs == 0) return 2;
    if (partie->coups_sans_prise >= 40) return 3;
    return 0;
}
