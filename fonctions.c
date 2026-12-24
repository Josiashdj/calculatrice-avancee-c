#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "fonctions.h"

Fonction tableFonctions[MAX_FONCTIONS];
int nbFonctions = 0;

void definirFonction(char *nom, char *param, char *corps)
{
    int i;
    for (i = 0; i < nbFonctions; i++)
    {
        if (strcmp(tableFonctions[i].nom, nom) == 0)   /* existe : on remplace */
        {
            strncpy(tableFonctions[i].param, param, 19);
            tableFonctions[i].param[19] = '\0';
            strncpy(tableFonctions[i].corps, corps, 99);
            tableFonctions[i].corps[99] = '\0';
            return;
        }
    }
    if (nbFonctions < MAX_FONCTIONS)                    /* sinon : on crée */
    {
        strncpy(tableFonctions[nbFonctions].nom, nom, 19);
        tableFonctions[nbFonctions].nom[19] = '\0';
        strncpy(tableFonctions[nbFonctions].param, param, 19);
        tableFonctions[nbFonctions].param[19] = '\0';
        strncpy(tableFonctions[nbFonctions].corps, corps, 99);
        tableFonctions[nbFonctions].corps[99] = '\0';
        nbFonctions++;
    }
}

int fonctionExiste(char *nom)
{
    int i;
    for (i = 0; i < nbFonctions; i++)
    {
        if (strcmp(tableFonctions[i].nom, nom) == 0)
            return 1;
    }
    return 0;
}

void substituer(char *corps, char *param, char *argument, char *sortie, int taille)
{
    int k = 0, i = 0;
    int lp = strlen(param);
    sortie[0] = '\0';
    while (corps[i] != '\0' && k < taille - 1)
    {
        /* le paramètre est-il ici, sans lettre collée avant ou après ? */
        if (strncmp(corps + i, param, lp) == 0
            && !isalpha(corps[i + lp])
            && (i == 0 || !isalpha(corps[i - 1])))
        {
            k += snprintf(sortie + k, taille - k, "(%s)", argument);
            i += lp;
        }
        else
        {
            sortie[k++] = corps[i++];
            sortie[k] = '\0';
        }
    }
}


void developperFonctions(char *expression, char *resultat, int taille)
{
    int i = 0, k = 0;
    resultat[0] = '\0';

    while (expression[i] != '\0' && k < taille - 1)
    {
        if (isalpha(expression[i]))
        {
            /* 1. lire le mot */
            char nom[20];
            int n = 0;
            while (isalpha(expression[i]) && n < 19)
                nom[n++] = expression[i++];
            nom[n] = '\0';

            /* 2. fonction connue suivie de '(' ? */
            if (fonctionExiste(nom) && expression[i] == '(')
            {
                /* compter les parenthèses */
                int profondeur = 1;
                int debut = i + 1;
                int j = debut;
                while (expression[j] != '\0' && profondeur > 0)
                {
                    if (expression[j] == '(') profondeur++;
                    if (expression[j] == ')') profondeur--;
                    j++;
                }

                /* argument = expression[debut .. j-2] */
                char argument[100];
                int la = (j - 1) - debut;
                if (la < 0) la = 0;
                if (la > 99) la = 99;
                strncpy(argument, expression + debut, la);
                argument[la] = '\0';

                /* retrouver la fonction */
                int f;
                for (f = 0; f < nbFonctions; f++)
                    if (strcmp(tableFonctions[f].nom, nom) == 0) break;

                char corps[200];
                substituer(tableFonctions[f].corps, tableFonctions[f].param,
                           argument, corps, sizeof(corps));

                k += snprintf(resultat + k, taille - k, "(%s)", corps);
                i = j;                 /* on saute f(...) entier */
            }
            else
            {
                /* 3. mot ordinaire : recopier tel quel */
                k += snprintf(resultat + k, taille - k, "%s", nom);
            }
        }
        else
            resultat[k++] = expression[i++];
    }
    resultat[k] = '\0';
}
