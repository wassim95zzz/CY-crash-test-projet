#ifndef MODE_ANNEE_H
#define MODE_ANNEE_H

#include "lecture.h"

typedef struct {
    unsigned int nbAccidents;
    unsigned int nbVictimes[NB_GRAVITES];
} StatAnnee;

void traiterModeAnnee(char *nomFichier);

#endif
