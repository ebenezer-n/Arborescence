#include "arborescence.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGNES 1024

static int charger_fichier(const char *chemin, char lignes[][MAX_LIGNE])
{
    FILE *f = fopen(chemin, "r");
    if (!f)
    {
        fprintf(stderr, "arborescence: impossible d'ouvrir '%s'\n", chemin);
        return -1;
    }

    int n = 0;
    char buf[256];

    while (fgets(buf, sizeof(buf), f))
    {
        if (n >= MAX_LIGNES)
        {
            fprintf(stderr, "arborescence: trop de lignes (max %d)\n", MAX_LIGNES);
            fclose(f);
            return -1;
        }

        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n')
            buf[--len] = '\0';
        if (len > 0 && buf[len - 1] == '\r')
            buf[--len] = '\0';

        if (len >= (size_t)MAX_LIGNE)
        {
            fprintf(stderr, "arborescence: ligne %d trop longue (max %d)\n", n + 1, MAX_LIGNE - 1);
            fclose(f);
            return -1;
        }

        strcpy(lignes[n], buf);
        n++;
    }

    fclose(f);
    return n;
}

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "usage: %s <fichier>\n", argv[0]);
        return 1;
    }

    char lignes[MAX_LIGNES][MAX_LIGNE];
    int nb_lignes = charger_fichier(argv[1], lignes);
    if (nb_lignes < 0)
        return 1;

    if (nb_lignes == 0)
    {
        fprintf(stderr, "arborescence: fichier vide\n");
        return 1;
    }

    int index = 0;
    t_noeud *racine = parser_arborescence(lignes, nb_lignes, &index, 0);
    if (!racine)
        return 1;

    if (!racine->est_dossier)
    {
        fprintf(stderr, "arborescence: la racine doit etre un dossier\n");
        liberer_arbre(racine);
        return 1;
    }
    if (index != nb_lignes)
    {
        fprintf(stderr, "arborescence: ligne %d: lignes orphelines apres la racine\n", index + 1);
        liberer_arbre(racine);
        return 1;
    }

    afficher_arbre(racine, 0);
    printf("\n");
    printf("Nombre de fichiers : %d\n", compter_fichiers(racine));
    printf("Profondeur maximale : %d\n", profondeur_max(racine));
    printf("Taille totale : %d octets\n", taille_totale(racine));

    liberer_arbre(racine);
    return 0;
}
