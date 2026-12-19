#ifndef TOKENISATION_H_INCLUDED
#define TOKENISATION_H_INCLUDED

typedef enum {
    NUM,
    OP,
    PAR_OUV,
    PAR_FER,
    FUNC,       /* sqrt abs cos sin */
} TypeToken;

typedef struct {
    TypeToken type;
    double    valeur;
    char      symbole;
    char    nomFonction[10];
} Token;

int decouperExpression(char *expression, Token *tokens, int *nbTokens, double ans);
int comparerSansCasse(char *s1, char *s2);

#endif // TOKENISATION_H_INCLUDED
