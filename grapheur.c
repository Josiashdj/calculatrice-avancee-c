#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define LARG 61      /* impair : l'axe x=0 tombe pile au centre */
#define HAUT 21      /* impair : l'axe y=0 tombe pile au centre */
#define PADX 16      /* espaces entre le cadre et le repere (2 tabulations) */
#define PADY 1


#include "tokenisation.h"
#include "arbre.h"
#include "variable.h"
#include "grapheur.h"

double valeurEn(char *expression, double x)
{
    definirVariable("x", x);
    int taille = strlen(expression) + 1;
    Token *tokens = malloc(taille * sizeof(Token));
    int nbTokens = 0;
    double r = 0.0;

    if (tokens != NULL && decouperExpression(expression, tokens, &nbTokens, 0.0))
    {
        Noeud *racine = construireArbre(tokens, nbTokens);
        if (racine != NULL)
        {
            erreurCalcul = 0;
            r = evaluerArbre(racine);
            libererArbre(racine);
        }
    }
    free(tokens);
    return r;
}


static void bordure(void)
{
    int i;
    printf("+");
    for (i = 0; i < LARG + 2 * PADX; i++) printf("-");
    printf("+");
}

static void ligneVide(void)
{
    int i;
    printf("|");
    for (i = 0; i < LARG + 2 * PADX; i++) printf(" ");
    printf("|\n");
}

void tracer(char *expression, double xmin, double xmax)
{
    char grille[HAUT][LARG];
    double ys[LARG];
    int valide[LARG], ligne[LARG];
    int c, l, k, premier = 1;

    /* zone symetrique : l'origine est toujours au centre */
    double X = (fabs(xmin) > fabs(xmax)) ? fabs(xmin) : fabs(xmax);
    if (X < 1e-9) X = 1;

    /* 1. valeurs de y */
    double Y = 0;
    for (c = 0; c < LARG; c++)
    {
        double x = -X + 2 * X * c / (LARG - 1.0);
        ys[c] = valeurEn(expression, x);
        valide[c] = isfinite(ys[c]);
        if (valide[c])
        {
            if (fabs(ys[c]) > Y) Y = fabs(ys[c]);
            premier = 0;
        }
    }
    if (premier) { printf("Aucun point defini.\n"); return; }
    if (Y < 1e-9) Y = 1;
    Y *= 1.08;

    /* 2. grille vide */
    for (l = 0; l < HAUT; l++)
        for (c = 0; c < LARG; c++)
            grille[l][c] = ' ';

    /* 3. axes au centre */
    int ligneZero = HAUT / 2;
    int colZero   = LARG / 2;
    for (c = 0; c < LARG; c++) grille[ligneZero][c] = '-';
    for (l = 0; l < HAUT; l++) grille[l][colZero] = '|';
    grille[ligneZero][colZero] = '+';

    /* 4. courbe, reliee entre colonnes voisines */
    for (c = 0; c < LARG; c++)
    {
        ligne[c] = -1;
        if (!valide[c]) continue;
        l = (int)((Y - ys[c]) / (2 * Y) * (HAUT - 1) + 0.5);
        if (l < 0) l = 0;
        if (l >= HAUT) l = HAUT - 1;
        ligne[c] = l;
        grille[l][c] = '*';

        if (c > 0 && ligne[c - 1] >= 0)
        {
            int a = ligne[c - 1], b = l;
            if (a > b) { int t = a; a = b; b = t; }
            for (k = a; k <= b; k++)
                grille[k][c] = '*';
        }
    }

    printf("\n");
    bordure();
    printf("  y max = %.2f\n", Y);

    for (k = 0; k < PADY; k++) ligneVide();

    for (l = 0; l < HAUT; l++)
    {
        printf("|");
        for (k = 0; k < PADX; k++) printf(" ");
        for (c = 0; c < LARG; c++) printf("%c", grille[l][c]);
        for (k = 0; k < PADX; k++) printf(" ");
        printf("|\n");
    }

    for (k = 0; k < PADY; k++) ligneVide();

    bordure();
    printf("  y min = %.2f\n", -Y);
    printf("x de %.1f a %.1f\n\n", -X, X);
}
