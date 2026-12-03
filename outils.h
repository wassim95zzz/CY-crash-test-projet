/*
 * outils.h
 * Petites fonctions utilisées par tous les modules :
 * arrêt sur erreur et saisie d'un nombre au clavier.
 */

#ifndef OUTILS_H
#define OUTILS_H

/* Taille du tableau de caractères qui reçoit ce que l'utilisateur tape */
#define TAILLE_SAISIE 64

void arreterErreur(char *message);
int lireEntier(char *message, int min, int max);

#endif
