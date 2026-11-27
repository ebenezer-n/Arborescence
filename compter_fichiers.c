#include "arborescence.h"

int compter_fichiers(t_noeud *n)
{
    if (!n)
        return 0;
    if (!n->est_dossier)
        return 1;

    int total = 0;
    for (int i = 0; i < n->nb_enfants; i++)
        total += compter_fichiers(n->enfants[i]);

    return total;
}
