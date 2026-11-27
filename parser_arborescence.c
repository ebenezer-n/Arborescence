#include "arborescence.h"
#include <stdio.h>
#include <stdlib.h>

static int compter_indentation(const char *ligne)
{
    int i = 0;
    while (ligne[i] == ' ')
        i++;
    if (ligne[i] == '\t')
        return -1; // Tabulation interdite
    return i;
}

static int analyser_contenu(const char *ligne, int debut,
                            char nom[MAX_NOM], int *est_dossier, int *taille)
{
    int i = debut;
    int len = 0;

    // 1. Extraire le nom
    while (ligne[i] && ligne[i] != '/' && ligne[i] != ' ')
    {
        if (len >= MAX_NOM - 1)
            return -1; // Nom trop long
        nom[len++] = ligne[i++];
    }
    nom[len] = '\0';
    if (len == 0)
        return -1; // Nom vide

    // 2. Cas dossier : "nom/"
    if (ligne[i] == '/')
    {
        if (ligne[i + 1] != '\0')
            return -1; // Caractère après le /
        *est_dossier = 1;
        *taille = 0;
        return 0;
    }

    // 3. Cas fichier : "nom (taille)"
    if (ligne[i] != ' ')
        return -1;
    i++;
    if (ligne[i] != '(')
        return -1;
    i++;

    int value = 0;
    int digits = 0;
    while (ligne[i] >= '0' && ligne[i] <= '9')
    {
        value = value * 10 + (ligne[i] - '0');
        if (value > 100000000) // Garde-fou
            return -1;
        i++;
        digits++;
    }
    if (digits == 0 || ligne[i] != ')')
        return -1;
    i++;
    if (ligne[i] != '\0')
        return -1;

    *est_dossier = 0;
    *taille = value;
    return 0;
}

t_noeud *parser_arborescence(char lignes[][MAX_LIGNE], int nb_lignes,
                             int *index, int niveau)
{
    // -- Clause 1 : précondition --
    if (*index >= nb_lignes)
    {
        fprintf(stderr, "arborescence: ligne %d: fin de fichier inattendue\n", *index + 1);
        return NULL;
    }

    int indent = compter_indentation(lignes[*index]);
    if (indent < 0)
    {
        fprintf(stderr, "arborescence: ligne %d: tabulation interdite\n", *index + 1);
        return NULL;
    }
    if (indent != niveau)
    {
        fprintf(stderr, "arborescence: ligne %d: indentation %d, attendu %d\n", *index + 1, indent, niveau);
        return NULL;
    }

    // -- Construction du noeud --
    t_noeud *n = malloc(sizeof(*n));
    if (!n)
    {
        fprintf(stderr, "arborescence: malloc echoue\n");
        return NULL;
    }
    n->nb_enfants = 0;

    if (analyser_contenu(lignes[*index], indent, n->nom, &n->est_dossier, &n->taille) < 0)
    {
        fprintf(stderr, "arborescence: ligne %d: format invalide\n", *index + 1);
        free(n);
        return NULL;
    }

    (*index)++;

    // -- Clause 2 : consommer le sous-arbre --
    if (n->est_dossier)
    {
        while (*index < nb_lignes)
        {
            int ind = compter_indentation(lignes[*index]);
            if (ind < 0)
            {
                fprintf(stderr, "arborescence: ligne %d: tabulation interdite\n", *index + 1);
                liberer_arbre(n);
                return NULL;
            }
            if (ind <= niveau)
                break; // On rend la main au parent

            if (ind != niveau + 2)
            {
                fprintf(stderr, "arborescence: ligne %d: saut d'indentation\n", *index + 1);
                liberer_arbre(n);
                return NULL;
            }
            if (n->nb_enfants >= MAX_ENFANTS)
            {
                fprintf(stderr, "arborescence: ligne %d: plus de %d enfants\n", *index + 1, MAX_ENFANTS);
                liberer_arbre(n);
                return NULL;
            }

            t_noeud *enfant = parser_arborescence(lignes, nb_lignes, index, niveau + 2);
            if (!enfant)
            {
                liberer_arbre(n); // Pas de fuite en cas d'erreur enfant
                return NULL;
            }
            n->enfants[n->nb_enfants++] = enfant;
        }
    }
    else
    {
        // Un fichier ne peut pas avoir d'enfants
        if (*index < nb_lignes)
        {
            int ind = compter_indentation(lignes[*index]);
            if (ind < 0)
            {
                fprintf(stderr, "arborescence: ligne %d: tabulation interdite\n", *index + 1);
                liberer_arbre(n);
                return NULL;
            }
            if (ind > niveau)
            {
                fprintf(stderr, "arborescence: ligne %d: un fichier ne peut pas avoir d'enfants\n", *index + 1);
                liberer_arbre(n);
                return NULL;
            }
        }
    }

    return n;
}
