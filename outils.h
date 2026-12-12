#ifndef OUTILS_H
#define OUTILS_H

#define TAILLE_SAISIE 64

void arreterErreur(char *message);
int lireEntier(char *message, int min, int max);
char *texteGravite(int code);
char *texteGenre(int code);
char *texteTypeUsager(int code);
char *texteTrajet(int code);

#endif
