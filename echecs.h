#ifndef ECHECS_H
#define ECHECS_H

#define TAILLE 8

/*
 * Convention des pieces :
 * '.' : case vide
 * Blancs (joueur 1) : 'T' (Tour), 'C' (Cavalier), 'F' (Fou), 'D' (Dame/Reine)
 * Noirs  (joueur 2) : 't' (Tour), 'c' (Cavalier), 'f' (Fou), 'd' (Dame/Reine)
 */

typedef struct {
    char grille[TAILLE][TAILLE];
    int joueur_actuel; /* 1 = Blancs (majuscules), 2 = Noirs (minuscules) */
    int coups_sans_prise;
} Partie;

/* Plateau */
void initialiser_partie(Partie *partie);
void afficher_plateau(const Partie *partie);
int parser_position(const char *saisie, int *ligne, int *col);
int est_blanc(char piece);
int est_noir(char piece);
int appartient_au_joueur(char piece, int joueur);

/* Regles de deplacement */
int coup_valide(const Partie *partie, int l1, int c1, int l2, int c2, char *message_erreur);
int deplacer_piece(Partie *partie, int l1, int c1, int l2, int c2, char *message_erreur);

/* Fin de partie */
int compter_pieces(const Partie *partie, int joueur);
int verifier_fin_partie(const Partie *partie);

/* Sauvegarde */
int sauvegarder_partie(const Partie *partie, const char *nom_fichier);
int charger_partie(Partie *partie, const char *nom_fichier);

#endif
