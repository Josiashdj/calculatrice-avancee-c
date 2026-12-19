#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "historique.h"

EntreeHistorique *historique = NULL;
int capacite = 0;
int nbEntrees = 0;

void ajouterHistorique(char *expression, double resultat)
{
    if (nbEntrees == capacite)
    {
        int nouvelleCapacite = (capacite == 0) ? 10 : capacite * 2;
        EntreeHistorique *temp = realloc(historique,
                                 nouvelleCapacite * sizeof(EntreeHistorique));
        if (temp == NULL)
        {
            printf("Erreur : memoire insuffisante !\n");
            return;
        }
        historique = temp;
        capacite = nouvelleCapacite;
    }

    strcpy(historique[nbEntrees].expression, expression);
    historique[nbEntrees].resultat = resultat;

    time_t maintenant = time(NULL);
    struct tm *t = localtime(&maintenant);
    strftime(historique[nbEntrees].date, 30, "%d/%m/%Y %H:%M:%S", t);

    nbEntrees++;
}

void afficherHistorique()
{
    if (nbEntrees == 0)
    {
        printf("Votre historique de calculs est vide !\n");
        return;
    }
    printf("\n\n\t\t\t ********************* HISTORIQUE DES CALCULS ********************* \n");
    int i;

    for (i=0; i< nbEntrees; i++)
    {
        printf("\t\t\t\t\t   %d:  [%s] :   %s = %.4f\n", i+1,historique[i].date, historique[i].expression, historique[i].resultat);
    }
    printf("\n\t\t\t               ****************************************\n\n");
}

void sauvegarderHistorique()
{
    FILE *fichier = fopen("Historique_de_calculs.txt", "a");
    if (fichier == NULL)
    {
        printf("Erreur : impossible d'ouvrir le fichier !\n");
        return;
    }
    fprintf(fichier, "[%s] %s = %.4f\n",
            historique[nbEntrees-1].date,
            historique[nbEntrees-1].expression,
            historique[nbEntrees-1].resultat);
    fclose(fichier);
}


void chargerHistorique()
{
    FILE *fichier = fopen("Historique_de_calculs.txt", "r");
    if (fichier == NULL)
    {
        return;
    }

    char date[30], expr[100];
    double res;

    while (fscanf(fichier, "[%29[^]]] %99[^=]= %lf\n", date, expr, &res) == 3)
    {
        if (nbEntrees == capacite)
        {
            int nouvelle = (capacite == 0) ? 10 : capacite * 2;
            EntreeHistorique *temp = realloc(historique, nouvelle * sizeof(EntreeHistorique));
            if (temp == NULL) break;
            historique = temp;
            capacite = nouvelle;
        }
        strcpy(historique[nbEntrees].date, date);
        strcpy(historique[nbEntrees].expression, expr);
        historique[nbEntrees].resultat = res;
        nbEntrees++;
    }
    fclose(fichier);
}



void effacerHistorique()
{
    nbEntrees = 0;
    printf("Historique efface avec succes !\n");
}

void libererHistorique()
{
    free(historique);
    historique = NULL;
    nbEntrees = 0;
    capacite = 0;
}
