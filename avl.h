/*
 * avl.h
 * Arbre AVL dont chaque noeud représente un accident.
 * Servira aux modes YEAR_DATA (savoir si un accident a déjà été compté)
 * et CRASH_DATA (stocker les accidents).
 */

#ifndef AVL_H
#define AVL_H

#include "lecture.h"

typedef struct arbre {
    long long cle;                  /* annee * 100000000 + collision_id */
    struct arbre *fg;               /* fils gauche : clés plus petites */
    struct arbre *fd;               /* fils droit : clés plus grandes */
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
