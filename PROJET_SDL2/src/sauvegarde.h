#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "common.h"
#include <SDL2/SDL.h>

// PROTOTYPES

void sauvegarder(char *NomFichier, Jeu *jeu);
void chargerSauvegarde(char *NomFichier, Jeu *jeu, SDL_Renderer* renderer);

void meilleurScore(Jeu *jeu);
void afficherMeilleurScore(char *fichier);


#endif // SAUVEGARDE_H