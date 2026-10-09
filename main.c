#include <stdio.h>

#include "liste.h"

int main(void)
{
    const char *fichier_sauvegarde = "donnees.bin";

    /* 1. Création de la liste initiale */
    ListeGestion ma_liste;
    initialiser_liste(&ma_liste);

    ajouter_element(&ma_liste, 101, "ABS_Module", 12.4f);
    ajouter_element(&ma_liste, 102, "Radar_LiDAR", 88.0f);
    ajouter_element(&ma_liste, 103, "Camera_Frontale", 45.2f);

    printf("--- LISTE INITIALE ---");
    afficher_liste(&ma_liste);

    /* 2. Sauvegarde dans un fichier binaire */
    if (!sauvegarder_binaire(&ma_liste, fichier_sauvegarde)) {
        liberer_liste(&ma_liste);
        return 1;
    }

    /* 3. Vidage de la liste en mémoire */
    liberer_liste(&ma_liste);
    printf("\n--- LISTE APRÈS LIBÉRATION MÉMOIRE ---\n");
    afficher_liste(&ma_liste);

    /* 4. Chargement depuis le fichier binaire */
    if (!charger_binaire(&ma_liste, fichier_sauvegarde)) {
        liberer_liste(&ma_liste);
        return 1;
    }

    printf("\n--- LISTE RESTAURÉE ---");
    afficher_liste(&ma_liste);

    /* Nettoyage final */
    liberer_liste(&ma_liste);
    return 0;
}
