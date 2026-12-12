#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vehicules.h"
#include "outils.h"

ChainonVictime *creationChainonVictime(Ligne *ligne) {
    ChainonVictime *nouveau = malloc(sizeof(ChainonVictime));

    if (nouveau == NULL) {
        arreterErreur("memoire insuffisante (creation d'une victime)");
    }
    nouveau->suivant = NULL;
    nouveau->age = calculerAge(ligne->annee, ligne->anneeNaissance);
    nouveau->genre = ligne->genre;
    nouveau->gravite = ligne->gravite;
    nouveau->typeUsager = ligne->typeUsager;
    nouveau->trajet = ligne->trajet;
    return nouveau;
}

/* ajout en fin de liste ; on renvoie la tete car elle change si la liste etait vide */
ChainonVictime *insertFinVictime(ChainonVictime *pliste, Ligne *ligne) {
    ChainonVictime *nouveau = creationChainonVictime(ligne);
    ChainonVictime *courant = pliste;

    if (pliste == NULL) {
        return nouveau;
    }

    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouveau;
    return pliste;
}

void libererVictimes(ChainonVictime *pliste) {
    ChainonVictime *suivant;

    while (pliste != NULL) {
        suivant = pliste->suivant;
        free(pliste);
        pliste = suivant;
    }
}

ChainonVehicule *creationChainonVehicule(char *identifiant) {
    ChainonVehicule *nouveau = malloc(sizeof(ChainonVehicule));

    if (nouveau == NULL) {
        arreterErreur("memoire insuffisante (creation d'un vehicule)");
    }
    nouveau->suivant = NULL;
    nouveau->victimes = NULL;

    strcpy(nouveau->identifiant, identifiant);
    return nouveau;
}

ChainonVehicule *insertFinVehicule(ChainonVehicule *pliste, char *identifiant) {
    ChainonVehicule *nouveau = creationChainonVehicule(identifiant);
    ChainonVehicule *courant = pliste;

    if (pliste == NULL) {
        return nouveau;
    }
    while (courant->suivant != NULL) {
        courant = courant->suivant;
    }
    courant->suivant = nouveau;
    return pliste;
}

/* l'id d'un vehicule est du texte (ex. "A01"), d'ou strcmp */
ChainonVehicule *rechercheVehicule(ChainonVehicule *pliste, char *identifiant) {
    ChainonVehicule *courant = pliste;

    while (courant != NULL) {

        if (strcmp(courant->identifiant, identifiant) == 0) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

/* on libere les victimes de chaque vehicule avant le vehicule lui-meme */
void libererVehicules(ChainonVehicule *pliste) {
    ChainonVehicule *suivant;

    while (pliste != NULL) {
        suivant = pliste->suivant;
        libererVictimes(pliste->victimes);
        free(pliste);
        pliste = suivant;
    }
}
