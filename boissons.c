/* boissons.c - Module 2 : Boissons */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boissons.h"

#define MAX_AJOUT 100   /* quantite maximale acceptee en une saisie */

/* Fonction interne : lit un entier entre min et max, redemande tant que la saisie est invalide.
 * Renvoie min si l'entree est fermee (Ctrl+D), pour ne jamais boucler a l'infini. */
static int lireEntier(const char *invite, int min, int max)
{
    char ligne[64];
    char *fin;

    while (1) {
        printf("%s", invite);
        if (fgets(ligne, sizeof ligne, stdin) == NULL)
            return min;
        long v = strtol(ligne, &fin, 10);
        if (fin != ligne && (*fin == '\n' || *fin == '\0') && v >= min && v <= max)
            return (int)v;
        printf("Saisie invalide : entrez un entier entre %d et %d.\n", min, max);
    }
}

void initialiserBoissons(Boisson boissons[])
{
    const char noms[NB_BOISSONS][30] =
        {"Cappuccino", "Expresso", "Chocolat", "The citron", "Potage"};
    const int prix[NB_BOISSONS] = {80, 70, 120, 110, 180};

    for (int i = 0; i < NB_BOISSONS; i++) {
        strcpy(boissons[i].nom, noms[i]);
        boissons[i].prix  = prix[i];
        boissons[i].stock = 0;
    }
}

void afficherBoissons(Boisson boissons[])
{
    int dispo = 0;

    printf("--- Boissons disponibles ---\n");
    for (int i = 0; i < NB_BOISSONS; i++) {
        if (boissons[i].stock > 0) {
            printf("  %d. %-12s %d,%02d EUR\n",
                   i + 1, boissons[i].nom,
                   boissons[i].prix / 100, boissons[i].prix % 100);
            dispo++;
        }
    }
    if (dispo == 0)
        printf("  Aucune boisson disponible.\n");
}

int verifierStock(Boisson boissons[], int choix)
{
    if (choix < 1 || choix > NB_BOISSONS)
        return 0;
    return boissons[choix - 1].stock > 0;
}

void diminuerStock(Boisson boissons[], int choix)
{
    if (verifierStock(boissons, choix))
        boissons[choix - 1].stock--;
}

void approvisionner(Boisson boissons[])
{
    char invite[100];

    printf("--- Approvisionnement ---\n");
    for (int i = 0; i < NB_BOISSONS; i++) {
        snprintf(invite, sizeof invite,
                 "%s (stock actuel : %d) - portions a ajouter (0 a %d) : ",
                 boissons[i].nom, boissons[i].stock, MAX_AJOUT);
        boissons[i].stock += lireEntier(invite, 0, MAX_AJOUT);
    }
}
