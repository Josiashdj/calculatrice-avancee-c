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
#include "grapheur.h"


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
    #ifndef _WIN32
        #include "tui.h"
    #endif
    double ans = 0.0;
    if (argc == 2)
    {
        int nbTokens = 0;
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
        printf("\t==========================================================================================================\n\t||\t\t\t\t\t\t\t\t\t\t\t\t\t||");
        printf("\n\t|| \t\t\t  ********* Bienvenue sur notre CALCULATRICE***********\t\t\t\t|| \n\t||\t\t\t\t\t\t\t\t\t\t\t\t\t||\n \t||\t\t *********Veuillez choisir le type d'opperation que vous voulez !*********\t\t||\n\t||\t\t\t\t\t\t\t\t\t\t\t\t\t||\n\t========================================================================================================== \n\n");
        int choix = 0;
        chargerHistorique();
        do
        {
            printf("\n\t \t \t 1- Effectuer un calcul \t \t  2- Voir l'historique \n\n \t \t \t 3- Effacer l'historique \t \t  4- Mode d'utilisation \n\n \t \t \t 5- A propos \t \t \t\t  6-Grapheur \n\n \t \t \t 7-Quitter \n   \n\n");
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
                    printf("\n\tMode calcul : tapez 'exit' ou '\\0' pour revenir au menu.\n");

                    while (1)
                    {
                        char expression[100];
                        int nbTokens = 0;
                        double resultat;

                        printf("\ncalcul> ");
                        if (fgets(expression, 100, stdin) == NULL) break;
                        expression[strcspn(expression, "\n")] = '\0';

                        if (strcmp(expression, "exit") == 0 || strcmp(expression, "\\0") == 0)
                            break;

                        if (expression[0] == '\0')
                        {
                            afficherErreur(EXPRESSION_VIDE, "", 0);
                            continue;
                        }

                        char *egal = strchr(expression, '=');
                        char *calcul = expression;
                        char *nom = NULL;

                        if (egal != NULL)
                        {
                            *egal = '\0';
                            char *parenG = strchr(expression, '(');
                            if (parenG != NULL)
                            {
                                char nomF[20], paramF[20];
                                char *parenD = strchr(parenG, ')');
                                if (parenD == NULL) { printf("Erreur : definition invalide.\n"); continue; }
                                *parenG = '\0'; *parenD = '\0';
                                strcpy(nomF, nettoyerNom(expression));
                                strcpy(paramF, nettoyerNom(parenG + 1));
                                definirFonction(nomF, paramF, egal + 1);
                                printf("\n \tFonction %s(%s) definie.\n", nomF, paramF);
                                continue;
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
                                continue;
                            }
                        }

                        char developpe[400];
                        developperFonctions(calcul, developpe, sizeof(developpe));
                        calcul = developpe;

                        int taille = strlen(calcul) + 1;
                        Token *tokens = malloc(taille * sizeof(Token));
                        if (tokens == NULL)
                        {
                            printf("Erreur : memoire insuffisante !\n");
                            continue;
                        }

                        if (decouperExpression(calcul, tokens, &nbTokens, ans))
                        {
                            Noeud *racine = construireArbre(tokens, nbTokens);
                            if (racine != NULL)
                            {
                                erreurCalcul = 0;
                                resultat = evaluerArbre(racine);
                                libererArbre(racine);

                                if (!erreurCalcul)
                                {
                                    if (baseSortie != 0)
                                    {
                                        printf("\n \tResultat (base %d) : ", baseSortie);
                                        afficherBase((long)resultat, baseSortie);
                                        printf("\n");
                                    }
                                    else
                                        printf("\n \tResultat : %.4f\n", resultat);

                                    if (nom != NULL) definirVariable(nom, resultat);
                                    ajouterHistorique(calcul, resultat);
                                    sauvegarderHistorique();
                                    ans = resultat;
                                }
                            }
                            else
                                printf("\n \tErreur de syntaxe.\n");
                        }
                        free(tokens);
                    }
                    break;                                           /* ferme le case 1 */
                }
                /*case 1:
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
                            if (parenG != NULL)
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

                                if (!erreurCalcul)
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

                } */

                case 2:
                    afficherHistorique();
                    break;

                case 3:
                    effacerHistorique();
                    break;

                case 4:
                    {
                        printf("\n\t==================================================================\n");
                        printf("\t||\t\t         MODE D'UTILISATION            \t\t||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 1. CALCULER (option 1)                                       ||\n");
                        printf("\t||   Tape ton calcul puis Entree. Tape 'exit' pour              ||\n");
                        printf("\t||   revenir au menu. Tu peux enchainer les calculs.            ||\n");
                        printf("\t||   Exemple : 2*(12*4)+4/3   ->  97.3333                       ||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 2. OPERATEURS                                                ||\n");
                        printf("\t||   +  addition         -  soustraction                        ||\n");
                        printf("\t||   *  multiplication   /  division                            ||\n");
                        printf("\t||   %%  modulo (reste)   ^  puissance                           ||\n");
                        printf("\t||   Les parentheses et le moins unaire marchent :              ||\n");
                        printf("\t||   (10+5)*2   et   5*-2                                       ||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 3. CONSTANTES ET RESULTAT PRECEDENT                          ||\n");
                        printf("\t||   pi  e  ans (= dernier resultat)                            ||\n");
                        printf("\t||   Exemple : 2*pi    puis    ans+1                            ||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 4. FONCTIONS MATHEMATIQUES                                   ||\n");
                        printf("\t||   sqrt(16)  abs(-5)  sin(0)  cos(pi)                         ||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 5. VARIABLES ET FONCTIONS A TOI                              ||\n");
                        printf("\t||   x = 5            cree la variable x                        ||\n");
                        printf("\t||   x + 2            -> 7                                      ||\n");
                        printf("\t||   f(x) = x^2 + 1   cree la fonction f                        ||\n");
                        printf("\t||   f(3)             -> 10                                     ||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 6. NOMBRES SPECIAUX                                          ||\n");
                        printf("\t||   1.5e-3    notation scientifique                            ||\n");
                        printf("\t||   0xFF      hexadecimal (255)                                ||\n");
                        printf("\t||   0b1010    binaire (10)                                     ||\n");
                        printf("\t||   5#1234    base 5 (194)                                     ||\n");
                        printf("\t==================================================================\n");

                        printf("\t|| 7. CONVERTIR UN RESULTAT                                     ||\n");
                        printf("\t||   Ajoute ##base a la fin (2 a 36) :                          ||\n");
                        printf("\t||   255##16   ->  FF                                           ||\n");
                        printf("\t||   10##2     ->  1010                                         ||\n");
                        printf("\t==================================================================\n");
                        printf("\t|| 8. OPERATIONS SUR LES BITS                                   ||\n");
                        printf("\t||   &  ET     |  OU     xor  OU exclusif                       ||\n");
                        printf("\t||   <<  decalage gauche   >>  decalage droite                  ||\n");
                        printf("\t||   Exemple : 12&10  ->  8     1<<4  ->  16                    ||\n");
                        printf("\t==================================================================\n");
                        printf("\t|| 9. GRAPHEUR (option 6)                                       ||\n");
                        printf("\t||   Ecris une expression en x (ex: sin(x)),                    ||\n");
                        printf("\t||   puis xmin et xmax (ex: -6 6).                              ||\n");
                        printf("\t==================================================================\n");
                        printf("\t|| 10. LIGNE DE COMMANDE\n");
                        printf("\t||    calculatrice.exe \"2*(3+4)\"                                ||\n");
                        printf("\t==================================================================\n");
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
                    {
                        printf("\n\n\t\t\t\t======*\t\t\t\t\t \t            *======\n");
                        printf("\t\t\t\t\t======*\t\t\t\t\t    *======\n");
                        printf("\t\t\t\t\t\t************* Grapheur *************\n");
                        printf("\t\t\t\t\t======*\t\t\t\t\t    *======\n");
                        printf("\t\t\t\t======*\t\t\t\t\t \t            *======\n\n");
                    }

                case 7:
                    {
                        char expr[100];
                        double xmin, xmax;

                        printf("\nExpression en x (ex: x^2) : ");
                        fgets(expr, 100, stdin);
                        expr[strcspn(expr, "\n")] = '\0';

                        printf("xmin et xmax (ex: -5 5) : ");
                        if (scanf("%lf %lf", &xmin, &xmax) != 2 || xmin >= xmax)
                            printf("Erreur : intervalle invalide.\n");
                        else
                            tracer(expr, xmin, xmax);

                        while (getchar() != '\n');
                        break;
                    }
                #ifndef _WIN32
                case 8: lancerTUI(); break;
                #endif

                default: printf("Choix invalide !\n");
            }
        } while (choix != 7);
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

