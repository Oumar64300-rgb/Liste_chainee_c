#ifndef LISTE_H
#define LISTE_H

#include <stddef.h>

#define MAX_TAILLE_NOM 50

typedef struct Element {
    int id;
    char nom[MAX_TAILLE_NOM];
    float valeur;
    struct Element *suivant;
} Element;

typedef struct {
    Element *tete;
    Element *queue;
    size_t taille;
} ListeGestion;

void initialiser_liste(ListeGestion *liste);

void liberer_liste(ListeGestion *liste);

int ajouter_element(ListeGestion *liste, int id, const char *nom, float valeur);

void afficher_liste(const ListeGestion *liste);

// écrit la liste dans un fichier binaire, renvoie 1 si ça marche, 0 sinon
int sauvegarder_binaire(const ListeGestion *liste, const char *nom_fichier);

// lit la liste depuis un fichier binaire, renvoie 1 si ça marche, 0 sinon
// en cas d'erreur, la liste actuelle n'est pas modifiée
int charger_binaire(ListeGestion *liste, const char *nom_fichier);

#endif
