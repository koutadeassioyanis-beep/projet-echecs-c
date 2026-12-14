#include <stdio.h>
#include <string.h>
#include "echecs.h"

#define FICHIER_SAUVEGARDE "sauvegarde_echecs.txt"

static void vider_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void boucle_partie(Partie *partie) {
    char cmd[64];
    char err[128];

    while (1) {
        afficher_plateau(partie);

        int etat = verifier_fin_partie(partie);
        if (etat == 1) {
            printf("=== Victoire des Blancs (majuscules) ! ===\n");
            break;
        } else if (etat == 2) {
            printf("=== Victoire des Noirs (minuscules) ! ===\n");
            break;
        } else if (etat == 3) {
            printf("=== Match nul (40 coups sans capture) ! ===\n");
            break;
        }

        printf("Tour des %s | Commandes : coup ex. 'D1 D4', 'save' pour sauvegarder, 'quit' pour menu\n",
               partie->joueur_actuel == 1 ? "Blancs (MAJUSCULES)" : "Noirs (minuscules)");
        printf("> ");

        if (scanf("%63s", cmd) != 1) {
            vider_buffer();
            continue;
        }

        if (strcmp(cmd, "quit") == 0) {
            printf("Retour au menu principal.\n");
            break;
        }

        if (strcmp(cmd, "save") == 0) {
            if (sauvegarder_partie(partie, FICHIER_SAUVEGARDE)) {
                printf("Partie sauvegardee dans '%s'.\n", FICHIER_SAUVEGARDE);
            } else {
                printf("Erreur lors de la sauvegarde.\n");
            }
            continue;
        }

        char dest[64];
        if (scanf("%63s", dest) != 1) {
            vider_buffer();
            printf("Format invalide. Exemple : D1 D4\n");
            continue;
        }

        int l1, c1, l2, c2;
        if (!parser_position(cmd, &l1, &c1) || !parser_position(dest, &l2, &c2)) {
            printf("Coordonnees invalides. Utilisez A1 a H8 (ex. : D1 D4).\n");
            continue;
        }

        if (!deplacer_piece(partie, l1, c1, l2, c2, err)) {
            printf("Coup refuse : %s\n", err);
        }
    }
}

int main(void) {
    Partie partie;
    int choix = 0;

    while (1) {
        printf("\n==============================\n");
        printf("   JEU D'ECHECS (4 PIECES)\n");
        printf("==============================\n");
        printf("1. Nouvelle partie\n");
        printf("2. Reprendre une partie sauvegardee\n");
        printf("3. Quitter\n");
        printf("Choix : ");

        if (scanf("%d", &choix) != 1) {
            vider_buffer();
            printf("Veuillez entrer un chiffre valide.\n");
            continue;
        }

        if (choix == 1) {
            initialiser_partie(&partie);
            boucle_partie(&partie);
        } else if (choix == 2) {
            if (charger_partie(&partie, FICHIER_SAUVEGARDE)) {
                printf("Partie chargee depuis '%s'.\n", FICHIER_SAUVEGARDE);
                boucle_partie(&partie);
            } else {
                printf("Aucune sauvegarde valide trouvee ('%s').\n", FICHIER_SAUVEGARDE);
            }
        } else if (choix == 3) {
            printf("Au revoir !\n");
            break;
        } else {
            printf("Choix inconnu.\n");
        }
    }

    return 0;
}
