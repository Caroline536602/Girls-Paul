#include "interface.h"

#define NB 5

int saisirEntier(int min, int max) {
    int valeur, lu, c;
    do {
        printf("Saisie (%d a %d) : ", min, max);
        lu = scanf("%d", &valeur);
        if (lu == EOF) exit(EXIT_FAILURE);
        while ((c = getchar()) != '\n' && c != EOF);
    } while(lu !=1 || valeur < min || valeur > max); 
    return valeur;
}
void afficheMenu(Boisson boisson[]) {
    for (int i = 0; i < NB; i++) {
        if(boissons[i].stock > 0)
            printf("%d. %s : %d centimes\n", i + 1, boissons[i].nom, boissons[i].prix);
    }
    printf("0. Retour\n");
}
int verifierCode(int code) {
    printf("Code proprietaire\n");
    return saisirEntier(0, 9999) == code;
}
void effectuerVente(Caisse *caisse, Boisson boissons[], Stats *stats) {
    afficherMenu(boissons);
    int choix = saisirEntier(0, NB) - 1;
    if (choix < 0) return;
    if (boissons[choix].stock <= 0) {
        printf("Boisson indisponible\n");
        return;
    }
    int paye = encaisser(caisse, boissons[choix].prix);
    if (paye < boissons[choix].prix) return;
    if (!rendreMonnaie(caisse, paye - boissons[choix].prix)) {
        printf("Monnaie impossible, remboursement\n");
        rendreMonnaie(caisse, paye);
        return;
    }
    boissons[choix].stock--;
    enregistrerVente(stats, choix);
    printf("Voici votre %s !\n", boissons[choix].nom);

}
static void approvisionner(Boisson boissons[]) {
    for (int i = 0; i < NB; i ++) {
        printf("Stock de %s\n", boissons[i].nom);
        boissons[i].stock = saisirEntier(0, 100);

    }
}
int menuProprietaire(Caisse *caisse, Boisson boisson[], Stats *stats, int code) {
    if(!verifierCode(code)) {
        printf("Code incorrect\n");
        return0;
    }
    printf("1. Approvisionner\n2. Cloturer la journee\n");
    printf("3.  Bilan de la semaine\n4. Arreter\n5.Etat de la caisse\n");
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
    Boisson boissons[NB] = {
        {"Capuccino", 80, 0}, {"Expresso", 70, 0}, {"Chocolat", 120, 0}, {"The citron", 110, 0}, {"Protage", 180, 0}
    };
    Caisse caisse;
    Stats stats;
    int fin = 0;

    initialiserCaisse(&caisse);
    initialiserStats(&sats);
    approvisionner(boissons);
    printf("Choisissez le code proprietaire\n");
    int code = saisirEntier(0, 9999);

    while (!fin) {
        printf("\n1. Commander\n8. Etat de la caisse\n9. Proprietaire\n");
        int choix = saisirEntier(1, 9);
        if (choix == 1) effectuerVente(&caisse, boissons, &stats);
        else if (choix == 8) {
            fin = menuProprietaire(&caisse, boissons, &sats, code);
        }
    }
}