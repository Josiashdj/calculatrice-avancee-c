#ifndef PILES_H_INCLUDED
#define PILES_H_INCLUDED

#define CAPACITE_MAX 100
typedef struct {
    double *nombres;
    int indiceSommet;
    int capacite;
} PileNombres;

typedef struct {
    char *operateurs;
    int indiceSommet;
    int capacite;
} PileOperateurs;

void libererNombres(PileNombres *pile);
void libererOperateurs(PileOperateurs *pile);





/* prototypes PileNombres */
void   initialiserNombres(PileNombres *pile);
int    pileNombresEstVide(PileNombres *pile);
void   empilerNombre(PileNombres *pile, double nombre);
double depilerNombre(PileNombres *pile);
double lireSommetNombre(PileNombres *pile);

/* prototypes PileOperateurs */
void initialiserOperateurs(PileOperateurs *pile);
int  pileOperateursEstVide(PileOperateurs *pile);
void empilerOperateur(PileOperateurs *pile, char operateur);
char depilerOperateur(PileOperateurs *pile);
char lireSommetOperateur(PileOperateurs *pile);
#endif // PILES_H_INCLUDED
