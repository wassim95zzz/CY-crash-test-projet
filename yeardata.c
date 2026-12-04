void traiterYearData(char *nomFichier) {

    StatistiquesAnnuelles stats[NB_ANNEES];
    int annee;

    calculerStatistiques(nomFichier, stats);

    printf("\n===== YEAR DATA =====\n");

    do {
        printf("\nEntrez une annee entre 2005 et 202 (0 pour quitter) : ");
        scanf("%d", &annee);

        if (annee == 0) {
            printf("Au revoir !\n");
        }
        else if (annee < 2005 || annee > 2024) {
            printf("Annee invalide.\n");
        }
        else {
            afficherStatistiques(stats[annee - 2005]);
        }

    } while (annee != 0);
}
