#include "boissons.h"

void initialiserBoissons(Boisson boissons[])
{
    Boisson catalogue[5] = {
        {"Cappuccino", 80, 0},
        {"Expresso", 70, 0},
        {"Chocolat", 120, 0},
        {"The citron", 110, 0},
        {"Potage", 180, 0}
    };

    for (int i = 0; i < 5; i++) {
        boissons[i] = catalogue[i];
    }
}

void afficherBoissons(Boisson boissons[])
{
    int nbDispo = 0;

    for (int i = 0; i < 5; i++) {
        if (boissons[i].stock > 0) {
            printf("%d. %s : %d,%02d EUR\n",
                   i + 1,
                   boissons[i].nom,
                   boissons[i].prix / 100,
                   boissons[i].prix % 100);
            nbDispo++;
        }
    }

    if (nbDispo == 0) {
        printf("Aucune boisson disponible.\n");
    }
}

int verifierStock(Boisson boissons[], int choix)
{
    if (choix < 1 || choix > 5) {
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
        boissons[choix - 1].stock--;
    }
}

void approvisionner(Boisson boissons[])
{
    int quantite;
    int valide;
    char c;

    for (int i = 0; i < 5; i++) {
        do {
            printf("%s - Quantite a ajouter (0 a 100) : ",
                   boissons[i].nom);

            quantite = 0;
            valide = 1;

            if (scanf(" %c", &c) != 1) {
                return;
            }

            while (c != '\n') {
                if (c >= '0' && c <= '9' && valide == 1) {
                    quantite = quantite * 10 + c - '0';

                    if (quantite > 100) {
                        valide = 0;
                    }
                } else {
                    valide = 0;
                }

                if (scanf("%c", &c) != 1) {
                    return;
                }
            }

            if (valide == 0) {
                printf("Saisie invalide.\n");
            }

        } while (valide == 0);

        boissons[i].stock = boissons[i].stock + quantite;
    }
}
