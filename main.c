#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "piles.h"
#include "tokenisation.h"
#include "organiser_expression.h"
#include "erreurs.h"
#include "evaluation.h"
#include "historique.h"
#include <ctype.h>
#include "variable.h"
#include "fonctions.h"
#include "arbre.h"

char *nettoyerNom(char *nom)
{
    while (isspace(*nom)) nom++;

    int fin = strlen(nom) - 1;
    while (fin >= 0 && isspace(nom[fin])){
        nom[fin] = '\0';
        fin--;
    }
    return nom;
}


void afficherBase(long n, int base)
{
    char chiffres[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char tampon[70];
    int k = 0;

    if (n == 0) { printf("0"); return; }
    if (n < 0) { printf("-"); n = -n; }

    while (n > 0)
    {
        tampon[k++] = chiffres[n % base];
        n /= base;
    }
    while (k > 0)
        printf("%c", tampon[--k]);
}



int main(int argc, char *argv[])
{
    double ans = 0.0;
    if (argc == 2)
    {
        int nbTokens = 0;
        int nbSortie = 0;
        double resultat;

        int taille = strlen(argv[1]) + 1;
        Token *tokens = malloc(taille * sizeof(Token));
        Token *sortie = malloc(taille * sizeof(Token));
        char *expression = malloc(taille);

        if (tokens == NULL || sortie == NULL || expression == NULL)
        {
            printf("Erreur : memoire insuffisante !\n");
            free(tokens);
            free(sortie);
            free(expression);
            return 1;
        }

        strcpy(expression, argv[1]);

        if (decouperExpression(expression, tokens, &nbTokens, ans))
        {
            Noeud *racine = construireArbre(tokens, nbTokens);
            if (racine != NULL)
            {
                resultat = evaluerArbre(racine);
                libererArbre(racine);
                printf("\n\tResultat : %.4f\n\n", resultat);
            }
            else
            {
                printf("\n\tErreur de syntaxe.\n\n");
            }
        }

        free(tokens);
        free(sortie);
        free(expression);
        return 0;
    }
    else
    {
        /* tout ton do while ici */
        printf("\t==========================================================================================================\n\t||\t\t\t\t\t\t\t\t\t\t\t\t\t||");
        printf("\n\t|| \t\t\t  ********* Bienvenue sur notre CALCULATRICE***********\t\t\t\t|| \n\t||\t\t\t\t\t\t\t\t\t\t\t\t\t||\n \t||\t\t *********Veuillez choisir le type d'opperation que vous voulez !*********\t\t||\n\t||\t\t\t\t\t\t\t\t\t\t\t\t\t||\n\t========================================================================================================== \n\n");
        int choix = 0;
        chargerHistorique();
        do
        {
            /* menu... */
            printf("\n\t \t \t 1- Effectuer un calcul \t \t  2- Voir l'historique \n\n \t \t \t 3- Effacer l'historique \t \t  4- Mode d'utilisation \n\n \t \t \t 5- A propos \t \t \t\t  6-Quitter \n   \n\n");
            printf("\n \t\tVeuillez entrer votre choix !\t");

            if (scanf("%d", &choix) !=1)
            {
                printf("\nERREUR : veuillez entrer un chiffre entre 1 et 6 !\n");
                while(getchar() != '\n');
                choix = 0;
            }
            else
            {
                while(getchar() != '\n');
            }

            switch (choix)
            {
                case 1:
                    {

                        char expression[100];
                        int nbTokens = 0;
                        int nbSortie = 0;
                        double  resultat;

                        printf("\nVeuillez entrer votre calcul:\t");
                        //scanf(" %[^\n]", expression);
                        fgets(expression, 100, stdin);
                        expression[strcspn(expression, "\n")] = '\0';
                        if (expression[0] == '\0')
                        {
                            afficherErreur(EXPRESSION_VIDE, "", 0);
                            break;
                        }

                        char *egal = strchr(expression, '=');
                        char *calcul = expression;
                        char *nom = NULL;

                        if (egal != NULL)
                        {
                            *egal = '\0';
                            char *parenG = strchr(expression, '(');
                            if (parenG != NULL)                    /* f(x) = ... */
                            {
                                char nomF[20], paramF[20];
                                char *parenD = strchr(parenG, ')');
                                if (parenD == NULL) { printf("Erreur : definition invalide.\n"); break; }
                                *parenG = '\0'; *parenD = '\0';
                                strcpy(nomF, nettoyerNom(expression));
                                strcpy(paramF, nettoyerNom(parenG + 1));
                                definirFonction(nomF, paramF, egal + 1);
                                printf("\n \tFonction %s(%s) definie.\n\n", nomF, paramF);

                                break;
                            }
                            nom = nettoyerNom(expression);
                            calcul = egal + 1;
                        }
                        int baseSortie = 0;
                        char *dieses = strstr(calcul, "##");
                        if (dieses != NULL)
                        {
                            *dieses = '\0';
                            baseSortie = atoi(dieses + 2);
                            if (baseSortie < 2 || baseSortie > 36)
                            {
                                printf("Erreur : la base doit etre entre 2 et 36.\n");
                                break;
                            }
                        }
                        char developpe[400];
                        developperFonctions(calcul, developpe, sizeof(developpe));
                        calcul = developpe;
                        int taille = strlen(calcul) + 1;
                        Token *tokens = malloc(taille * sizeof(Token));
                        Token *sortie = malloc(taille * sizeof(Token));
                        if (tokens == NULL || sortie == NULL)
                        {
                            printf("Erreur : memoire insuffisante !\n");
                            free(tokens);
                            free(sortie);
                            break;
                        }
                        if (decouperExpression(calcul, tokens, &nbTokens, ans))
                        {
                           Noeud *racine = construireArbre(tokens, nbTokens);
                            if (racine != NULL)
                            {
                                erreurCalcul = 0;
                                resultat = evaluerArbre(racine);
                                libererArbre(racine);

                                if (!erreurCalcul)                    /* ← on n'affiche que si tout va bien */
                                {
                                    if (baseSortie != 0)
                                    {
                                        printf("\n \tResultat (base %d) : ", baseSortie);
                                        afficherBase((long)resultat, baseSortie);
                                        printf("\n\n");
                                    }
                                    else
                                    {
                                        printf("\n \tResultat : %.4f\n\n", resultat);
                                    }
                                    if (nom != NULL)
                                        definirVariable(nom, resultat);

                                    ajouterHistorique(calcul, resultat);
                                    sauvegarderHistorique();
                                    ans = resultat;
                                }
                            }
                            else
                            {
                                printf("\n \tErreur de syntaxe.\n\n");
                            }
                        }
                        if (decouperExpression(calcul, tokens, &nbTokens, ans))
                        {
                            free(tokens);
                            free(sortie);
                            break;
                        }

                }

                case 2:
                    afficherHistorique();
                    break;

                case 3:
                    effacerHistorique();
                    break;

                case 4:
                    {
                        printf("\n\t==========================================\n");
                        printf("\t||         MODE D'UTILISATION           ||\n");
                        printf("\t==========================================\n");
                        printf("\t|| Operateurs supportes :               ||\n");
                        printf("\t||   (+)   Addition                     ||\n");
                        printf("\t||   (-)   Soustraction                 ||\n");
                        printf("\t||   (*)   Multiplication               ||\n");
                        printf("\t||   (/)   Division                     ||\n");
                        printf("\t||   (^)   Puissance                    ||\n");
                        printf("\t||                                      ||\n");
                        printf("\t|| Exemples :                           ||\n");
                        printf("\t||   2 * (12 * 4) + 4 / 3               ||\n");
                        printf("\t||   (10 + 5) * 2 - 8 / 4               ||\n");
                        printf("\t||   2 ^ 10                             ||\n");
                        printf("\t||                                      ||\n");
                        printf("\t||                                      ||\n");
                        printf("\t|| Autres :                             ||\n");
                        printf("\t||   %%  modulo     sqrt(16)  pi  e  ans ||\n");
                        printf("\t||   x = 5  (variable)   1.5e-3         ||\n");
                        printf("\t|| Conversion en base 10 :              ||\n");
                        printf("\t||   0xFF     hexadecimal  (255)        ||\n");
                        printf("\t||   0b1010   binaire      (10)         ||\n");
                        printf("\t||   5#1234   base 5       (194)        ||\n");
                        printf("\t||                                      ||\n");
                        printf("\t|| Conversion base à base :             ||\n");
                        printf("\t||   255##16        -> FF               ||\n");
                        printf("\t||   10##2          -> 1010             ||\n");
                        printf("\t||   (2+3)*4##2     -> 10100            ||\n");
                        printf("\t|| Bits : & | << >> xor                 ||\n");
                        printf("\t|| Fonctions : f(x) = x^2+1 puis f(5)    ||\n");
                        printf("\t==========================================\n\n");
                        break;
                    }

                case 5:
                    {
                        printf("\n\t==========================================\n");
                        printf("\t||              A PROPOS                ||\n");
                        printf("\t==========================================\n");
                        printf("\t|| Nom    : HOUENAGNON Josias Djossou   ||\n");
                        printf("\t|| Statut : Etudiant L1 IRT             ||\n");
                        printf("\t|| Mail   : houenagnondjossoujosias     ||\n");
                        printf("\t||          @gmail.com                  ||\n");
                        printf("\t|| GitHub : houenagnondjossou           ||\n");
                        printf("\t||          josias-a11y                 ||\n");
                        printf("\t||                                      ||\n");
                        printf("\t|| Description :                        ||\n");
                        printf("\t|| Calculatrice evaluant des            ||\n");
                        printf("\t|| expressions complexes avec           ||\n");
                        printf("\t|| gestion des priorites (PEMDAS)       ||\n");
                        printf("\t==========================================\n\n");
                        break;
                    }

                case 6:
                    printf("MERCI D'AVOIR TESTER NOTRE PROGRAMME ! ");
                    break;

                default: printf("Choix invalide !\n");
            }
        } while (choix != 6);
        void libererHistorique();
    }
    return 0;
    }



    /*Token tokens[50];
    int nbTokens = 0;
    char expression[] = "2*(12*4)+4/3";
    decouperExpression(expression, tokens, &nbTokens);
    / après decouperExpression() /
    Token sortie[50];
    int nbSortie = 0;

    organiserExpression(tokens, nbTokens, sortie, &nbSortie);
    double resultat = evaluerExpression(sortie, nbSortie);
    printf("Resultat : %.4f\n", resultat); */

