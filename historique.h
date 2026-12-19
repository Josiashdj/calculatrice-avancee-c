#ifndef HISTORIQUE_H_INCLUDED
#define HISTORIQUE_H_INCLUDED

typedef struct{
    char expression[100];
    double resultat;
    char date[30];

}EntreeHistorique;

void ajouterHistorique(char *expression, double resultat);
void afficherHistorique();
void effacerHistorique();
void sauvegarderHistorique();
void chargerHistorique();
void libererHistorique();


#endif // HISTORIQUE_H_INCLUDED
