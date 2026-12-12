#include <stdio.h>
#include <stdlib.h>
#include "outils.h"

void arreterErreur(char *message) {
    fprintf(stderr, "Erreur : %s\n", message);
    exit(1);
}

/* redemande tant que la saisie n'est pas un entier entre min et max */
int lireEntier(char *message, int min, int max) {
    char saisie[TAILLE_SAISIE];
    int valeur = min;
    int correct = 0;

    while (correct == 0) {
        printf("%s", message);

        if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL) {
            arreterErreur("la saisie au clavier s'est terminee avant la fin du programme");
        }

        if (sscanf(saisie, "%d", &valeur) == 1 && valeur >= min && valeur <= max) {
            correct = 1;
        } else {
            printf("Saisie incorrecte : entrez un nombre entre %d et %d.\n", min, max);
        }
    }
    return valeur;
}

/* les fonctions texte... traduisent un code du fichier en mot a afficher */
char *texteGravite(int code) {
    switch (code) {
        case 1: return "indemne";
        case 2: return "tue";
        case 3: return "blesse grave";
        case 4: return "blesse leger";
        default: return "gravite inconnue";
    }
}

char *texteGenre(int code) {
    switch (code) {
        case 1: return "masculin";
        case 2: return "feminin";
        default: return "genre inconnu";
    }
}

char *texteTypeUsager(int code) {
    switch (code) {
        case 1: return "conducteur";
        case 2: return "passager";
        case 3: return "pieton";
        default: return "type inconnu";
    }
}

char *texteTrajet(int code) {
    switch (code) {
        case 0: return "non renseigne";
        case 1: return "domicile-travail";
        case 2: return "domicile-ecole";
        case 3: return "courses";
        case 4: return "deplacement professionnel";
        case 5: return "loisirs";
        default: return "autre";
    }
}
