
#pragma once //
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pieces[6];

} Caisse;

void initialiserCaisse(Caisse *caisse);
void afficherCaisse(Caisse caisse);
int encaisser(Caisse *caisse, int prix);
int rendreMonnaie(Caisse *caisse, int montant);
void rembourser(int pieces[]);
