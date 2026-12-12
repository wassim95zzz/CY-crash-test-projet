#include <stdio.h>
#include "mode_accident.h"
#include "avl.h"
#include "outils.h"

/* accident dans l'AVL -> vehicule dans sa liste -> victime ajoutee a la fin
   a chaque niveau : on cherche, sinon on cree */
pArbre ajouterLigneArbre(pArbre a, Ligne *ligne) {
    long long cle = calculerCle(ligne->annee, ligne->idAccident);
    int h = 0;
    pArbre noeud;
    ChainonVehicule *vehicule;

    noeud = recherche(a, cle);
    if (noeud == NULL) {
        a = insertionAVL(a, cle, &h);
        noeud = recherche(a, cle);
    }

    vehicule = rechercheVehicule(noeud->vehicules, ligne->idVehicule);
    if (vehicule == NULL) {
        noeud->vehicules = insertFinVehicule(noeud->vehicules, ligne->idVehicule);
        vehicule = rechercheVehicule(noeud->vehicules, ligne->idVehicule);
    }

    vehicule->victimes = insertFinVictime(vehicule->victimes, ligne);
    return a;
}

pArbre construireArbreAccidents(char *nomFichier) {
    FILE *fichier = ouvrirFichier(nomFichier);
    Ligne ligne;
    int numero = 1;
    pArbre a = NULL;

    while (lireLigne(fichier, &ligne, &numero) == 1) {
        a = ajouterLigneArbre(a, &ligne);
    }
    fclose(fichier);
    return a;
}

void afficherVictime(ChainonVictime *victime) {
    printf("      - ");
    if (victime->age == AGE_INCONNU) {
        printf("age inconnu");
    } else {
        printf("%d ans", victime->age);
    }
    printf(", %s, %s, %s", texteGenre(victime->genre), texteTypeUsager(victime->typeUsager),
           texteGravite(victime->gravite));
    printf(", trajet : %s\n", texteTrajet(victime->trajet));
}

void afficherVehicule(ChainonVehicule *vehicule) {
    ChainonVictime *victime = vehicule->victimes;

    printf("   Vehicule %s\n", vehicule->identifiant);
    while (victime != NULL) {
        afficherVictime(victime);
        victime = victime->suivant;
    }
}

void afficherAccident(pArbre noeud) {
    ChainonVehicule *vehicule = noeud->vehicules;
    /* on retrouve l'annee et l'id a partir de la cle */
    int annee = noeud->cle / FACTEUR_CLE;
    int idAccident = noeud->cle % FACTEUR_CLE;

    printf("\n===== Accident %08d de l'annee %d =====\n", idAccident, annee);
    while (vehicule != NULL) {
        afficherVehicule(vehicule);
        vehicule = vehicule->suivant;
    }
    printf("==========================================\n\n");
}

void menuAccidents(pArbre a) {
    int annee;
    int idAccident;
    pArbre noeud;

    do {
        annee = lireEntier("Annee de l'accident (2005 a 2024, 0 pour quitter) : ", 0, ANNEE_MAX);
        if (annee >= ANNEE_MIN) {
            idAccident = lireEntier("Identifiant de l'accident : ", 0, ID_ACCIDENT_MAX);
            noeud = recherche(a, calculerCle(annee, idAccident));
            /* recherche renvoie NULL : l'accident n'existe pas */
            if (noeud == NULL) {
                printf("\nAucun accident ne correspond a cette recherche.\n\n");
            } else {
                afficherAccident(noeud);
            }
        } else if (annee != 0) {
            printf("Les donnees commencent en %d.\n", ANNEE_MIN);
        }
    } while (annee != 0);
}

void traiterModeAccident(char *nomFichier) {
    pArbre a;

    printf("Lecture du fichier en cours...\n");
    a = construireArbreAccidents(nomFichier);
    printf("Lecture terminee.\n\n");
    menuAccidents(a);
    libererArbre(a);
    printf("Au revoir.\n");
}
