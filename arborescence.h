#ifndef ARBORESCENCE_H
#define ARBORESCENCE_H

#define MAX_NOM      64
#define MAX_ENFANTS  32
#define MAX_LIGNE    128

typedef struct s_noeud
{
    char            nom[MAX_NOM];
    int             est_dossier;
    int             taille;
    struct s_noeud  *enfants[MAX_ENFANTS];
    int             nb_enfants;
}   t_noeud;

/* Partie 2 : parsing recursif */
t_noeud *parser_arborescence(char lignes[][MAX_LIGNE], int nb_lignes,
                             int *index, int niveau);

/* Partie 3 : statistiques recursives */
int  compter_fichiers(t_noeud *n);
int  profondeur_max(t_noeud *n);
int  taille_totale(t_noeud *n);
void afficher_arbre(t_noeud *n, int niveau);

/* Liberation recursive */
void liberer_arbre(t_noeud *n);

#endif
