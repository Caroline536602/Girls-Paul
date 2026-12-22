/* Module Caisse - Responsable : Alice */
#include "caisse.h"
void initialiserCaisse(Caisse *caisse)
{
for (int i = 0; i < 6; i++)
caisse->pieces[i] = 0;
}
void afficherCaisse(Caisse caisse)
{
int valeurs[6] = {200, 100, 50, 20, 10, 5}; /* en centimes */
int total = 0;
for (int i = 0; i < 6; i++) {
printf("%d.%02d EUR : %d piece(s)\n",
valeurs[i] / 100, valeurs[i] % 100, caisse.pieces[i]);
total += valeurs[i] * caisse.pieces[i];
}
printf("Total : %d.%02d EUR\n", total / 100, total % 100);}
