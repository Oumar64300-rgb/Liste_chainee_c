#include <stdio.h>

#include "liste.h"

int main(void)
{
    const char *fichier_sauvegarde = "donnees.bin";

    ListeGestion ma_liste;
    initialiser_liste(&ma_liste);

    ajouter_element(&ma_liste, 101, "Pomme", 12.4f);
    ajouter_element(&ma_liste, 102, "Banane", 88.0f);
    ajouter_element(&ma_liste, 103, "Cerise", 45.2f);

    printf("--- LISTE INITIALE ---");
    afficher_liste(&ma_liste);

    // sauvegarde dans le fichier binaire
    if (!sauvegarder_binaire(&ma_liste, fichier_sauvegarde)) {
        liberer_liste(&ma_liste);
        return 1;
    }

    liberer_liste(&ma_liste);
    printf("\n--- LISTE APRÈS LIBÉRATION MÉMOIRE ---\n");
    afficher_liste(&ma_liste);

    // rechargement depuis le fichier binaire
    if (!charger_binaire(&ma_liste, fichier_sauvegarde)) {
        liberer_liste(&ma_liste);
        return 1;
    }

    printf("\n--- LISTE RESTAURÉE ---");
    afficher_liste(&ma_liste);

    liberer_liste(&ma_liste);
    return 0;
}
