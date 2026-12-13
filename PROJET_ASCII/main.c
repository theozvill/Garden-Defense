#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "src/jeu.h"
#include "src/menu.h"


int main(void){
    printf("\033[0;0H"); // on se place en haut à gauche
    printf("\033[2J"); // on efface tout
    srand(time(NULL));
    Jeu *jeu = initialisationJeu();
    int continuer = 1;
    while(continuer)
        continuer = menu(jeu);
    
    free(jeu);

    return 0;
}