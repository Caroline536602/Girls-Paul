/* Module Caisse - Responsable : Alice */
#include "caisse.h"

/* Valeur en centimes de la piece numero i */
static int valeur(int i)
{
    int valeurs[6] = {200, 100, 50, 20, 10, 5};
    return valeurs[i];
}

void initialiserCaisse(Caisse *caisse)
{
    for (int i = 0; i < 6; i++)
        caisse->pieces[i] = 0;
}

void afficherCaisse(Caisse caisse)
{
    int total = 0;

    for (int i = 0; i < 6; i++) {
        printf("%d.%02d EUR : %d piece(s)\n",
               valeur(i) / 100, valeur(i) % 100, caisse.pieces[i]);
        total += valeur(i) * caisse.pieces[i];
    }
    printf("Total : %d.%02d EUR\n", total / 100, total % 100);
}

/* Demande les pieces une par une. Retourne la somme payee. */
int encaisser(Caisse *caisse, int prix)
{
    int paye = 0;
    char ligne[50];

    while (paye < prix) {
        int piece, trouve = 0;
        char reste;

        printf("Reste %d centimes. Piece (200, 100, 50, 20, 10, 5 ou 0 pour annuler) : ",
               prix - paye);
        if (fgets(ligne, sizeof ligne, stdin) == NULL)
            break;
        if (ligne[0] == '\n')
            continue;
        if (sscanf(ligne, "%d %c", &piece, &reste) != 1) {
            printf("Saisie invalide\n");
            continue;
        }
        if (piece == 0)
            break;
        for (int i = 0; i < 6; i++) {
            if (piece == valeur(i)) {
                caisse->pieces[i]++;
                paye += piece;
                trouve = 1;
            }
        }
        if (!trouve)
            printf("Piece refusee\n");
    }
    return paye;
}

/* Retourne 1 si la monnaie est rendue, 0 si c'est impossible */
int rendreMonnaie(Caisse *caisse, int montant)
{
    int rendu[6] = {0};

    for (int i = 0; i < 6; i++) {
        while (montant >= valeur(i) && rendu[i] < caisse->pieces[i]) {
            montant -= valeur(i);
            rendu[i]++;
        }
    }
    if (montant != 0)
        return 0;

    for (int i = 0; i < 6; i++) {
        caisse->pieces[i] -= rendu[i];
        if (rendu[i] > 0)
            printf("Rendu : %d x %d centimes\n", rendu[i], valeur(i));
    }
    return 1;
}

/* Affiche les pieces redonnees au client */
void rembourser(int pieces[])
{
    for (int i = 0; i < 6; i++)
        if (pieces[i] > 0)
            printf("Rembourse : %d x %d centimes\n", pieces[i], valeur(i));
}