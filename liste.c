#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "liste.h"

void initialiser_liste(ListeGestion *liste)
{
    if (liste == NULL) return;
    liste->tete = NULL;
    liste->queue = NULL;
    liste->taille = 0;
}

void liberer_liste(ListeGestion *liste)
{
    if (liste == NULL) return;

    Element *courant = liste->tete;
    while (courant != NULL) {
        Element *a_supprimer = courant;
        courant = courant->suivant;
        free(a_supprimer);
    }
    initialiser_liste(liste);
}

int ajouter_element(ListeGestion *liste, int id, const char *nom, float valeur)
{
    if (liste == NULL || nom == NULL) return 0;

    Element *nouveau = malloc(sizeof(Element));
    if (nouveau == NULL) {
        fprintf(stderr, "Erreur : échec d'allocation mémoire.\n");
        return 0;
    }

    nouveau->id = id;
    strncpy(nouveau->nom, nom, MAX_TAILLE_NOM - 1);
    nouveau->nom[MAX_TAILLE_NOM - 1] = '\0';
    nouveau->valeur = valeur;
    nouveau->suivant = NULL;

    if (liste->queue == NULL)
        liste->tete = nouveau;
    else
        liste->queue->suivant = nouveau;
    liste->queue = nouveau;
    liste->taille++;

    return 1;
}

void afficher_liste(const ListeGestion *liste)
{
    if (liste == NULL || liste->tete == NULL) {
        printf("La liste est vide.\n");
        return;
    }

    printf("\n=== Contenu de la liste (%zu éléments) ===\n", liste->taille);
    for (const Element *e = liste->tete; e != NULL; e = e->suivant)
        printf("[ID: %d] Nom: %-20s | Valeur: %.2f\n", e->id, e->nom, e->valeur);
    printf("===========================================\n\n");
}

/* ------------------------------------------------------------------ */
/* Format du fichier binaire                                          */
/*   - en-tête : nombre d'éléments (uint32_t)                         */
/*   - puis, pour chaque élément : id (int32_t),                      */
/*     nom (MAX_TAILLE_NOM octets), valeur (float)                    */
/* Les champs sont écrits un par un (pas de padding de structure).    */
/* Le format suppose une architecture little-endian (x86, ARM).       */
/* ------------------------------------------------------------------ */

int sauvegarder_binaire(const ListeGestion *liste, const char *nom_fichier)
{
    if (liste == NULL || nom_fichier == NULL) return 0;
    if (liste->taille > UINT32_MAX) {
        fprintf(stderr, "Erreur : liste trop grande pour le format.\n");
        return 0;
    }

    FILE *fichier = fopen(nom_fichier, "wb");
    if (fichier == NULL) {
        perror("Erreur d'ouverture du fichier en écriture");
        return 0;
    }

    int ok = 1;
    uint32_t nombre = (uint32_t)liste->taille;
    ok = ok && fwrite(&nombre, sizeof(nombre), 1, fichier) == 1;

    for (const Element *e = liste->tete; e != NULL && ok; e = e->suivant) {
        int32_t id = (int32_t)e->id;
        char nom[MAX_TAILLE_NOM];
        memcpy(nom, e->nom, MAX_TAILLE_NOM);
        nom[MAX_TAILLE_NOM - 1] = '\0';

        ok = ok && fwrite(&id, sizeof(id), 1, fichier) == 1;
        ok = ok && fwrite(nom, sizeof(nom), 1, fichier) == 1;
        ok = ok && fwrite(&e->valeur, sizeof(e->valeur), 1, fichier) == 1;
    }

    if (fclose(fichier) != 0) ok = 0;

    if (!ok) {
        fprintf(stderr, "Erreur : écriture incomplète dans '%s'.\n", nom_fichier);
        return 0;
    }

    printf("Sauvegarde réussie : %zu éléments écrits dans '%s'.\n",
           liste->taille, nom_fichier);
    return 1;
}

int charger_binaire(ListeGestion *liste, const char *nom_fichier)
{
    if (liste == NULL || nom_fichier == NULL) return 0;

    FILE *fichier = fopen(nom_fichier, "rb");
    if (fichier == NULL) {
        perror("Erreur d'ouverture du fichier en lecture");
        return 0;
    }

    uint32_t nombre = 0;
    if (fread(&nombre, sizeof(nombre), 1, fichier) != 1) {
        fprintf(stderr, "Erreur : en-tête du fichier illisible.\n");
        fclose(fichier);
        return 0;
    }

    /* Lecture dans une liste temporaire : la liste d'origine reste intacte
       si le fichier est corrompu. */
    ListeGestion temporaire;
    initialiser_liste(&temporaire);

    for (uint32_t i = 0; i < nombre; i++) {
        int32_t id;
        char nom[MAX_TAILLE_NOM];
        float valeur;

        if (fread(&id, sizeof(id), 1, fichier) != 1 ||
            fread(nom, sizeof(nom), 1, fichier) != 1 ||
            fread(&valeur, sizeof(valeur), 1, fichier) != 1) {
            fprintf(stderr, "Erreur : fichier tronqué ou corrompu (%u/%u éléments lus).\n",
                    (unsigned)i, (unsigned)nombre);
            liberer_liste(&temporaire);
            fclose(fichier);
            return 0;
        }

        nom[MAX_TAILLE_NOM - 1] = '\0';
        if (!ajouter_element(&temporaire, (int)id, nom, valeur)) {
            liberer_liste(&temporaire);
            fclose(fichier);
            return 0;
        }
    }

    fclose(fichier);

    liberer_liste(liste);
    *liste = temporaire;

    printf("Chargement réussi : %zu éléments restaurés depuis '%s'.\n",
           liste->taille, nom_fichier);
    return 1;
}
