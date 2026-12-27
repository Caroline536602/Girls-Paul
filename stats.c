// Responsable : Paul Gomez

#include <stdio.h>
#include "stats.h"

void initialiserStats(Stats *stats)
{
    stats->jour = 0;

    for (int j = 0; j < 7; j++) {
        for (int i = 0; i < 5; i++) {
            stats->ventes[j][i] = 0;
        }
    }
}

void enregistrerVente(Stats *stats, int choix)
{
    if (choix >= 1 && choix <= 5) {
        stats->ventes[stats->jour][choix - 1]++;
    }
}

void bilanJour(Stats stats, Boisson boissons[])
{
    int total = 0;

    printf("\nBilan du jour %d\n", stats.jour + 1);

    for (int i = 0; i < 5; i++) {
        int quantite = stats.ventes[stats.jour][i];
        int recette = quantite * boissons[i].prix;

        total = total + recette;

        printf("%s : %d vente(s), %d,%02d EUR\n",
               boissons[i].nom, quantite,
               recette / 100, recette % 100);
    }

    printf("Recette du jour : %d,%02d EUR\n",
           total / 100, total % 100);
}

void bilanSemaine(Stats stats, Boisson boissons[])
{
    int total = 0;

    printf("\nBilan de la semaine\n");

    for (int i = 0; i < 5; i++) {
        int quantite = 0;

        for (int j = 0; j < 7; j++) {
            quantite = quantite + stats.ventes[j][i];
        }

        int recette = quantite * boissons[i].prix;

        total = total + recette;

        printf("%s : %d vente(s), %d,%02d EUR\n",
               boissons[i].nom, quantite,
               recette / 100, recette % 100);
    }

    printf("Recette de la semaine : %d,%02d EUR\n",
           total / 100, total % 100);
}

void cloturerJournee(Stats *stats)
{
    if (stats->jour == 6) {
        initialiserStats(stats);
    } else {
        stats->jour++;
    }
}
