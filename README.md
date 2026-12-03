# Crash Tech

Projet de C (préING2, CY Tech) : statistiques sur les accidents de la route
à partir d'un fichier CSV.

## État d'avancement

| Partie | État |
|---|---|
| Lecture du fichier CSV (fgets + sscanf, vérification des lignes) | fait |
| Arbre AVL (fonctions des TD 4, 5 et 6) | fait |
| Mode YEAR_DATA (tableau statique, une case par année) | fait |
| Mode AGE_DATA (liste chaînée, pyramide des âges) | à faire |
| Mode CRASH_DATA (AVL + listes de véhicules et de victimes) | à faire |

## Compiler

```
make
```

Pour supprimer les fichiers créés par la compilation :

```
make clean
```

## Exécuter

```
./crashTech YEAR_DATA fichier.csv
```

Le programme demande une année entre 2005 et 2024, puis affiche le nombre
d'accidents et le nombre de personnes par gravité (indemnes, tués, blessés
graves, blessés légers). On tape `0` pour quitter.

## Organisation des fichiers

| Fichier | Rôle |
|---|---|
| `main.c` | Vérifie les arguments et lance le mode demandé |
| `outils.c/.h` | Arrêt sur erreur, saisie d'un nombre au clavier |
| `lecture.c/.h` | Ouverture du fichier et lecture d'une ligne |
| `avl.c/.h` | Arbre AVL |
| `mode_annee.c/.h` | Mode YEAR_DATA |

## Choix déjà faits

- Le fichier peut être mélangé : les lignes d'un même accident ne se suivent
  pas forcément. Pour ne compter chaque accident qu'une fois, on range sa clé
  (année * 100000000 + collision_id) dans un AVL temporaire.
- Une ligne mal formée arrête le programme avec un message qui donne son numéro.
