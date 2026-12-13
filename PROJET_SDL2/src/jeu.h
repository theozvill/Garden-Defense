#ifndef JEU_H
#define JEU_H
#include <SDL2/SDL.h>
#include "common.h"

// PROTOTYPES

Jeu *initialisationJeu(void);
void nettoyageJeu(Jeu *jeu);

int chargerPartie(char *NomFichier, Jeu *jeu);

void survivalMode(Jeu *jeu, SDL_Renderer* renderer);
void genererVague(Jeu *jeu, int nbEtudiants, int vague);

#endif // JEU_H