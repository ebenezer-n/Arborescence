# 🌳 arborescence

> **RESET_01 – J4.B** · Projet de synthèse : reconstruction d'arborescence
> Thème : récursivité, fichiers texte

Programme en **C** qui lit un fichier texte indenté décrivant une arborescence de dossiers et de fichiers, la reconstruit **en mémoire sous forme d'arbre**, puis calcule des statistiques dessus (nombre de fichiers, profondeur maximale, taille totale). C'est l'opération inverse de la commande `tree`.

**Auteur :** NAMBIMAN Eben-Ezer · Ingénierie logicielle · Institut des Métiers du Numérique

---

## 📋 Sommaire

- [Fonctionnalités](#-fonctionnalités)
- [Format du fichier d'entrée](#-format-du-fichier-dentrée)
- [Compilation](#-compilation)
- [Utilisation](#-utilisation)
- [Structure du projet](#-structure-du-projet)
- [Structure de données](#-structure-de-données)
- [Fonctions principales](#-fonctions-principales)
- [Gestion des erreurs](#-gestion-des-erreurs)
- [Contraintes techniques](#-contraintes-techniques)
- [Limites](#-limites)
- [Améliorations possibles](#-améliorations-possibles)

---

## ✨ Fonctionnalités

- Lecture d'un fichier texte indenté (2 espaces par niveau).
- **Parsing récursif** : construction d'un arbre de nœuds alloués dynamiquement.
- **Statistiques récursives** : nombre de fichiers, profondeur maximale, taille totale.
- Réaffichage de l'arbre avec son indentation d'origine.
- **Libération récursive** complète de la mémoire.
- Détection et signalement des erreurs (fichier introuvable, ligne mal formée, indentation incohérente).

---

## 📄 Format du fichier d'entrée

- Indentation de **2 espaces par niveau**.
- Une ligne qui se termine par `/` est un **dossier**.
- Une ligne au format `nom (taille)` est un **fichier**, la taille étant exprimée en octets.

Exemple (`exemples/projet1.txt`) :

```text
projet/
  src/
    main.c (120)
    utils.c (85)
  docs/
    readme.txt (10)
  build.log (5)
```

---

## 🔨 Compilation

```bash
make          # compile et produit l'exécutable ./arborescence
make clean    # supprime les fichiers objets
make fclean   # supprime les objets et l'exécutable
make re       # recompile entièrement
```

Le projet se compile avec les options `-Wall -Wextra -Werror`, sans aucun warning.

---

## 🚀 Utilisation

```bash
./arborescence exemples/projet1.txt
```

Sortie attendue :

```text
projet/
  src/
    main.c (120)
    utils.c (85)
  docs/
    readme.txt (10)
  build.log (5)

Nombre de fichiers : 4
Profondeur maximale : 2
Taille totale : 220 octets
```

---

## 🗂️ Structure du projet

```text
J4/B_arborescence/
├── Makefile
├── arborescence.h
├── parser_arborescence.c
├── compter_fichiers.c
├── profondeur_max.c
├── taille_totale.c
├── afficher_arbre.c
├── liberer_arbre.c
├── main.c
└── exemples/
    └── projet1.txt
```

Un fichier par fonctionnalité (responsabilité unique), avec compilation séparée.

---

## 🧱 Structure de données

```c
typedef struct s_noeud
{
    char            nom[64];
    int             est_dossier;
    int             taille;                // 0 pour un dossier
    struct s_noeud  *enfants[32];
    int             nb_enfants;
}   t_noeud;
```

---

## ⚙️ Fonctions principales

| Fonction | Rôle |
|----------|------|
| `parser_arborescence(lignes, nb_lignes, &index, niveau)` | Construit récursivement l'arbre à partir des lignes du fichier |
| `compter_fichiers(n)` | Nombre total de fichiers dans le sous-arbre |
| `profondeur_max(n)` | Profondeur maximale sous ce nœud (0 pour un fichier) |
| `taille_totale(n)` | Somme des tailles de tous les fichiers du sous-arbre |
| `afficher_arbre(n, niveau)` | Réaffiche l'arbre avec indentation |
| `liberer_arbre(n)` | Libère récursivement tous les nœuds (post-ordre) |

### Principe du parsing récursif

`parser_arborescence` consomme, pour un dossier, toutes les lignes filles dont l'indentation est **strictement supérieure** à `niveau`, en s'appelant elle-même pour chaque enfant. Dès qu'une ligne a une indentation **inférieure ou égale** à `niveau` (ou qu'il n'y a plus de lignes), elle s'arrête et retourne le nœud construit **sans consommer cette ligne** : c'est le parent qui la traitera.

Ordre des appels sur l'exemple :

```text
1  parser(projet/, 0)
2  ├─ parser(src/, 2)
3  │  ├─ parser(main.c, 4)
4  │  └─ parser(utils.c, 4)
5  ├─ parser(docs/, 2)
6  │  └─ parser(readme.txt, 4)
7  └─ parser(build.log, 2)
```

La racine du fichier est gérée comme un cas particulier explicite.

> 💡 Il s'agit d'une **récursion de descente d'arbre** : contrairement au backtracking, il n'y a ni retour en arrière ni annulation.

---

## 🚨 Gestion des erreurs

Dans tous les cas ci-dessous, le programme affiche un **message d'erreur clair** et quitte avec un **code de sortie différent de 0** :

- fichier inexistant ;
- ligne mal formée (ni dossier ni fichier valide) ;
- indentation incohérente.

---

## 📏 Contraintes techniques

- Fonctions autorisées : tout `<stdio.h>`, `malloc`, `free`, `realloc`.
- Aucune fonction de parsing ou d'arbre issue d'une bibliothèque externe.
- Les fonctions de statistiques sont **obligatoirement récursives**.
- La mémoire doit être libérée entièrement (`valgrind` ne doit rapporter aucune fuite).

---

## 🚧 Limites

- Tableau `enfants[32]` statique : risque de dépassement au-delà de 32 enfants par dossier.
- Indentation stricte à 2 espaces : tabulations non gérées.
- Noms limités à 64 caractères.

---

## 🚀 Améliorations possibles

- Utiliser `realloc` pour un nombre d'enfants dynamique.
- **Bonus** : afficher la taille cumulée à côté de chaque dossier.
- **Bonus** : trouver et afficher le fichier le plus lourd de l'arborescence.
- Ajouter des numéros de ligne précis dans les messages d'erreur.

---

*Projet réalisé dans le cadre de RESET_01 · Institut des Métiers du Numérique.*
