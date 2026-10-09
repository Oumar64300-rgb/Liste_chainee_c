#ifndef LISTE_H
#define LISTE_H

#include <stddef.h>

#define MAX_TAILLE_NOM 50

/* Élément de la liste chaînée */
typedef struct Element {
    int id;
    char nom[MAX_TAILLE_NOM];
    float valeur;
    struct Element *suivant;
} Element;

/* Gestion de la liste (tête, queue et taille) */
typedef struct {
    Element *tete;
    Element *queue;
    size_t taille;
} ListeGestion;

/* Initialise une liste vide. */
void initialiser_liste(ListeGestion *liste);

/* Libère tous les éléments et remet la liste à vide. */
void liberer_liste(ListeGestion *liste);

/* Ajoute un élément en fin de liste. Retourne 1 si succès, 0 sinon. */
int ajouter_element(ListeGestion *liste, int id, const char *nom, float valeur);

/* Affiche le contenu de la liste. */
void afficher_liste(const ListeGestion *liste);

/* Sauvegarde la liste dans un fichier binaire. Retourne 1 si succès, 0 sinon. */
int sauvegarder_binaire(const ListeGestion *liste, const char *nom_fichier);

/* Charge la liste depuis un fichier binaire.
   En cas d'erreur, la liste existante n'est pas modifiée.
   Retourne 1 si succès, 0 sinon. */
int charger_binaire(ListeGestion *liste, const char *nom_fichier);

#endif /* LISTE_H */
