/*
 * avl.h
 * Arbre AVL dont chaque noeud représente un accident.
 * Utilisé par YEAR_DATA pour savoir si un accident a déjà été compté.
 * Servira aussi plus tard au mode CRASH_DATA.
 */

#ifndef AVL_H
#define AVL_H

#include "lecture.h"

/*
 * Un noeud de l'arbre = un accident (vu au TD n°4, champ equilibre ajouté au TD n°6).
 * equilibre = hauteur du sous-arbre droit - hauteur du sous-arbre gauche.
 * Il reste toujours entre -2 et +2 : un signed char (1 octet) suffit.
 */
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
