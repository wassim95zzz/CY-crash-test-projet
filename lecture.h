#ifndef LECTURE_H
#define LECTURE_H

#include <stdio.h>

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20

#define ID_ACCIDENT_MAX 99999999

/* cle d'un accident = annee * FACTEUR_CLE + id (l'id a 8 chiffres max) */
#define FACTEUR_CLE 100000000

/* 255 ne peut pas etre un vrai age : il veut dire age inconnu */
#define AGE_INCONNU 255
#define AGE_MAX 150

#define TAILLE_LIGNE 256
#define TAILLE_ID_VEHICULE 8

#define NB_GRAVITES 5
#define NB_TYPES 4
#define NB_GENRES 3

/* une ligne du fichier = une personne impliquee dans un accident */
typedef struct {
    int annee;
    int idAccident;
    char idVehicule[TAILLE_ID_VEHICULE];
    int place;
    int typeUsager;
    int gravite;
    int genre;
    int anneeNaissance;
    int trajet;
} Ligne;

FILE *ouvrirFichier(char *nomFichier);
int lireLigne(FILE *fichier, Ligne *ligne, int *numero);
unsigned char calculerAge(int annee, int anneeNaissance);
long long calculerCle(int annee, int idAccident);

#endif
