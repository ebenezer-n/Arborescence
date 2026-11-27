#include "arborescence.h"
#include <stdlib.h>

void liberer_arbre(t_noeud *n)
{
    if (!n)
        return;

    for (int i = 0; i < n->nb_enfants; i++)
        liberer_arbre(n->enfants[i]);

    free(n);
}
