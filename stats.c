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
