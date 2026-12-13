#ifndef GRAPHISMES_H
#define GRAPHISMES_H
#include <SDL2/SDL.h>
#include "common.h"

extern int i;
// extern int j;
extern int k;
extern int l;
extern SDL_Texture** tab_texture;
// extern SDL_Surface** tab_surface;
extern SDL_Renderer** tab_renderer;
extern SDL_Window** tab_window;

int verifierBouton();
int affiche(SDL_Rect rect, char image[], SDL_Renderer* renderer, int retard);
void STOP(Jeu *jeu);
int attendre(int millisecondes);
int afficherVagueSDL(Jeu *jeu, SDL_Renderer* renderer_jeu);
void placerUneTourelle(char type, Jeu* jeu, SDL_Renderer* renderer);
int placementTourelles(SDL_Renderer* renderer, Jeu* jeu);
void afficherEtudiantsSDL(Jeu *jeu, SDL_Renderer* renderer_jeu);
int jouerTourSDL(Jeu *jeu, SDL_Renderer* renderer_jeu, int mode);
int partie(int partie, Jeu* jeu);


#endif