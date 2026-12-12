#ifndef MODE_AGE_H
#define MODE_AGE_H

#include "lecture.h"

typedef struct chainonAge {
    struct chainonAge *suivant;
    /* compteur[type][genre], ex. compteur[3][2] = pietonnes de cet age */
    unsigned int compteur[NB_TYPES][NB_GENRES];
    unsigned char age;
} ChainonAge;

void traiterModeAge(char *nomFichier);

#endif
