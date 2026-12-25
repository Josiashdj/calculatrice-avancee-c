#ifndef ARBRE_H_INCLUDED
#define ARBRE_H_INCLUDED
#include "tokenisation.h"


typedef struct Noeud {
    TypeToken type;
    double valeur;
    char symbole;
    char nomFonction[10];
    struct Noeud *gauche;
    struct Noeud *droite;
} Noeud;

extern int erreurCalcul;
Noeud *construireArbre(Token *tokens, int nbTokens);
double evaluerArbre(Noeud *n);
void   libererArbre(Noeud *n);

#endif // ARBRE_H_INCLUDED
