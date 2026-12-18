#pragma once
#include <stdio.h>
#include <stdlib.h>
#include "boissons.h"

typedef struct {

    int ventes[7][5];
    int jour;
} 

Stats;

void initialiserStats(Stats *stats);
void enregistrerVente(Stats *stats, int choix);
void bilanJour(Stats stats, Boisson boissons[]);
void bilanSemaine(Stats stats, Boisson boissons[]);
void cloturerJournee(Stats *stats);
