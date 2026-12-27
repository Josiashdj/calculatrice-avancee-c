#ifndef _WIN32

#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tui.h"
#include "tokenisation.h"
#include "arbre.h"
#include "erreurs.h"

#define MAX_LIGNES 100

static int calculer(char *expression, double ans, double *resultat)
{
    int taille = strlen(expression) + 1;
    Token *tokens = malloc(taille * sizeof(Token));
    int nbTokens = 0, ok = 0;

    if (tokens != NULL && decouperExpression(expression, tokens, &nbTokens, ans))
    {
        Noeud *racine = construireArbre(tokens, nbTokens);
        if (racine != NULL)
        {
            erreurCalcul = 0;
            *resultat = evaluerArbre(racine);
            libererArbre(racine);
            ok = !erreurCalcul;
        }
    }
    free(tokens);
    return ok;
}

void lancerTUI(void)
{
    char saisie[100];
    char message[120] = "(rien pour l'instant)";
    char histo[MAX_LIGNES][120];
    int nbHisto = 0;
    double ans = 0.0, resultat = 0.0;
    int erreur = 0;
    int h, w, i;

    initscr();
    modeSilencieux = 1;
    cbreak();
    keypad(stdscr, TRUE);
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);   /* resultat OK */
    init_pair(2, COLOR_RED,   COLOR_BLACK);   /* erreur */
    init_pair(3, COLOR_CYAN,  COLOR_BLACK);   /* titres */
    getmaxyx(stdscr, h, w);

    WINDOW *fRes  = newwin(5, w, 0, 0);
    WINDOW *fHist = newwin(h - 8, w, 5, 0);
    WINDOW *fSais = newwin(3, w, h - 3, 0);

    while (1)
    {
        /* fenetre resultat */
        werase(fRes);
        box(fRes, 0, 0);
        wattron(fRes, COLOR_PAIR(3));
        mvwprintw(fRes, 0, 2, " Resultat ");
        wattroff(fRes, COLOR_PAIR(3));
        int paire = erreur ? 2 : 1;
        wattron(fRes, COLOR_PAIR(paire));
        mvwprintw(fRes, 2, 2, "%s", message);
        wattroff(fRes, COLOR_PAIR(paire));

        /* fenetre historique : les dernieres lignes qui tiennent */
        werase(fHist);
        box(fHist, 0, 0);
        wattron(fHist, COLOR_PAIR(3));
        mvwprintw(fHist, 0, 2, " Historique ");
        wattroff(fHist, COLOR_PAIR(3));
        int places = (h - 8) - 2;                 /* lignes utiles dans le cadre */
        int debut = (nbHisto > places) ? nbHisto - places : 0;
        for (i = debut; i < nbHisto; i++)
            mvwprintw(fHist, 1 + (i - debut), 2, "%d: %.*s", i + 1, w - 8, histo[i]);

        /* fenetre saisie */
        werase(fSais);
        box(fSais, 0, 0);
        mvwprintw(fSais, 1, 2, "calcul> ");

        wrefresh(fRes);
        wrefresh(fHist);
        wrefresh(fSais);

        echo();
        mvwgetnstr(fSais, 1, 10, saisie, 99);
        noecho();

        if (strcmp(saisie, "exit") == 0) break;
        if (saisie[0] == '\0') continue;

        if (calculer(saisie, ans, &resultat))
        {
            snprintf(message, sizeof(message), "%s = %.4f", saisie, resultat);
            ans = resultat;
            erreur = 0;
            if (nbHisto < MAX_LIGNES)
                snprintf(histo[nbHisto++], 120, "%s = %.4f", saisie, resultat);
        }
        else
        {
            snprintf(message, sizeof(message), "Erreur dans : %s", saisie);
            erreur = 1;
        }
    }

    delwin(fRes);
    delwin(fHist);
    delwin(fSais);
    modeSilencieux = 0;
    endwin();
}


#endif
