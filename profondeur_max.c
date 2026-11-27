#include "arborescence.h"

int profondeur_max(t_noeud *n)
{
    if (!n)
        return 0;
    if (!n->est_dossier)
        return 0;

    int max = 0;
    for (int i = 0; i < n->nb_enfants; i++)
    {
        int d = profondeur_max(n->enfants[i]);
        if (d > max)
            max = d;
    }
    return 1 + max;
}
