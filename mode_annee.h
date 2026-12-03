/*
 * mode_annee.h
 * Mode YEAR_DATA : statistiques d'accidents par année, rangées dans un tableau statique.
 */

#ifndef MODE_ANNEE_H
#define MODE_ANNEE_H

#include "lecture.h"

/*
 * Statistiques d'une année = une case du tableau.
 * Les compteurs dépassent 65 535 (87 026 accidents en 2005) : un unsigned short
 * serait trop petit, il faut des unsigned int.
 */
typedef struct {
    unsigned int nbAccidents;
    unsigned int nbVictimes[NB_GRAVITES];   /* une case par gravité, case 0 = gravité inconnue */
} StatAnnee;

void traiterModeAnnee(char *nomFichier);

#endif
