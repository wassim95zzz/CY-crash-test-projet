#include <stdio.h>
#include "mode_annee.h"
#include "avl.h"
#include "outils.h"

void initialiserStats(StatAnnee stats[]) {
    int i;
    int g;

    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].nbAccidents = 0;
        for (g = 0; g < NB_GRAVITES; g++) {
            stats[i].nbVictimes[g] = 0;
        }
    }
}

/* un accident a plusieurs lignes : l'AVL garde les cles deja vues pour le compter une seule fois */
void remplirStatsAnnees(char *nomFichier, StatAnnee stats[]) {
    FILE *fichier = ouvrirFichier(nomFichier);
    Ligne ligne;
    int numero = 1;
    pArbre dejaVus = NULL;
    int h = 0;
    int indice;
    long long cle;

    while (lireLigne(fichier, &ligne, &numero) == 1) {
        /* 2005 -> case 0, ..., 2024 -> case 19 */
        indice = ligne.annee - ANNEE_MIN;
        stats[indice].nbVictimes[ligne.gravite]++;

        cle = calculerCle(ligne.annee, ligne.idAccident);
        if (recherche(dejaVus, cle) == NULL) {
            dejaVus = insertionAVL(dejaVus, cle, &h);
            stats[indice].nbAccidents++;
        }
    }
    fclose(fichier);

    libererArbre(dejaVus);
}

void afficherStatsAnnee(StatAnnee stats[], int annee) {
    int indice = annee - ANNEE_MIN;
    unsigned int total = 0;
    int g;

    for (g = 0; g < NB_GRAVITES; g++) {
        total = total + stats[indice].nbVictimes[g];
    }

    printf("\n========== Annee %d ==========\n", annee);
    printf("Nombre d'accidents     : %u\n", stats[indice].nbAccidents);
    printf("Personnes impliquees   : %u\n", total);
    printf("   Indemnes            : %u\n", stats[indice].nbVictimes[1]);
    printf("   Tues                : %u\n", stats[indice].nbVictimes[2]);
    printf("   Blesses graves      : %u\n", stats[indice].nbVictimes[3]);
    printf("   Blesses legers      : %u\n", stats[indice].nbVictimes[4]);
    printf("   Gravite inconnue    : %u\n", stats[indice].nbVictimes[0]);
    printf("================================\n\n");
}

void menuAnnees(StatAnnee stats[]) {
    int annee;

    do {
        annee = lireEntier("Annee a consulter (2005 a 2024, 0 pour quitter) : ", 0, ANNEE_MAX);
        if (annee >= ANNEE_MIN) {
            afficherStatsAnnee(stats, annee);
        } else if (annee != 0) {
            printf("Les donnees commencent en %d.\n", ANNEE_MIN);
        }
    } while (annee != 0);
}

void traiterModeAnnee(char *nomFichier) {
    StatAnnee stats[NB_ANNEES];

    initialiserStats(stats);
    printf("Lecture du fichier en cours...\n");
    remplirStatsAnnees(nomFichier, stats);
    printf("Lecture terminee.\n\n");
    menuAnnees(stats);
    printf("Au revoir.\n");
}
