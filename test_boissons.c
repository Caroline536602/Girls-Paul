/* test_boissons.c - tests du module Boissons
 * Compiler : gcc -Wall -Wextra -o test_boissons test_boissons.c boissons.c
 * approvisionner() se teste a la main (saisies invalides puis valides) avec un petit main :
 *   printf "abc\n-3\n2\n0\n0\n0\n1\n" | ./mon_programme                      */
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "boissons.h"

int main(void)
{
    Boisson b[NB_BOISSONS];

    initialiserBoissons(b);
    assert(strcmp(b[0].nom, "Cappuccino") == 0);
    assert(b[2].prix == 120);
    for (int i = 0; i < NB_BOISSONS; i++)
        assert(b[i].stock == 0);

    /* stock a 0 : rien de disponible */
    assert(verifierStock(b, 1) == 0);
    diminuerStock(b, 1);
    assert(b[0].stock == 0);                 /* pas de stock negatif */

    /* choix invalides */
    assert(verifierStock(b, 0) == 0);
    assert(verifierStock(b, 6) == 0);
    assert(verifierStock(b, -4) == 0);
    diminuerStock(b, 9);                     /* ne doit pas planter */

    /* stock et service */
    b[0].stock = 2;
    b[4].stock = 1;
    assert(verifierStock(b, 1) == 1);
    diminuerStock(b, 1);
    diminuerStock(b, 1);
    assert(b[0].stock == 0);
    assert(verifierStock(b, 1) == 0);
    assert(verifierStock(b, 5) == 1);

    afficherBoissons(b);

    printf("Tous les tests passent.\n");
    return 0;
}
