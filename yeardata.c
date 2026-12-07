#include <stdio.h>
#include "year_data.h"
#include "lecture.h"
#include "avl.h"
#include "outils.h"

typedef struct {
    int annee;
    int totalAccidents;
    int gravites[NB_GRAVITES];
} StatistiquesAnnuelles;


void calculerStatistiques(char *nomFichier, StatistiquesAnnuelles stats[]) {

    FILE *fichier;
    Ligne ligne;
    pArbre arbre = NULL;
    long long cle;
    int numero = 1;
    int h = 0;

    /* Initialisation des statistiques */
    for (int i = 0; i < NB_ANNEES; i++) {
        stats[i].annee = ANNEE_MIN + i;
        stats[i].totalAccidents = 0;

        for (int j = 0; j < NB_GRAVITES; j++) {
            stats[i].gravites[j] = 0;
        }
    }

    /* Lecture du fichier CSV */
    fichier = ouvrirFichier(nomFichier);

    while (lireLigne(fichier, &ligne, &numero)) {

        int indice = ligne.annee - ANNEE_MIN;

        stats[indice].gravites[ligne.gravite]++;

        cle = calculerCle(ligne.annee, ligne.idAccident);

        if (recherche(arbre, cle) == NULL) {
            arbre = insertionAVL(arbre, cle, &h);
            stats[indice].totalAccidents++;
        }
    }

    fclose(fichier);
    libererArbre(arbre);
}


void afficherStatistiques(StatistiquesAnnuelles stats) {

    printf("\n===== ANNEE %d =====\n", stats.annee);

    printf("Nombre d'accidents : %d\n", stats.totalAccidents);
    printf("Indemnes : %d\n", stats.gravites[1]);
    printf("Tues : %d\n", stats.gravites[2]);
    printf("Blesses graves : %d\n", stats.gravites[3]);
    printf("Blesses legers : %d\n", stats.gravites[4]);
    printf("Gravite inconnue : %d\n", stats.gravites[0]);
}


void traiterYearData(char *nomFichier) {

    StatistiquesAnnuelles stats[NB_ANNEES];
    int annee;

    calculerStatistiques(nomFichier, stats);

    printf("\n===== YEAR DATA =====\n");

    do {
        annee = lireEntier(
            "\nChoisissez une annee entre 2005 et 2024 (0 pour quitter) : ",
            0,
            ANNEE_MAX
        );

        if (annee == 0) {
            printf("Fin du programme.\n");
        }
        else if (annee < ANNEE_MIN) {
            printf("Annee invalide.\n");
        }
        else {
            afficherStatistiques(stats[annee - ANNEE_MIN]);
        }

    } while (annee != 0);
}
