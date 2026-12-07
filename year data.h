#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#include "lecture.h"

typedef struct {
    int annee;
    int totalAccidents;
    int gravites[NB_GRAVITES];
} StatistiquesAnnuelles;

void calculerStatistiques(StatistiquesAnnuelles stats[]);
void afficherStatistiques(StatistiquesAnnuelles stats);
void traiterYearData(const char *nomFichier);

#endif
