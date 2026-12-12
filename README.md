# Crash Tech

Programme en C qui affiche des statistiques sur les accidents de la route
survenus en France entre 2005 et 2024, à partir d'un fichier CSV
(une ligne = une personne impliquée dans un accident).

Projet de pré-ING2, CY Tech, 2026-2027.

## Compiler

Il faut `gcc` et `make`.

```
make
```

Cette commande crée l'exécutable `crashTech`.

Pour supprimer les fichiers créés par la compilation :

```
make clean
```

## Exécuter

```
./crashTech MODE fichier.csv
```

`MODE` vaut `YEAR_DATA`, `AGE_DATA` ou `CRASH_DATA`. Les deux arguments sont obligatoires.

Exemples :

```
./crashTech YEAR_DATA data.csv
./crashTech AGE_DATA data.csv
./crashTech CRASH_DATA data.csv
```

Le programme lit d'abord tout le fichier (quelques secondes pour le fichier
complet), puis affiche un menu.

## Utiliser

### YEAR_DATA : statistiques par année

Le programme demande une année entre 2005 et 2024 et affiche le nombre
d'accidents, le nombre de personnes impliquées et leur répartition par gravité
(indemnes, tués, blessés graves, blessés légers, gravité inconnue).
On peut consulter autant d'années qu'on veut. Taper `0` pour quitter.

### AGE_DATA : pyramide des âges

Le menu propose deux vues :

- `1` : par genre (colonnes Hommes et Femmes) ;
- `2` : par type d'usager (colonnes Conducteurs, Passagers, Piétons) ;
- `0` : quitter.

Le programme demande ensuite un filtre sur l'autre information :

- vue par genre : filtre sur le type d'usager (`0` tous, `1` conducteurs,
  `2` passagers, `3` piétons) ;
- vue par type d'usager : filtre sur le genre (`0` tous, `1` hommes, `2` femmes).

Exemple, répartition par âge des femmes piétonnes : vue `1` et filtre `3`
(colonne Femmes), ou vue `2` et filtre `2` (colonne Piétons).

Chaque ligne de la pyramide correspond à un âge. Le pourcentage est calculé
par rapport au nombre total de personnes affichées, indiqué au-dessus du tableau.

### CRASH_DATA : détail d'un accident

Le programme demande l'année puis l'identifiant de l'accident
(`8` ou `00000008`, les deux fonctionnent). Il affiche les véhicules impliqués
et, pour chaque véhicule, ses victimes avec leur âge, leur genre, leur type
d'usager, la gravité et le type de trajet. Si l'accident n'existe pas, le
programme l'indique. Taper `0` à la place de l'année pour quitter.

## Format du fichier de données

Fichier texte, une ligne d'en-tête puis 9 colonnes séparées par des points-virgules :

```
year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose
2005;00000001;1;1;1;4;1;1976;1
```

## Organisation du code

| Fichier | Rôle |
|---|---|
| `main.c` | Vérifie les arguments et lance le mode demandé |
| `outils.c/.h` | Arrêt sur erreur, saisie d'un nombre, textes des codes |
| `lecture.c/.h` | Ouverture du fichier, lecture et contrôle d'une ligne, calcul de l'âge et de la clé |
| `vehicules.c/.h` | Listes chaînées des véhicules et des victimes |
| `avl.c/.h` | Arbre AVL des accidents |
| `mode_annee.c/.h` | Mode YEAR_DATA (tableau statique de 20 cases) |
| `mode_age.c/.h` | Mode AGE_DATA (liste chaînée, un chaînon par âge) |
| `mode_accident.c/.h` | Mode CRASH_DATA (AVL, listes de véhicules, listes de victimes) |

## Choix réalisés

- **Compter les accidents (YEAR_DATA).** Les lignes d'un même accident ne se
  suivent pas forcément dans le fichier. Pour ne compter chaque accident qu'une
  fois, les clés déjà rencontrées sont rangées dans un AVL temporaire, libéré à
  la fin de la lecture. Les statistiques, elles, sont dans le tableau statique.
- **Clé d'un accident.** `annee * 100000000 + collision_id`, dans un `long long`.
- **Type de trajet (CRASH_DATA).** Il peut différer entre les occupants d'un
  même véhicule : il est donc conservé et affiché pour chaque victime.
- **Valeurs inconnues.** Un code absent ou inattendu (0, -1, autre) est rangé
  dans la catégorie « inconnu ». Le programme ne s'arrête pas.
- **Âge.** Âge = année de l'accident - année de naissance. Si l'année de
  naissance vaut 0000, ou si l'âge obtenu est négatif ou supérieur à 150,
  l'âge est inconnu : la personne n'entre pas dans la pyramide (leur nombre est
  affiché) et CRASH_DATA affiche « age inconnu ».
- **Mémoire.** Les structures créées en très grand nombre utilisent des
  `unsigned char` (1 octet) pour l'âge, le genre, la gravité, le type d'usager
  et le trajet. Toute la mémoire allouée est libérée avant la fin normale du programme.

## Erreurs

Le programme s'arrête avec un message explicite dans les cas suivants :
mauvais nombre d'arguments, mode inconnu, fichier introuvable ou vide,
ligne qui n'a pas 9 colonnes (le numéro de la ligne est indiqué),
année hors de 2005-2024, mémoire insuffisante.

## Limitations

- Une ligne mal formée arrête le programme : elle n'est pas ignorée.
- Les années en dehors de 2005-2024 ne sont pas acceptées.
- Dans CRASH_DATA, les véhicules et les victimes s'affichent dans l'ordre du
  fichier. Entre un fichier trié et un fichier mélangé, le contenu affiché est
  le même mais l'ordre peut changer.
- Dans la pyramide, une personne dont le genre est inconnu n'apparaît pas dans
  la vue par genre, et une personne dont le type est inconnu n'apparaît pas
  dans la vue par type.
- L'identifiant d'un véhicule est limité à 7 caractères.
- Le mode CRASH_DATA garde tout le fichier en mémoire : de l'ordre de 200 Mo
  pour le fichier complet.
- Les textes affichés sont sans accents, pour s'afficher correctement dans tous les terminaux.
- Aucun bonus n'a été réalisé.

## Valeurs de contrôle

| Fichier | Résultat attendu |
|---|---|
| `cy_crash_tech_small_sorted.csv` et `small_shuffled` | 2005 : 10 accidents, 8 indemnes, 1 tué, 9 blessés graves, 7 blessés légers |
| `cy_crash_tech_small2_sorted.csv` et `small2_shuffled` | 1 accident par année de 2005 à 2024 |
| Fichier complet | 2005 : 87 026 accidents, 5 543 tués ; 2024 : 54 402 accidents, 3 432 tués |
