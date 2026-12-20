#include <stdio.h>
#include <stdlib.h>
#include "piles.h"

void initialiserOperateurs(PileOperateurs *pile)
{
    pile->indiceSommet = -1;
    pile->capacite = 10;
    pile->operateurs = malloc(pile->capacite * sizeof(char));
}

int pileNombresEstVide(PileNombres *pile)
{
   return pile->indiceSommet == -1;
}

//Vérifie si la pile d'opérateurs est vide Retourne 1 si vide, 0 sinon
int pileOperateursEstVide(PileOperateurs *pile)
{
    return pile->indiceSommet == -1;
}

void initialiserNombres(PileNombres *pile)
{
    pile->indiceSommet = -1;
    pile->capacite = 10;
    pile->nombres = malloc(pile->capacite * sizeof(double));
}

void empilerNombre(PileNombres *pile, double nombre)
{
    if (pile->indiceSommet == pile->capacite - 1)   /* pile pleine ? */
    {
        int nouvelle = pile->capacite * 2;
        double *temp = realloc(pile->nombres, nouvelle * sizeof(double));
        if (temp == NULL) return;                   /* échec : on n'empile pas */
        pile->nombres = temp;
        pile->capacite = nouvelle;
    }
    pile->nombres[++pile->indiceSommet] = nombre;
}

void libererNombres(PileNombres *pile)
{
    free(pile->nombres);
    pile->nombres = NULL;
}
void empilerOperateur(PileOperateurs *pile, char operateur)
{
    if (pile->indiceSommet == pile->capacite - 1)
    {
        int nouvelle = pile->capacite * 2;
        char *temp = realloc(pile->operateurs, nouvelle * sizeof(char));
        if (temp == NULL) return;
        pile->operateurs = temp;
        pile->capacite = nouvelle;
    }
    pile->operateurs[++pile->indiceSommet] = operateur;
}

void libererOperateurs(PileOperateurs *pile)
{
    free(pile->operateurs);
    pile->operateurs = NULL;
}


double depilerNombre(PileNombres *pile)
{
    if(!pileNombresEstVide(pile))
    {
        return pile->nombres[pile->indiceSommet--];    /*  retourne PUIS décrémente */
    }
    return 0.0;
}
char depilerOperateur(PileOperateurs *pile)
{
    if(!pileOperateursEstVide(pile))
    {
        return pile->operateurs[pile->indiceSommet--];
    }
    return '\0';
}

double lireSommetNombre(PileNombres *pile)
{
    return pile->nombres[pile->indiceSommet];
}
char lireSommetOperateur(PileOperateurs *pile)
{
    return pile->operateurs[pile->indiceSommet];
}
