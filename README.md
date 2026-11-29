# Gestion de liste chaînée avec sauvegarde binaire

Petit projet en **C** qui illustre une liste chaînée dynamique dont le contenu peut être sauvegardé dans un fichier binaire, puis rechargé.

## Fonctionnalités

- Liste chaînée avec ajout en fin de liste (l'ordre d'insertion est conservé)
- Sauvegarde et chargement binaire (`donnees.bin`)
- Format de fichier à champs de taille fixe (`uint32_t`, `int32_t`, `char[50]`, `float`), écrits un par un, sans padding de structure
- Chargement sûr : la lecture se fait dans une liste temporaire, donc si le fichier est tronqué ou corrompu, la liste existante n'est pas modifiée
- Libération complète de la mémoire (testé sans fuite avec Valgrind)

## Structure

```
├── main.c      # Programme de démonstration
├── liste.c     # Implémentation de la liste et des fonctions de sauvegarde
├── liste.h     # Structures et prototypes
├── Makefile
└── .gitignore
```

## Compilation et exécution

```
make        # compile
make run    # compile et lance la démo
make clean  # supprime les fichiers générés
```

Sans `make` :

```
gcc -std=c23 -Wall -Wextra main.c liste.c -o gestion_liste
./gestion_liste
```

## Fonctions disponibles

| Fonction | Rôle | Retour |
|----------|------|--------|
| `initialiser_liste` | Met la liste à vide (à appeler avant tout usage) | `void` |
| `liberer_liste` | Libère tous les éléments et remet la liste à vide | `void` |
| `ajouter_element` | Ajoute un élément en fin de liste | `1` si succès, `0` sinon |
| `afficher_liste` | Affiche le contenu de la liste | `void` |
| `sauvegarder_binaire` | Écrit la liste dans un fichier binaire | `1` si succès, `0` sinon |
| `charger_binaire` | Lit la liste depuis un fichier binaire (liste inchangée en cas d'erreur) | `1` si succès, `0` sinon |

## Exemple de sortie

```
--- LISTE INITIALE ---
=== Contenu de la liste (3 éléments) ===
[ID: 101] Nom: Pomme                | Valeur: 12.40
[ID: 102] Nom: Banane               | Valeur: 88.00
[ID: 103] Nom: Cerise               | Valeur: 45.20
===========================================

Sauvegarde réussie : 3 éléments écrits dans 'donnees.bin'.

--- LISTE APRÈS LIBÉRATION MÉMOIRE ---
La liste est vide.
Chargement réussi : 3 éléments restaurés depuis 'donnees.bin'.

--- LISTE RESTAURÉE ---
=== Contenu de la liste (3 éléments) ===
[ID: 101] Nom: Pomme                | Valeur: 12.40
[ID: 102] Nom: Banane               | Valeur: 88.00
[ID: 103] Nom: Cerise               | Valeur: 45.20
===========================================
```

## Format du fichier binaire

| Contenu | Type | Taille |
|---------|------|--------|
| Nombre d'éléments | `uint32_t` | 4 octets |
| Pour chaque élément : `id` | `int32_t` | 4 octets |
| Pour chaque élément : `nom` | `char[50]` | 50 octets |
| Pour chaque élément : `valeur` | `float` | 4 octets |

Taille totale du fichier : `4 + 58 × n` octets (178 octets pour les 3 éléments de la démo).

Le format suppose une architecture **little-endian** (x86, ARM) : un fichier écrit sur une machine big-endian ne serait pas relu correctement.
