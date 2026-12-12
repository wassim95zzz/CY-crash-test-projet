#ifndef AVL_H
#define AVL_H

#include "vehicules.h"

typedef struct arbre {
    long long cle;
    struct arbre *fg;
    struct arbre *fd;
    ChainonVehicule *vehicules;
    /* hauteur(droit) - hauteur(gauche), reste entre -2 et 2 */
    signed char equilibre;
} Arbre;

typedef Arbre *pArbre;

pArbre creerArbre(long long cle);
pArbre recherche(pArbre a, long long cle);
pArbre RotationGauche(pArbre a);
pArbre RotationDroite(pArbre a);
pArbre DoubleRotationGauche(pArbre a);
pArbre DoubleRotationDroite(pArbre a);
pArbre equilibrerAVL(pArbre a);
pArbre insertionAVL(pArbre a, long long cle, int *h);
void libererArbre(pArbre a);

#endif
