# Gestion de liste chaînée avec sauvegarde binaire

Petit projet en **C** qui illustre une liste chaînée dynamique dont le contenu peut être sauvegardé dans un fichier binaire, puis rechargé.

## Fonctionnalités

- Liste chaînée avec ajout en fin de liste (l'ordre d'insertion est conservé)
- Sauvegarde et chargement binaire (`donnees.bin`)
- Format de fichier portable : champs écrits un par un, types de taille fixe (`uint32_t`, `int32_t`)
- Chargement sûr : si le fichier est tronqué ou corrompu, la liste existante n'est pas modifiée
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
gcc -std=c11 -Wall -Wextra main.c liste.c -o gestion_liste
./gestion_liste
```

## Exemple de sortie

```
--- LISTE INITIALE ---
=== Contenu de la liste (3 éléments) ===
[ID: 101] Nom: ABS_Module           | Valeur: 12.40
[ID: 102] Nom: Radar_LiDAR          | Valeur: 88.00
[ID: 103] Nom: Camera_Frontale      | Valeur: 45.20
===========================================

Sauvegarde réussie : 3 éléments écrits dans 'donnees.bin'.
...
Chargement réussi : 3 éléments restaurés depuis 'donnees.bin'.
```

## Format du fichier binaire

| Contenu | Type | Taille |
|---------|------|--------|
| Nombre d'éléments | `uint32_t` | 4 octets |
| Pour chaque élément : `id` | `int32_t` | 4 octets |
| Pour chaque élément : `nom` | `char[50]` | 50 octets |
| Pour chaque élément : `valeur` | `float` | 4 octets |

Le format suppose une architecture **little-endian** (x86, ARM).
