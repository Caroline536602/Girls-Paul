/* boissons.h - Module 2 : Boissons
 * Responsable : (ton nom)
 *
 * Convention : 'choix' = numero affiche dans le menu, de 1 a NB_BOISSONS
 * (1 cappuccino, 2 expresso, 3 chocolat, 4 the citron, 5 potage).
 * Prix en CENTIMES. */

#pragma once
#include <stdio.h>
#include <stdlib.h>

#define NB_BOISSONS 5   /* AJOUT par rapport a la version du jalon 1 */

typedef struct {
    char nom[30];
    int prix;
    int stock;
} Boisson;

/* Remplit le catalogue : noms et prix du sujet, stocks a 0.
 * Pour saisir les stocks de depart : appeler ensuite approvisionner(). */
void initialiserBoissons(Boisson boissons[]);

/* Affiche les boissons DISPONIBLES (stock > 0) avec leur numero et leur prix. */
void afficherBoissons(Boisson boissons[]);

/* Renvoie 1 si 'choix' est valide (1..NB_BOISSONS) et que le stock est > 0, sinon 0. */
int verifierStock(Boisson boissons[], int choix);

/* Retire 1 au stock de la boisson 'choix' (sans effet si choix invalide ou stock a 0).
 * A appeler SEULEMENT apres un paiement reussi. */
void diminuerStock(Boisson boissons[], int choix);

/* Demande, boisson par boisson, combien de portions ajouter (saisie controlee). */
void approvisionner(Boisson boissons[]);
