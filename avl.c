/*
 * avl.c
 * Arbre AVL des accidents : création, recherche, insertion équilibrée, libération.
 */

#include <stdio.h>
#include <stdlib.h>
#include "avl.h"
#include "outils.h"

/* Renvoie le plus petit des deux entiers. */
int minimum(int a, int b) {
    if (a < b) {
        return a;
    }
    return b;
}
int maximum(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

pArbre creerArbre(long long cle) {
    pArbre nouveau = malloc(sizeof(Arbre));

    if (nouveau == NULL) {
        arreterErreur("memoire insuffisante (creation d'un noeud de l'arbre)");
    }
    nouveau->cle = cle;
    nouveau->fg = NULL;
    nouveau->fd = NULL;
    nouveau->equilibre = 0;
    return nouveau;
}

pArbre recherche(pArbre a, long long cle) {
    if (a == NULL) {
        return NULL;
    }
    if (cle == a->cle) {
        return a;
    }
    if (cle < a->cle) {
        return recherche(a->fg, cle);
    }
    return recherche(a->fd, cle);
}

pArbre RotationGauche(pArbre a) {
    pArbre pivot = a->fd;
    int eqA = a->equilibre;
    int eqPivot = pivot->equilibre;

    a->fd = pivot->fg;
    pivot->fg = a;
    /* Mise à jour des équilibres avec les formules du cours */
    a->equilibre = eqA - maximum(eqPivot, 0) - 1;
    pivot->equilibre = minimum(eqA - 2, minimum(eqA + eqPivot - 2, eqPivot - 1));
    return pivot;
}
pArbre RotationDroite(pArbre a) {
    pArbre pivot = a->fg;
    int eqA = a->equilibre;
    int eqPivot = pivot->equilibre;

    a->fg = pivot->fd;
    pivot->fd = a;
    /* Mise à jour des équilibres avec les formules du cours */
    a->equilibre = eqA - minimum(eqPivot, 0) + 1;
    pivot->equilibre = maximum(eqA + 2, maximum(eqA + eqPivot + 2, eqPivot + 1));
    return pivot;
}

pArbre DoubleRotationGauche(pArbre a) {
    a->fd = RotationDroite(a->fd);
    return RotationGauche(a);
}

pArbre DoubleRotationDroite(pArbre a) {
    a->fg = RotationGauche(a->fg);
    return RotationDroite(a);
}

pArbre equilibrerAVL(pArbre a) {
    if (a->equilibre >= 2) {
        /* L'arbre penche à droite */
        if (a->fd->equilibre >= 0) {
            return RotationGauche(a);
        }
        return DoubleRotationGauche(a);
    }
    if (a->equilibre <= -2) {
        /* L'arbre penche à gauche */
        if (a->fg->equilibre <= 0) {
            return RotationDroite(a);
        }
        return DoubleRotationDroite(a);
    }
    return a;
}

pArbre insertionAVL(pArbre a, long long cle, int *h) {
    if (a == NULL) {
        /* Place libre trouvée : on crée le noeud, le sous-arbre a grandi */
        *h = 1;
        return creerArbre(cle);
    }
    if (cle < a->cle) {
        a->fg = insertionAVL(a->fg, cle, h);
        /* Grandir à gauche fait baisser l'équilibre : on inverse le signe */
        *h = -(*h);
    } else if (cle > a->cle) {
        a->fd = insertionAVL(a->fd, cle, h);
    } else {
        /* Clé déjà présente */
        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);
        /* Si le noeud est revenu à 0, sa hauteur totale n'a pas changé */
        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}

void libererArbre(pArbre a) {
    if (a != NULL) {
        libererArbre(a->fg);
        libererArbre(a->fd);
        free(a);
    }
}
