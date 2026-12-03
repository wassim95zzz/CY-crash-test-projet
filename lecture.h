/*
 * lecture.h
 * Lecture du fichier de données, ligne par ligne.
 * Les trois modes utilisent ce module : le fichier est lu de la même façon partout.
 */

#ifndef LECTURE_H
#define LECTURE_H

#include <stdio.h>

/* Période couverte par le sujet */
#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20

/* Le collision_id a 8 chiffres au maximum */
#define ID_ACCIDENT_MAX 99999999

/* Clé d'un accident = annee * FACTEUR_CLE + collision_id (ex. 200500000001) */
#define FACTEUR_CLE 100000000

/* Un âge est rangé dans un unsigned char (0 à 255) : 255 veut dire "inconnu" */
#define AGE_INCONNU 255
#define AGE_MAX 150

/* Tailles des tableaux de caractères */
#define TAILLE_LIGNE 256
#define TAILLE_ID_VEHICULE 8

/* Nombre de codes possibles (le code 0 veut toujours dire "inconnu") */
#define NB_GRAVITES 5   /* 0 inconnue, 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger */
#define NB_TYPES 4      /* 0 inconnu, 1 conducteur, 2 passager, 3 piéton */
#define NB_GENRES 3     /* 0 inconnu, 1 masculin, 2 féminin */

/*
 * Contenu d'une ligne du fichier (= une victime).
 * Il n'existe qu'une seule variable de ce type à la fois dans le programme,
 * on garde donc des int : c'est ce que sscanf attend avec %d.
 * Les petits types (unsigned char) sont utilisés dans les structures
 * qui existent en millions d'exemplaires.
 */
typedef struct {
    int annee;                              /* year */
    int idAccident;                         /* collision_id */
    char idVehicule[TAILLE_ID_VEHICULE];    /* vehicle_id (texte : "1" ou "A01") */
    int place;                              /* location */
    int typeUsager;                         /* user_type */
    int gravite;                            /* severity */
    int genre;                              /* gender */
    int anneeNaissance;                     /* birth_year */
    int trajet;                             /* purpose */
} Ligne;

FILE *ouvrirFichier(char *nomFichier);
int lireLigne(FILE *fichier, Ligne *ligne, int *numero);
unsigned char calculerAge(int annee, int anneeNaissance);
long long calculerCle(int annee, int idAccident);

#endif
