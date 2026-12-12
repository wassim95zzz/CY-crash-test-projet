#include <stdio.h>
#include <stdlib.h>
#include "avl.h"
#include "outils.h"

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
    nouveau->vehicules = NULL;
    nouveau->equilibre = 0;
    return nouveau;
}

/* cles plus petites a gauche, plus grandes a droite */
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

/* le fils droit monte a la place de a (formules d'equilibre vues au TD6) */
pArbre RotationGauche(pArbre a) {
    pArbre pivot = a->fd;
    int eqA = a->equilibre;
    int eqPivot = pivot->equilibre;

    a->fd = pivot->fg;
    pivot->fg = a;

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

    a->equilibre = eqA - minimum(eqPivot, 0) + 1;
    pivot->equilibre = maximum(eqA + 2, maximum(eqA + eqPivot + 2, eqPivot + 1));
    return pivot;
}

/* le fils droit penche a gauche : on le redresse d'abord, puis rotation gauche */
pArbre DoubleRotationGauche(pArbre a) {
    a->fd = RotationDroite(a->fd);
    return RotationGauche(a);
}

pArbre DoubleRotationDroite(pArbre a) {
    a->fg = RotationGauche(a->fg);
    return RotationDroite(a);
}

/* +2 : penche a droite, -2 : penche a gauche ; double rotation si le fils penche dans l'autre sens */
pArbre equilibrerAVL(pArbre a) {
    if (a->equilibre >= 2) {

        if (a->fd->equilibre >= 0) {
            return RotationGauche(a);
        }
        return DoubleRotationGauche(a);
    }
    if (a->equilibre <= -2) {

        if (a->fg->equilibre <= 0) {
            return RotationDroite(a);
        }
        return DoubleRotationDroite(a);
    }
    return a;
}

/* h dit au parent si le sous-arbre a grandi (0 = non) */
pArbre insertionAVL(pArbre a, long long cle, int *h) {
    if (a == NULL) {

        *h = 1;
        return creerArbre(cle);
    }
    if (cle < a->cle) {
        a->fg = insertionAVL(a->fg, cle, h);

        /* grandir a gauche fait baisser l'equilibre (droite - gauche) */
        *h = -(*h);
    } else if (cle > a->cle) {
        a->fd = insertionAVL(a->fd, cle, h);
    } else {

        *h = 0;
        return a;
    }

    if (*h != 0) {
        a->equilibre = a->equilibre + *h;
        a = equilibrerAVL(a);

        if (a->equilibre == 0) {
            *h = 0;
        } else {
            *h = 1;
        }
    }
    return a;
}

/* parcours postfixe : les fils d'abord, le noeud en dernier */
void libererArbre(pArbre a) {
    if (a != NULL) {
        libererArbre(a->fg);
        libererArbre(a->fd);
        libererVehicules(a->vehicules);
        free(a);
    }
}
