#include <stdio.h>
#include <stdlib.h>
#include "organiser_expression.h"
#include "erreurs.h"
#include "string.h"

#include <math.h>


int priorite(char op)
{
    if (op == '^') return 5;
    if (op == '*' || op == '/' || op == '%') return 4;
    if (op == '+' || op == '-') return 3;
    if (op == '<' || op == '>') return 2;
    if (op == '&') return 1;
    if (op == '|' || op == 'x') return 0;
    return -1;
}

int organiserExpression(Token *tokens, int nbTokens, Token *sortie, int *nbSortie)
{
    PileOperateurs pile;
    initialiserOperateurs(&pile);
    *nbSortie = 0;
    char (*fonctions)[10] = malloc(nbTokens * sizeof(*fonctions));
    if (fonctions == NULL) { libererOperateurs(&pile); return 0; }    int nbFonctions = 0;

    int i;
    for(i=0; i< nbTokens;i++)
    {
        if(tokens[i].type ==NUM)
        {
            sortie[*nbSortie]= tokens[i];
            (*nbSortie)++;
        }
        else if(tokens[i].type == OP)
        {
            while (!pileOperateursEstVide(&pile)  && lireSommetOperateur(&pile) != '('  && lireSommetOperateur(&pile) != 'f'  && (priorite(lireSommetOperateur(&pile)) > priorite(tokens[i].symbole)  || (priorite(lireSommetOperateur(&pile)) == priorite(tokens[i].symbole)  && tokens[i].symbole != '^')))
            {
                sortie[*nbSortie].type = OP;
                sortie[*nbSortie].symbole = depilerOperateur(&pile);
                (*nbSortie)++;
            }
            empilerOperateur(&pile, tokens[i].symbole);
        }
        else if(tokens[i].type == PAR_OUV)
        {
            empilerOperateur(&pile, '(');
        }
        else if(tokens[i].type == PAR_FER)
        {
            while(!pileOperateursEstVide(&pile) && lireSommetOperateur(&pile) != '(' )
            {
                sortie[*nbSortie].type = OP;
                sortie[*nbSortie].symbole = depilerOperateur(&pile);
                (*nbSortie)++;
            }
            depilerOperateur(&pile);
            if (!pileOperateursEstVide(&pile) && lireSommetOperateur(&pile) == 'f')
            {
                sortie[*nbSortie].type = FUNC;
                strcpy(sortie[*nbSortie].nomFonction, fonctions[--nbFonctions]);
                depilerOperateur(&pile);
                (*nbSortie)++;
            }
        }
        else if (tokens[i].type == FUNC)
        {
            strcpy(fonctions[nbFonctions], tokens[i].nomFonction);
            nbFonctions++;
            empilerOperateur(&pile, 'f');
        }
    }

    while(!pileOperateursEstVide(&pile))
    {
        if (lireSommetOperateur(&pile) == '(')
        {
            afficherErreur(PARENTHESE_ERREUR, "", 0);
            libererOperateurs(&pile);
            return 0;
        }
        sortie[*nbSortie].type = OP;
        sortie[*nbSortie].symbole = depilerOperateur(&pile);
        (*nbSortie)++;
    }
    libererOperateurs(&pile);
    return 1;
}
