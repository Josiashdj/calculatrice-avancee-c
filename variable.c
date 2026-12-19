#include <stdio.h>
#include <string.h>
#include "variable.h"

Variable tableVariables[MAX_VARIABLES];
int nbVariables = 0;

int variableExiste(char *nom)
{
    int i;
    for (i = 0; i < nbVariables; i++)
    {
        if (strcmp(tableVariables[i].nom, nom) == 0)
            return 1;
    }
    return 0;
}

void definirVariable(char *nom, double valeur)
{
    int i;
    for (i = 0; i < nbVariables; i++)
    {
        if (strcmp(tableVariables[i].nom, nom) == 0)
        {
            tableVariables[i].valeur = valeur;  /* elle existe : on met à jour */
            return;
        }
    }
    if (nbVariables < MAX_VARIABLES)            /* sinon : on en crée une */
    {
        strncpy(tableVariables[nbVariables].nom, nom, 19);
        tableVariables[nbVariables].nom[19] = '\0';
        tableVariables[nbVariables].valeur = valeur;
        nbVariables++;
    }
}

double lireVariable(char *nom)
{
    int i;
    for (i = 0; i < nbVariables; i++)
    {
        if (strcmp(tableVariables[i].nom, nom) == 0)
            return tableVariables[i].valeur;
    }
    return 0.0;
}
