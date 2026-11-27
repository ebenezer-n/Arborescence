#include "arborescence.h"
#include <stdio.h>

void afficher_arbre(t_noeud *n, int niveau)
{
    if (!n)
        return;

    for (int i = 0; i < niveau; i++)
        printf("  ");

    if (n->est_dossier)
        printf("%s/\n", n->nom);
    else
        printf("%s (%d)\n", n->nom, n->taille);

    for (int i = 0; i < n->nb_enfants; i++)
        afficher_arbre(n->enfants[i], niveau + 1);
}
