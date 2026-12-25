#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "tokenisation.h"
#include "organiser_expression.h"
#include "evaluation.h"
#include "fonctions.h"
#include "arbre.h"
#include "grapheur.h"


int nbReussis = 0, nbEchecs = 0;

int tester(char *expression, double attendu)
{
    int taille = strlen(expression) + 1;
    Token *tokens = malloc(taille * sizeof(Token));
    Token *sortie = malloc(taille * sizeof(Token));
    int nbTokens = 0, nbSortie = 0;
    double resultat = 0.0;
    int ok = 0;

    if (tokens != NULL && sortie != NULL)
    {
        if (decouperExpression(expression, tokens, &nbTokens, 0.0))
        {
            if (organiserExpression(tokens, nbTokens, sortie, &nbSortie))
            {
                resultat = evaluerExpression(sortie, nbSortie);;               /* quelle fonction ? */
                ok = (fabs(resultat - attendu) < 0.0001);
            }
        }
    }

    if (ok) { printf("OK     %s = %.4f\n", expression, resultat); nbReussis++; }
    else    { printf("ECHEC  %s (attendu %.4f, obtenu %.4f)\n", expression, attendu, resultat); nbEchecs++; }

    free(tokens);
    free(sortie);
    return ok;
}


int testerArbre(char *expression, double attendu)
{
    int taille = strlen(expression) + 1;
    Token *tokens = malloc(taille * sizeof(Token));
    int nbTokens = 0, ok = 0;
    double resultat = 0.0;

    if (tokens != NULL && decouperExpression(expression, tokens, &nbTokens, 0.0))
    {
        Noeud *racine = construireArbre(tokens, nbTokens);
        if (racine != NULL)                       /* jamais evaluer un arbre NULL */
        {
            resultat = evaluerArbre(racine);
            ok = (fabs(resultat - attendu) < 0.0001);
            libererArbre(racine);
        }
    }

    if (ok) { printf("ARBRE OK     %s = %.4f\n", expression, resultat); nbReussis++; }
    else    { printf("ARBRE ECHEC  %s (attendu %.4f, obtenu %.4f)\n", expression, attendu, resultat); nbEchecs++; }

    free(tokens);
    return ok;
}



int main(void)
{
    tester("-5+3", -2);
    tester("5*-2", -10);
    tester("10%3", 1);
    tester("2^10", 1024);
    tester("sqrt(16)", 4);
    tester("abs(-5)", 5);
    tester("2*pi", 6.2831853);
    tester("(10+5)*2-8/4", 28);
    tester("2+3*4", 14);
    tester("2^3^2", 512);
    tester("((2+3))*2", 10);
    tester("sqrt(abs(-16))", 4);
    tester("2+3^2", 11);
    tester("2^3*2", 16);
    tester("10%4*2", 4);
    tester("1.5e-3", 0.0015);
    tester("2E+3", 2000);
    tester("2e3+1", 2001);
    tester("2*e", 5.4365637);
    tester("0xFF", 255);
    tester("0b1010", 10);
    tester("0xFF+1", 256);
    tester("0b11*2", 6);
    tester("0x1F+0b1", 32);
    tester("5#1234", 194);
    tester("2#1010", 10);
    tester("8#77", 63);
    tester("16#FF", 255);
    tester("12&10", 8);
    tester("12|10", 14);
    tester("1<<4", 16);
    tester("16>>2", 4);
    tester("1+2<<3", 24);
    definirFonction("f", "x", "x^2+1");
    char r[200];
    developperFonctions("f(5)+f(2+3)", r, sizeof(r));
    printf("%s\n", r);
    testerArbre("2+3*4", 14);
    testerArbre("2^3^2", 512);
    testerArbre("10-3-2", 5);
    testerArbre("(10+5)*2-8/4", 28);
    testerArbre("sqrt(16)", 4);
    testerArbre("sqrt(abs(-16))", 4);
    testerArbre("12&10", 8);
    testerArbre("1<<4", 16);
    testerArbre("1+2<<3", 24);
    testerArbre("12|10", 14);
    testerArbre("12 xor 10", 6);
    tracer("x^2", -5, 5);

    printf("\n%d reussis, %d echecs\n", nbReussis, nbEchecs);
    return nbEchecs;
}
