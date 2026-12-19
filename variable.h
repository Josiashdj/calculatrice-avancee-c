#ifndef VARIABLE_H_INCLUDED
#define VARIABLE_H_INCLUDED

#define MAX_VARIABLES 50

typedef struct{
    char nom[20];
    double valeur;
}Variable;

void definirVariable(char *nom, double valeur);
double lireVariable(char *nom);
int variableExiste(char *nom);

#endif
