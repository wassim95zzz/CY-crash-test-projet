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

/* Renvoie le plus grand des deux entiers. */
int maximum(int a, int b) {
    if (a > b) {
        return a;
    }
    return b;
}

/*
 * Crée un noeud sans fils, équilibré, avec une liste de véhicules vide
 * (vu au TD n°4, complété au TD n°6 avec le champ equilibre).
 * Arrête le programme si malloc échoue.
 */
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

/*
 * Cherche une clé dans l'arbre (vu au TD n°5 : recherche dans un ABR).
 * Renvoie l'adresse du noeud trouvé, ou NULL si la clé n'est pas dans l'arbre.
 * À chaque étape on élimine la moitié de l'arbre : à gauche si la clé
 * cherchée est plus petite, à droite si elle est plus grande.
 */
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

/*
 * Rotation simple à gauche (vu au TD n°6) : le fils droit (le pivot) monte
 * à la place de a, et a devient son fils gauche.
 * Sert quand l'arbre penche trop à droite. Renvoie la nouvelle racine.
 */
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

/*
 * Rotation simple à droite (vu au TD n°6) : le fils gauche (le pivot) monte
 * à la place de a, et a devient son fils droit.
 * Sert quand l'arbre penche trop à gauche. Renvoie la nouvelle racine.
 */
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

/*
 * Double rotation gauche (vu au TD n°6) : rotation droite du fils droit,
 * puis rotation gauche de a.
 * Sert quand a penche à droite mais que son fils droit penche à gauche.
 */
pArbre DoubleRotationGauche(pArbre a) {
    a->fd = RotationDroite(a->fd);
    return RotationGauche(a);
}

/*
 * Double rotation droite (vu au TD n°6) : rotation gauche du fils gauche,
 * puis rotation droite de a.
 * Sert quand a penche à gauche mais que son fils gauche penche à droite.
 */
pArbre DoubleRotationDroite(pArbre a) {
    a->fg = RotationGauche(a->fg);
    return RotationDroite(a);
}

/*
 * Choisit la rotation à faire selon l'équilibre de a et de son fils (vu au TD n°6).
 * Si l'équilibre est entre -1 et +1, l'arbre est déjà correct : on ne fait rien.
 */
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

/*
 * Insère une clé dans l'AVL et renvoie la nouvelle racine (vu au TD n°6).
 * h indique au noeud parent si la hauteur du sous-arbre a changé :
 *   h = 0 : la hauteur n'a pas changé, rien à mettre à jour plus haut ;
 *   h = 1 ou -1 : le sous-arbre a grandi d'un niveau.
 * Si la clé existe déjà, l'arbre n'est pas modifié.
 */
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

/*
 * Libère tout l'arbre avec un parcours postfixe (vu au TD n°4) :
 * d'abord le fils gauche, puis le fils droit, puis le noeud lui-même.
 * On doit finir par le noeud, car c'est lui qui contient l'adresse de ses fils.
 */
void libererArbre(pArbre a) {
    if (a != NULL) {
        libererArbre(a->fg);
        libererArbre(a->fd);
        free(a);
    }
}
