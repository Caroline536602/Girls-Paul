#pragma once
#include <stdio.h>
#include <stdlib.h>

#define NB_BOISSONS 5

typedef struct {
    char nom[30];
    int prix;
    int stock;
} Boisson;


void initialiserBoissons(Boisson boissons[]);


void afficherBoissons(Boisson boissons[]);


int verifierStock(Boisson boissons[], int choix);


void diminuerStock(Boisson boissons[], int choix);


void approvisionner(Boisson boissons[]);
