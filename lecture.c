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

/*
 * Ouvre le fichier de données et saute la première ligne (l'en-tête).
 * Arrête le programme si le fichier est introuvable ou vide.
 */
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

/*
 * Vérifie les valeurs dont le reste du programme a absolument besoin.
 * Si elles sont fausses on s'arrête, car on ne pourrait pas ranger la ligne :
 * l'année sert d'indice de tableau, et l'identifiant sert à fabriquer la clé.
 */
void verifierLigne(Ligne *ligne, int numero) {
    if (ligne->annee < ANNEE_MIN || ligne->annee > ANNEE_MAX) {
        arreterErreurLigne(numero, "l'annee doit etre comprise entre 2005 et 2024");
    }
    if (ligne->idAccident < 0 || ligne->idAccident > ID_ACCIDENT_MAX) {
        arreterErreurLigne(numero, "l'identifiant d'accident doit avoir 8 chiffres au maximum");
    }
}

/*
 * Remplace les codes inattendus par 0, qui veut dire "inconnu".
 * Ces codes servent ensuite d'indices de tableaux : grâce à cette fonction
 * on est sûr de ne jamais sortir d'un tableau (donc pas d'erreur de segmentation).
 */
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

/*
 * Lit la prochaine ligne du fichier et range ses 9 valeurs dans "ligne".
 * "numero" est le numéro de la dernière ligne lue (utile pour les messages d'erreur).
 * Renvoie 1 si une ligne a été lue, 0 si on est arrivé à la fin du fichier.
 */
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

    /*
     * %d lit un entier en base 10 ("00000008" donne bien 8).
     * %7[^;] lit au plus 7 caractères jusqu'au prochain point-virgule :
     * l'identifiant du véhicule peut être "1" comme "A01".
     * sscanf renvoie le nombre de valeurs qu'il a réussi à lire.
     */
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

/*
 * Calcule l'âge de la victime au moment de l'accident.
 * Renvoie AGE_INCONNU si l'année de naissance n'est pas renseignée (0000)
 * ou si le résultat est impossible (négatif ou trop grand).
 */
unsigned char calculerAge(int annee, int anneeNaissance) {
    int age = annee - anneeNaissance;

    if (anneeNaissance <= 0 || age < 0 || age > AGE_MAX) {
        return AGE_INCONNU;
    }
    return age;
}

/*
 * Fabrique la clé unique d'un accident à partir de l'année et du collision_id.
 * Exemple : 2005 et 1 donnent 200500000001.
 * Ce nombre a 12 chiffres : il ne tient pas dans un int, d'où le long long.
 */
long long calculerCle(int annee, int idAccident) {
    long long cle = annee;

    /* On met d'abord l'année dans un long long : sinon annee * 100000000
       serait calculé en int et dépasserait sa valeur maximale */
    cle = cle * FACTEUR_CLE + idAccident;
    return cle;
}
