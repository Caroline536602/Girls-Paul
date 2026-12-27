
#pragma once

#include <stdio.h>
#include <stdlib.h>
#include "caisse.h"
#include "boissons.h"
#include "stats.h"

void afficherMenu(Boisson boissons[]);
int saisirEntier(int min, int max);
int verifierCode(int code);
void effectuerVente(Caisse *caisse, Boisson boissons[], Stats *stats);
int menuProprietaire(Caisse *caisse, Boisson boissons[], Stats *stats, int code);
void lancerDistributeur(void);

