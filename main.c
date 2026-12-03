/*
 * main.c
 * Point de départ du programme Crash Tech.
 * Rôle : vérifier les arguments puis lancer le mode demandé.
 * Pour l'instant aucun mode n'est terminé : on a posé la lecture du fichier
 * et l'arbre AVL.
 *
 * Utilisation : ./crashTech MODE fichier.csv
 * MODE vaut YEAR_DATA, AGE_DATA ou CRASH_DATA.
 */

#include <stdio.h>
#include <string.h>
#include "outils.h"

/* Affiche comment lancer le programme (utile quand les arguments sont faux). */
void afficherUsage() {
    printf("Utilisation : ./crashTech MODE fichier.csv\n");
    printf("Modes possibles :\n");
    printf("  YEAR_DATA  : statistiques par annee\n");
    printf("  AGE_DATA   : pyramide des ages\n");
    printf("  CRASH_DATA : detail d'un accident\n");
}

/*
 * argc = nombre de mots tapés sur la ligne de commande (nom du programme compris).
 * argv[1] = le mode, argv[2] = le nom du fichier de données.
 */
int main(int argc, char *argv[]) {
    /* Il faut exactement 2 arguments, donc argc doit valoir 3 */
    if (argc != 3) {
        afficherUsage();
        arreterErreur("il faut exactement 2 arguments : le mode puis le fichier");
    }

    /* strcmp renvoie 0 quand les deux chaînes sont identiques */
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        printf("Le mode YEAR_DATA n'est pas encore disponible.\n");
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        printf("Le mode AGE_DATA n'est pas encore disponible.\n");
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        printf("Le mode CRASH_DATA n'est pas encore disponible.\n");
    } else {
        afficherUsage();
        arreterErreur("mode inconnu");
    }

    return 0;
}
