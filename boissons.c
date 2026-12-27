#include <stdio.h>
#include <string.h>
#include "boissons.h"

void initialiserBoissons(Boisson boissons[])
{
    strcpy(boissons[0].nom, "Cappuccino");
    boissons[0].prix = 80;
    boissons[0].stock = 0;

    strcpy(boissons[1].nom, "Expresso");
    boissons[1].prix = 70;
    boissons[1].stock = 0;

    strcpy(boissons[2].nom, "Chocolat");
    boissons[2].prix = 120;
    boissons[2].stock = 0;

    strcpy(boissons[3].nom, "The citron");
    boissons[3].prix = 110;
    boissons[3].stock = 0;

    strcpy(boissons[4].nom, "Potage");
    boissons[4].prix = 180;
    boissons[4].stock = 0;
}

void afficherBoissons(Boisson boissons[])
{
    int i;
    int nbDispo = 0;

    printf("--- Boissons disponibles ---\n");
    for (i = 0; i < NB_BOISSONS; i++) {
        if (boissons[i].stock > 0) {
            printf("%d. %s : %d,%02d EUR\n", i + 1, boissons[i].nom,
                   boissons[i].prix / 100, boissons[i].prix % 100);
            nbDispo = nbDispo + 1;
        }
    }
    if (nbDispo == 0) {
        printf("Aucune boisson disponible.\n");
    }
}

int verifierStock(Boisson boissons[], int choix)
{
    if (choix < 1 || choix > NB_BOISSONS) {
        return 0;
    }
    if (boissons[choix - 1].stock > 0) {
        return 1;
    }
    return 0;
}

void diminuerStock(Boisson boissons[], int choix)
{
    if (verifierStock(boissons, choix) == 1) {
        boissons[choix - 1].stock = boissons[choix - 1].stock - 1;
    }
}

void approvisionner(Boisson boissons[])
{
    int i;
    int quantite;
    int resultat;
    int c;

    printf("--- Approvisionnement ---\n");
    for (i = 0; i < NB_BOISSONS; i++) {
        do {
            printf("%s (stock actuel : %d) - combien en ajouter (0 a 100) ? ",
                   boissons[i].nom, boissons[i].stock);
            resultat = scanf("%d", &quantite);

            do {
                c = getchar();
            } while (c != '\n' && c != EOF);

            if (resultat == EOF) {
                return;   
            }
            if (resultat != 1 || quantite < 0 || quantite > 100) {
                printf("Saisie invalide, recommencez.\n");
            }
        } while (resultat != 1 || quantite < 0 || quantite > 100);

        boissons[i].stock = boissons[i].stock + quantite;
    }
}

