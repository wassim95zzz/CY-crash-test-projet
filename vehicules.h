#ifndef VEHICULES_H
#define VEHICULES_H

#include "lecture.h"

typedef struct chainonVictime {
    struct chainonVictime *suivant;
    unsigned char age;
    unsigned char genre;
    unsigned char gravite;
    unsigned char typeUsager;
    unsigned char trajet;
} ChainonVictime;

typedef struct chainonVehicule {
    struct chainonVehicule *suivant;
    ChainonVictime *victimes;
    char identifiant[TAILLE_ID_VEHICULE];
} ChainonVehicule;

ChainonVictime *creationChainonVictime(Ligne *ligne);
ChainonVictime *insertFinVictime(ChainonVictime *pliste, Ligne *ligne);
void libererVictimes(ChainonVictime *pliste);

ChainonVehicule *creationChainonVehicule(char *identifiant);
ChainonVehicule *insertFinVehicule(ChainonVehicule *pliste, char *identifiant);
ChainonVehicule *rechercheVehicule(ChainonVehicule *pliste, char *identifiant);
void libererVehicules(ChainonVehicule *pliste);

#endif
