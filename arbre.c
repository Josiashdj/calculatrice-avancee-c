#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "arbre.h"
#include "erreurs.h"


int erreurCalcul = 0;
static Token *T;
static int N, pos;
void libererArbre(Noeud *n);
static Noeud *somme(void);
static Noeud *expression(void);

static Noeud *nouveauNoeud(TypeToken type)
{
    Noeud *n = calloc(1, sizeof(Noeud));
    if (n != NULL) n->type = type;
    return n;
}
static Noeud *expression(void);




static Noeud *facteur(void)
{
    if (pos >= N) return NULL;

    if (T[pos].type == NUM)
    {
        Noeud *n = nouveauNoeud(NUM);
        if (n == NULL) ;
        n->valeur = T[pos].valeur;
        pos++;
        return n;
    }
        if (T[pos].type == PAR_OUV)
        {
            pos++;                              /* saute '(' */
            Noeud *n = expression();
            if (pos < N && T[pos].type == PAR_FER)
                pos++;                          /* saute ')' */
            else
            {
                libererArbre(n);                /* parenthèse manquante */
                return NULL;
            }
            return n;
        }

        if (T[pos].type == FUNC)
        {
            Noeud *n = nouveauNoeud(FUNC);
            if (n == NULL) return NULL;
            strcpy(n->nomFonction, T[pos].nomFonction);
            pos++;
            n->gauche = facteur();              /* l'argument : (....) */
            return n;
        }
        return NULL;
    return NULL;
}




static Noeud *puissance(void)
{
    Noeud *g = facteur();
    if (g != NULL && pos < N && T[pos].type == OP && T[pos].symbole == '^')
    {
        Noeud *n = nouveauNoeud(OP);
        n->symbole = '^';
        pos++;
        n->gauche = g;
        n->droite = puissance();   /* récursion = associativité à droite */
        return n;
    }
    return g;
}





static Noeud *terme(void)               /* * / % */
{
    Noeud *g = puissance();
    while (g != NULL && pos < N && T[pos].type == OP &&
           (T[pos].symbole == '*' || T[pos].symbole == '/' || T[pos].symbole == '%'))
    {
        Noeud *n = nouveauNoeud(OP);
        n->symbole = T[pos].symbole;
        pos++;
        n->gauche = g;
        n->droite = puissance();
        g = n;                          /* le résultat devient l'enfant gauche */
    }
    return g;
}



static Noeud *somme(void)          /* + - */
{
    Noeud *g = terme();
    while (g != NULL && pos < N && T[pos].type == OP &&
           (T[pos].symbole == '+' || T[pos].symbole == '-'))
    {
        Noeud *n = nouveauNoeud(OP);
        n->symbole = T[pos].symbole;
        pos++;
        n->gauche = g;
        n->droite = terme();
        g = n;
    }
    return g;
}



static Noeud *decalage(void)            /* << >> */
{
    Noeud *g = somme();
    while (g != NULL && pos < N && T[pos].type == OP &&
           (T[pos].symbole == '<' || T[pos].symbole == '>'))
    {
        Noeud *n = nouveauNoeud(OP);
        n->symbole = T[pos].symbole;
        pos++;
        n->gauche = g;
        n->droite = somme();
        g = n;
    }
    return g;
}



static Noeud *et(void)                  /* & */
{
    Noeud *g = decalage();
    while (g != NULL && pos < N && T[pos].type == OP &&
           T[pos].symbole == '&')
    {
        Noeud *n = nouveauNoeud(OP);
        n->symbole = '&';
        pos++;
        n->gauche = g;
        n->droite = decalage();
        g = n;
    }
    return g;
}




static Noeud *expression(void)          /* | et xor */
{
    Noeud *g = et();
    while (g != NULL && pos < N && T[pos].type == OP &&
           (T[pos].symbole == '|' || T[pos].symbole == 'x'))
    {
        Noeud *n = nouveauNoeud(OP);
        n->symbole = T[pos].symbole;
        pos++;
        n->gauche = g;
        n->droite = et();
        g = n;
    }
    return g;
}



Noeud *construireArbre(Token *tokens, int nbTokens)
{
    T = tokens; N = nbTokens; pos = 0;
    Noeud *racine = expression();
    if (pos != N) { libererArbre(racine); return NULL; }  /* reste du texte : erreur */
    return racine;
}






void libererArbre(Noeud *n)
{
    if (n == NULL) return;      /* cas de base : arbre vide */
    libererArbre(n->gauche);
    libererArbre(n->droite);
    free(n);
}


double evaluerArbre(Noeud *n)
{
    double resultat = 0.0;
    if (n->type == NUM)
        return n->valeur;

    if (n->type == FUNC)
    {
        double a = evaluerArbre(n->gauche);
        if (comparerSansCasse(n->nomFonction, "sqrt") == 0)         resultat = sqrt(a);
        else if (comparerSansCasse(n->nomFonction, "sin") == 0)     resultat = sin(a);
        else if (comparerSansCasse(n->nomFonction, "cos") == 0)    resultat = cos(a);
        else if (comparerSansCasse(n->nomFonction, "abs") == 0)     resultat = fabs(a);
        return resultat;
    }

    double a = evaluerArbre(n->gauche);
    double b = evaluerArbre(n->droite);

    if (n->symbole == '+') resultat = a + b;
    if (n->symbole == '-') resultat = a - b;
    if (n->symbole == '*') resultat = a * b;
    if (n->symbole == '/')
    {
        if (b == 0)
        {
            afficherErreur(DIVISION_ZERO, "", 0);
            erreurCalcul = 1;
            return 0.0;
        }
        resultat = a / b;

    }
    if (n->symbole == '^') resultat = pow(a, b);
    if (n->symbole == '%') resultat = fmod(a, b);
    if (n->symbole == '&') resultat = (double)((long)a & (long)b);
    if (n->symbole == '|') resultat = (double)((long)a | (long)b);
    if (n->symbole == '<') resultat = (double)((long)a << (long)b);
    if (n->symbole == '>') resultat = (double)((long)a >> (long)b);
    if (n->symbole == 'x') resultat = (double)((long)a ^ (long)b);
    return resultat;
}
