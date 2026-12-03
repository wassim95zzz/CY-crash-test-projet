/*
 * outils.c
 * Petites fonctions utilisées par tous les modules.
 */

#include <stdio.h>
#include <stdlib.h>
#include "outils.h"

/*
 * Affiche un message d'erreur clair puis arrête le programme.
 * exit(1) signale au système que le programme s'est mal terminé.
 * Le sujet n'oblige pas à libérer la mémoire quand on s'arrête sur une erreur.
 */
void arreterErreur(char *message) {
    fprintf(stderr, "Erreur : %s\n", message);
    exit(1);
}

/*
 * Affiche le message, puis redemande un nombre entier tant qu'il n'est pas
 * compris entre min et max. Renvoie le nombre saisi.
 * On lit toute la ligne avec fgets puis on la décode avec sscanf : si
 * l'utilisateur tape des lettres, on redemande au lieu de boucler à l'infini.
 */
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
