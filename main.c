#include <stdio.h>
#include <string.h>
#include "outils.h"
#include "mode_annee.h"
#include "mode_age.h"
#include "mode_accident.h"

void afficherUsage() {
    printf("Utilisation : ./crashTech MODE fichier.csv\n");
    printf("Modes possibles :\n");
    printf("  YEAR_DATA  : statistiques par annee\n");
    printf("  AGE_DATA   : pyramide des ages\n");
    printf("  CRASH_DATA : detail d'un accident\n");
}

/* argv[1] = le mode, argv[2] = le fichier : on lance le mode demande */
int main(int argc, char *argv[]) {

    if (argc != 3) {
        afficherUsage();
        arreterErreur("il faut exactement 2 arguments : le mode puis le fichier");
    }

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        traiterModeAnnee(argv[2]);
    } else if (strcmp(argv[1], "AGE_DATA") == 0) {
        traiterModeAge(argv[2]);
    } else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        traiterModeAccident(argv[2]);
    } else {
        afficherUsage();
        arreterErreur("mode inconnu");
    }

    return 0;
}
