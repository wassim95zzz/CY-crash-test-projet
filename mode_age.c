#include <stdio.h>
#include <stdlib.h>
#include "mode_age.h"
#include "outils.h"

#define VUE_GENRE 1
#define VUE_TYPE 2
#define LARGEUR_BARRE 20

ChainonAge *creationChainonAge(unsigned char age) {
    ChainonAge *nouveau = malloc(sizeof(ChainonAge));
    int t;
    int g;

    if (nouveau == NULL) {
        arreterErreur("memoire insuffisante (creation d'un chainon d'age)");
    }
    nouveau->suivant = NULL;
    nouveau->age = age;
    for (t = 0; t < NB_TYPES; t++) {
        for (g = 0; g < NB_GENRES; g++) {
            nouveau->compteur[t][g] = 0;
        }
    }
    return nouveau;
}

ChainonAge *rechercheAge(ChainonAge *pliste, unsigned char age) {
    ChainonAge *courant = pliste;

    while (courant != NULL) {
        if (courant->age == age) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

/* insertion dans la liste triee par age croissant (TD1) */
ChainonAge *insertCroissant(ChainonAge *pliste, unsigned char age) {
    ChainonAge *nouveau = creationChainonAge(age);
    ChainonAge *courant = pliste;

    if (pliste == NULL || age < pliste->age) {
        nouveau->suivant = pliste;
        return nouveau;
    }

    while (courant->suivant != NULL && courant->suivant->age < age) {
        courant = courant->suivant;
    }
    /* dans cet ordre, sinon on perd la suite de la liste */
    nouveau->suivant = courant->suivant;
    courant->suivant = nouveau;
    return pliste;
}

/* age inconnu : compte a part ; sinon +1 dans compteur[type][genre] du chainon de cet age */
ChainonAge *remplirListeAges(char *nomFichier, unsigned int *nbAgeInconnu) {
    FILE *fichier = ouvrirFichier(nomFichier);
    Ligne ligne;
    int numero = 1;
    ChainonAge *liste = NULL;
    ChainonAge *chainon;
    unsigned char age;

    *nbAgeInconnu = 0;
    while (lireLigne(fichier, &ligne, &numero) == 1) {
        age = calculerAge(ligne.annee, ligne.anneeNaissance);
        if (age == AGE_INCONNU) {
            *nbAgeInconnu = *nbAgeInconnu + 1;
        } else {

            chainon = rechercheAge(liste, age);
            if (chainon == NULL) {
                liste = insertCroissant(liste, age);
                chainon = rechercheAge(liste, age);
            }
            chainon->compteur[ligne.typeUsager][ligne.genre]++;
        }
    }
    fclose(fichier);
    return liste;
}

/* 0 veut dire "tous" : on additionne les cases qui passent le filtre */
unsigned int compterChainon(ChainonAge *chainon, int type, int genre) {
    unsigned int nombre = 0;
    int t;
    int g;

    for (t = 0; t < NB_TYPES; t++) {
        for (g = 0; g < NB_GENRES; g++) {
            if ((type == 0 || type == t) && (genre == 0 || genre == g)) {
                nombre = nombre + chainon->compteur[t][g];
            }
        }
    }
    return nombre;
}

int nombreColonnes(int vue) {
    if (vue == VUE_GENRE) {
        return 2;
    }
    return 3;
}

char *titreColonne(int vue, int colonne) {
    if (vue == VUE_GENRE) {
        if (colonne == 1) {
            return "Hommes";
        }
        return "Femmes";
    }
    if (colonne == 1) {
        return "Conducteurs";
    }
    if (colonne == 2) {
        return "Passagers";
    }
    return "Pietons";
}

/* en vue genre la colonne est le genre et le filtre le type ; en vue type, l'inverse */
unsigned int compterCase(ChainonAge *chainon, int vue, int colonne, int filtre) {
    if (vue == VUE_GENRE) {
        return compterChainon(chainon, filtre, colonne);
    }
    return compterChainon(chainon, colonne, filtre);
}

unsigned int compterLigne(ChainonAge *chainon, int vue, int filtre) {
    unsigned int nombre = 0;
    int colonne;

    for (colonne = 1; colonne <= nombreColonnes(vue); colonne++) {
        nombre = nombre + compterCase(chainon, vue, colonne, filtre);
    }
    return nombre;
}

void calculerTotaux(ChainonAge *pliste, int vue, int filtre,
                    unsigned int *total, unsigned int *plusGrand) {
    ChainonAge *courant = pliste;
    unsigned int nombre;
    int colonne;

    *total = 0;
    *plusGrand = 0;
    while (courant != NULL) {
        for (colonne = 1; colonne <= nombreColonnes(vue); colonne++) {
            nombre = compterCase(courant, vue, colonne, filtre);
            *total = *total + nombre;
            if (nombre > *plusGrand) {
                *plusGrand = nombre;
            }
        }
        courant = courant->suivant;
    }
}

/* la plus grande case a LARGEUR_BARRE #, on multiplie avant de diviser */
void afficherBarre(unsigned int nombre, unsigned int plusGrand) {
    unsigned int longueur = nombre * LARGEUR_BARRE / plusGrand;
    unsigned int i;

    for (i = 0; i < LARGEUR_BARRE; i++) {
        if (i < longueur) {
            printf("#");
        } else {
            printf(" ");
        }
    }
}

void afficherEnTete(int vue, int filtre, unsigned int total) {
    int colonne;

    printf("\n===== Pyramide des ages =====\n");
    if (filtre != 0 && vue == VUE_GENRE) {
        printf("Filtre : %s uniquement\n", texteTypeUsager(filtre));
    }
    if (filtre != 0 && vue == VUE_TYPE) {
        printf("Filtre : genre %s uniquement\n", texteGenre(filtre));
    }
    printf("Personnes prises en compte : %u\n", total);
    printf("Chaque pourcentage est calcule par rapport a ce total.\n\n");

    printf("   Age  |");
    for (colonne = 1; colonne <= nombreColonnes(vue); colonne++) {

        printf(" %-28s|", titreColonne(vue, colonne));
    }
    printf("\n");
}

void afficherLigneAge(ChainonAge *chainon, int vue, int filtre,
                      unsigned int total, unsigned int plusGrand) {
    unsigned int nombre;
    int colonne;

    printf("%3d ans |", chainon->age);
    for (colonne = 1; colonne <= nombreColonnes(vue); colonne++) {
        nombre = compterCase(chainon, vue, colonne, filtre);

        /* 100.0 pour forcer un calcul a virgule */
        printf(" %6.2f%% ", 100.0 * nombre / total);
        afficherBarre(nombre, plusGrand);
        printf("|");
    }
    printf("\n");
}

void afficherPyramide(ChainonAge *pliste, int vue, int filtre) {
    ChainonAge *courant = pliste;
    unsigned int total;
    unsigned int plusGrand;

    calculerTotaux(pliste, vue, filtre, &total, &plusGrand);

    /* evite la division par zero dans les pourcentages */
    if (total == 0) {
        printf("\nAucune personne ne correspond a ce filtre.\n\n");
        return;
    }
    afficherEnTete(vue, filtre, total);
    while (courant != NULL) {

        if (compterLigne(courant, vue, filtre) > 0) {
            afficherLigneAge(courant, vue, filtre, total, plusGrand);
        }
        courant = courant->suivant;
    }
    printf("\n");
}

void menuAges(ChainonAge *pliste) {
    int vue;
    int filtre;

    do {
        printf("1 - Pyramide par genre (hommes / femmes)\n");
        printf("2 - Pyramide par type d'usager (conducteurs / passagers / pietons)\n");
        printf("0 - Quitter\n");
        vue = lireEntier("Votre choix : ", 0, 2);
        if (vue == VUE_GENRE) {
            filtre = lireEntier("Filtre (0 tous, 1 conducteurs, 2 passagers, 3 pietons) : ", 0, 3);
            afficherPyramide(pliste, vue, filtre);
        } else if (vue == VUE_TYPE) {
            filtre = lireEntier("Filtre (0 tous, 1 hommes, 2 femmes) : ", 0, 2);
            afficherPyramide(pliste, vue, filtre);
        }
    } while (vue != 0);
}

void libererListeAges(ChainonAge *pliste) {
    ChainonAge *suivant;

    while (pliste != NULL) {
        suivant = pliste->suivant;
        free(pliste);
        pliste = suivant;
    }
}

void traiterModeAge(char *nomFichier) {
    ChainonAge *liste;
    unsigned int nbAgeInconnu;

    printf("Lecture du fichier en cours...\n");
    liste = remplirListeAges(nomFichier, &nbAgeInconnu);
    printf("Lecture terminee.\n");
    printf("Personnes d'age inconnu, exclues de la pyramide : %u\n\n", nbAgeInconnu);
    menuAges(liste);
    libererListeAges(liste);
    printf("Au revoir.\n");
}
