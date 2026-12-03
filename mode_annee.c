/*
 * mode_annee.c
 * Mode YEAR_DATA : statistiques d'accidents par année.
 * Les statistiques sont rangées dans un tableau statique de 20 cases :
 * la case 0 correspond à 2005, la case 19 à 2024.
 */

#include <stdio.h>
#include "mode_annee.h"
#include "avl.h"
#include "outils.h"

/* Met tous les compteurs du tableau à zéro. */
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

/*
 * Lit tout le fichier et remplit le tableau des statistiques.
 * Chaque ligne est une victime : on ajoute toujours 1 au compteur de sa gravité.
 * Un accident a plusieurs lignes, et elles ne se suivent pas forcément dans
 * le fichier : pour ne compter chaque accident qu'une seule fois, on range
 * les clés déjà rencontrées dans un AVL. Si la clé n'y est pas encore,
 * c'est un nouvel accident.
 */
void remplirStatsAnnees(char *nomFichier, StatAnnee stats[]) {
    FILE *fichier = ouvrirFichier(nomFichier);
    Ligne ligne;
    int numero = 1;
    pArbre dejaVus = NULL;
    int h = 0;
    int indice;
    long long cle;

    while (lireLigne(fichier, &ligne, &numero) == 1) {
        indice = ligne.annee - ANNEE_MIN;
        stats[indice].nbVictimes[ligne.gravite]++;

        cle = calculerCle(ligne.annee, ligne.idAccident);
        if (recherche(dejaVus, cle) == NULL) {
            dejaVus = insertionAVL(dejaVus, cle, &h);
            stats[indice].nbAccidents++;
        }
    }
    fclose(fichier);
    /* L'AVL ne servait qu'à repérer les accidents déjà comptés : on le libère tout de suite */
    libererArbre(dejaVus);
}

/* Affiche les statistiques d'une année. */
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

/* Menu : l'utilisateur consulte autant d'années qu'il veut, et tape 0 pour quitter. */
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

/* Point d'entrée du mode YEAR_DATA : remplit le tableau puis lance le menu. */
void traiterModeAnnee(char *nomFichier) {
    StatAnnee stats[NB_ANNEES];

    initialiserStats(stats);
    printf("Lecture du fichier en cours...\n");
    remplirStatsAnnees(nomFichier, stats);
    printf("Lecture terminee.\n\n");
    menuAnnees(stats);
    printf("Au revoir.\n");
}
