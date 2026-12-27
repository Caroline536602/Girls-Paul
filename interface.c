#include "interface.h"

int saisirEntier(int min, int max) {
    int valeur, lu, c;
    do {
        printf("Saisie (%d a %d) : ", min, max);
        lu = scanf("%d", &valeur);
        if (lu == EOF) exit(0);
        while ((c = getchar()) != '\n' && c != EOF);
    } while (lu != 1 || valeur < min || valeur > max);
    return valeur;
}

void afficherMenu(Boisson boissons[]) {
    afficherBoissons(boissons);
    printf("0. Retour\n");
}

int verifierCode(int code) {
    printf("Code proprietaire\n");
    return saisirEntier(0, 9999) == code;
}

void effectuerVente(Caisse *caisse, Boisson boissons[], Stats *stats) {
    afficherMenu(boissons);
    int choix = saisirEntier(0, NB_BOISSONS);
    if (choix == 0) return;
    if (!verifierStock(boissons, choix)) {
        printf("Boisson indisponible\n");
        return;
    }
    Caisse avant = *caisse;
    int prix = boissons[choix - 1].prix;
    int paye = encaisser(caisse, prix);
    if (paye < prix || !rendreMonnaie(caisse, paye - prix)) {
        int pieces[6];
        for (int i = 0; i < 6; i++)
            pieces[i] = caisse->pieces[i] - avant.pieces[i];
        rembourser(pieces);
        *caisse = avant;
        printf("Vente annulee\n");
        return;
    }
    diminuerStock(boissons, choix);
    enregistrerVente(stats, choix);
    printf("Voici votre %s !\n", boissons[choix - 1].nom);
}

int menuProprietaire(Caisse *caisse, Boisson boissons[], Stats *stats, int code) {
    if (!verifierCode(code)) {
        printf("Code incorrect\n");
        return 0;
    }
    printf("1. Approvisionner\n2. Cloturer la journee\n");
    printf("3. Bilan semaine\n4. Arreter\n5. Etat de la caisse\n");
    switch (saisirEntier(1, 5)) {
        case 1: approvisionner(boissons); break;
        case 2: bilanJour(*stats, boissons); cloturerJournee(stats); break;
        case 3: bilanSemaine(*stats, boissons); break;
        case 4: return 1;
        case 5: afficherCaisse(*caisse); break;
    }
    return 0;
}

void lancerDistributeur(void) {
    Boisson boissons[NB_BOISSONS];
    Caisse caisse;
    Stats stats;
    int fin = 0;
    initialiserBoissons(boissons);
    initialiserCaisse(&caisse);
    initialiserStats(&stats);
    approvisionner(boissons);
    printf("Choisissez le code proprietaire\n");
    int code = saisirEntier(0, 9999);
    while (!fin) {
        printf("\n1. Commander\n8. Etat de la caisse\n9. Proprietaire\n");
        int choix = saisirEntier(1, 9);
        if (choix == 1) effectuerVente(&caisse, boissons, &stats);
        else if (choix == 8) afficherCaisse(caisse);
        else if (choix == 9) fin = menuProprietaire(&caisse, boissons, &stats, code);
        else printf("Choix invalide\n");
    }
}
}
