#include "arborescence.h"

int taille_totale(t_noeud *n)
{
    if (!n)
        return 0;
    if (!n->est_dossier)
        return n->taille;

    int total = 0;
    for (int i = 0; i < n->nb_enfants; i++)
        total += taille_totale(n->enfants[i]);

    return total;
}
