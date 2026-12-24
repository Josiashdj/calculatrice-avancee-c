#ifndef FONCTIONS_H_INCLUDED
#define FONCTIONS_H_INCLUDED

#define MAX_FONCTIONS 20

typedef struct {
    char nom[20];       /* f */
    char param[20];     /* x */
    char corps[100];    /* x^2 + 1 */
} Fonction;

void definirFonction(char *nom, char *param, char *corps);
int  fonctionExiste(char *nom);
void developperFonctions(char *expression, char *resultat, int taille);

#endif // FONCTIONS_H_INCLUDED
