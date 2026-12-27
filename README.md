# Calculatrice avancée en C

Calculatrice en ligne de commande qui évalue des expressions arithmétiques complexes, avec priorités (PEMDAS), parenthèses, variables, fonctions, historique, grapheur ASCII et interface TUI.

Exemple : `2*(12*4)+4/3` donne `97.3333`.

## Fonctionnalités

- Opérateurs : `+ - * / % ^` (`^` associatif à droite : `2^3^2 = 512`)
- Parenthèses imbriquées, moins unaire (`5*-2`)
- Opérateurs bit à bit : `& | << >> xor`
- Constantes `pi`, `e` et variable `ans` (dernier résultat)
- Fonctions : `sqrt`, `sin`, `cos`, `abs`
- Variables utilisateur : `x = 5` puis `x + 2`
- Fonctions utilisateur : `f(x) = x^2 + 1` puis `f(5)`
- Notation scientifique : `1.5e-3`
- Bases : `0xFF`, `0b1010`, `5#1234` (base 5)
- Conversion du résultat : `255##16` affiche `FF`
- Historique avec date, sauvegardé dans `Historique_de_calculs.txt`
- Messages d'erreur avec la position du caractère fautif
- Mode calcul continu (`exit` pour revenir au menu)
- Mode ligne de commande : `calculatrice.exe "2*(3+4)"`
- Grapheur ASCII centré : `sin(x)`, `x^2`...
- Interface TUI en couleur avec `ncurses` (Linux / WSL uniquement)

## Architecture

Le calcul se fait en trois étapes :

1. **Tokenisation** : le texte est découpé en nombres, opérateurs, parenthèses, fonctions.
2. **Parser récursif** : les tokens deviennent un arbre de syntaxe abstrait (AST), chaque niveau de priorité étant une fonction.
3. **Évaluation récursive** de l'arbre.

L'ancien moteur (Shunting-Yard + pile postfixe) reste dans le projet pour comparaison.

| Fichier | Rôle |
|---|---|
| `main.c` | menu, modes calcul, grapheur |
| `tokenisation.c/.h` | découpage de l'expression |
| `arbre.c/.h` | parser récursif, évaluation et libération de l'AST |
| `organiser_expression.c/.h` | Shunting-Yard (ancien moteur) |
| `evaluation.c/.h` | évaluation postfixe (ancien moteur) |
| `piles.c/.h` | piles dynamiques (`malloc` / `realloc`) |
| `historique.c/.h` | historique dynamique + fichier |
| `variable.c/.h` | table des variables |
| `fonctions.c/.h` | fonctions utilisateur (substitution) |
| `erreurs.c/.h` | messages d'erreur |
| `grapheur.c/.h` | tracé ASCII |
| `tui.c/.h` | interface ncurses (Linux / WSL) |
| `tests.c` | tests unitaires |

## Compilation

### Windows (Code::Blocks / MinGW)

Compiler tous les fichiers **sauf** `tests.c`, `tui.c` et `test_tui.c`.

```bash
gcc -o calculatrice main.c piles.c tokenisation.c organiser_expression.c evaluation.c erreurs.c historique.c variable.c fonctions.c arbre.c grapheur.c -lm
```

### Linux / WSL (avec l'interface TUI)

```bash
sudo apt install build-essential libncurses-dev
gcc -o calc main.c piles.c tokenisation.c organiser_expression.c evaluation.c erreurs.c historique.c variable.c fonctions.c arbre.c grapheur.c tui.c -lncurses -lm
```

### Interface TUI seule (test)

```bash
gcc -o tui_test tui.c test_tui.c tokenisation.c arbre.c erreurs.c variable.c -lncurses -lm
./tui_test
```

### Tests unitaires

Compiler `tests.c` à la place de `main.c`, avec les mêmes fichiers.

## Le TUI et la portabilité

`ncurses.h` n'existe pas sous Windows. Le code TUI est donc isolé avec `_WIN32`, une macro définie automatiquement par MinGW :

```c
/* tui.c : entièrement protégé */
#ifndef _WIN32
#include <ncurses.h>
/* ... code du TUI ... */
#endif
```

```c
/* main.c */
#ifndef _WIN32
    #include "tui.h"
#endif

/* dans le switch */
#ifndef _WIN32
case 8: lancerTUI(); break;
#endif
```

Sous Windows, le fichier `tui.c` est vide à la compilation et l'option 8 n'existe pas. Sous Linux / WSL, elle lance l'interface. L'affichage de l'option 8 dans le menu doit être entouré du même `#ifndef _WIN32`.

## Utilisation

### Menu

```
1- Effectuer un calcul    2- Voir l'historique
3- Effacer l'historique   4- Mode d'utilisation
5- A propos               6- Grapheur
7- Quitter                8- Interface TUI (Linux / WSL)
```

### Exemples

```
calcul> 2*(12*4)+4/3     → 97.3333
calcul> ans*2            → 194.6667
calcul> x = 5
calcul> f(x) = x^2 + 1
calcul> f(3)             → 10
calcul> 0xFF & 0b1010    → 10
calcul> 255##16          → FF
calcul> exit
```

### Ligne de commande

```bash
./calculatrice "2^3^2"     # 512.0000
```

## Limites connues

- L'historique du fichier n'est pas effacé par l'option « Effacer l'historique ».
- Les fonctions utilisateur ne se développent que sur un niveau (`g(x) = f(x)+1` n'est pas supporté).
- La saisie du menu est limitée à 99 caractères.
- Le grapheur ne gère pas encore le zoom.

## Auteur

HOUENAGNON Josias Djossou, étudiant L2 IRT.
GitHub : [houenagnondjossoujosias-a11y](https://github.com/houenagnondjossoujosias-a11y)
