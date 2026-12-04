/*
 * outils.c
 * Petites fonctions utilisées par tous les modules.
 */

#include <stdio.h>
#include <stdlib.h>
#include "outils.h"

void arreterErreur(char *message) {
    fprintf(stderr, "Erreur : %s\n", message);
    exit(1);
}

int lireEntier(char *message, int min, int max) {
    char saisie[TAILLE_SAISIE];
    int valeur = min;
    int correct = 0;

    while (correct == 0) {
        printf("%s", message);
        /* fgets renvoie NULL s'il n'y a plus rien à lire au clavier */
        if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL) {
            arreterErreur("la saisie au clavier s'est terminee avant la fin du programme");
        }
        /* sscanf renvoie 1 s'il a réussi à lire un nombre entier */
        if (sscanf(saisie, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            correct = 1;
        } else {
            printf("Saisie incorrecte : entrez un nombre entre %d et %d.\n", min, max);
        }
    }
    return valeur;
}
