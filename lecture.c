/*
 * lecture.c
 * Lecture du fichier de données, ligne par ligne.
 */

#include <stdio.h>
#include <stdlib.h>
#include "lecture.h"
#include "outils.h"

/* Affiche une erreur en donnant le numéro de la ligne fautive, puis arrête le programme. */
void arreterErreurLigne(int numero, char *message) {
    fprintf(stderr, "Erreur : ligne %d du fichier, %s\n", numero, message);
    exit(1);
}

FILE *ouvrirFichier(char *nomFichier) {
    FILE *fichier = fopen(nomFichier, "r");
    char enTete[TAILLE_LIGNE];

    if (fichier == NULL) {
        fprintf(stderr, "Fichier demande : %s\n", nomFichier);
        arreterErreur("impossible d'ouvrir le fichier de donnees (nom ou chemin incorrect)");
    }
    /* La première ligne contient les noms des colonnes : on la lit sans l'utiliser */
    if (fgets(enTete, TAILLE_LIGNE, fichier) == NULL) {
        arreterErreur("le fichier de donnees est vide");
    }
    return fichier;
}

/* Renvoie 1 si le texte ne contient que des espaces et des retours à la ligne, 0 sinon. */
int estLigneVide(char *texte) {
    int i = 0;

    while (texte[i] != '\0') {
        if (texte[i] != ' ' && texte[i] != '\n' && texte[i] != '\r' && texte[i] != '\t') {
            return 0;
        }
        i++;
    }
    return 1;
}

void verifierLigne(Ligne *ligne, int numero) {
    if (ligne->annee < ANNEE_MIN || ligne->annee > ANNEE_MAX) {
        arreterErreurLigne(numero, "l'annee doit etre comprise entre 2005 et 2024");
    }
    if (ligne->idAccident < 0 || ligne->idAccident > ID_ACCIDENT_MAX) {
        arreterErreurLigne(numero, "l'identifiant d'accident doit avoir 8 chiffres au maximum");
    }
}

void normaliserLigne(Ligne *ligne) {
    if (ligne->typeUsager < 1 || ligne->typeUsager >= NB_TYPES) {
        ligne->typeUsager = 0;
    }
    if (ligne->gravite < 1 || ligne->gravite >= NB_GRAVITES) {
        ligne->gravite = 0;
    }
    if (ligne->genre < 1 || ligne->genre >= NB_GENRES) {
        ligne->genre = 0;
    }
    /* Le sujet indique que -1 et 0 veulent dire "non renseigné" */
    if (ligne->trajet < 0 || ligne->trajet > 99) {
        ligne->trajet = 0;
    }
}

int lireLigne(FILE *fichier, Ligne *ligne, int *numero) {
    char texte[TAILLE_LIGNE];
    int nbValeurs;

    /* On avance jusqu'à la prochaine ligne non vide */
    do {
        if (fgets(texte, TAILLE_LIGNE, fichier) == NULL) {
            return 0;
        }
        *numero = *numero + 1;
    } while (estLigneVide(texte));

    nbValeurs = sscanf(texte, "%d;%d;%7[^;];%d;%d;%d;%d;%d;%d",
                       &ligne->annee, &ligne->idAccident, ligne->idVehicule,
                       &ligne->place, &ligne->typeUsager, &ligne->gravite,
                       &ligne->genre, &ligne->anneeNaissance, &ligne->trajet);
    if (nbValeurs != 9) {
        arreterErreurLigne(*numero, "il faut 9 colonnes separees par des points-virgules");
    }
    verifierLigne(ligne, *numero);
    normaliserLigne(ligne);
    return 1;
}

unsigned char calculerAge(int annee, int anneeNaissance) {
    int age = annee - anneeNaissance;

    if (anneeNaissance <= 0 || age < 0 || age > AGE_MAX) {
        return AGE_INCONNU;
    }
    return age;
}

long long calculerCle(int annee, int idAccident) {
    long long cle = annee;

    /* On met d'abord l'année dans un long long : sinon annee * 100000000
       serait calculé en int et dépasserait sa valeur maximale */
    cle = cle * FACTEUR_CLE + idAccident;
    return cle;
}
