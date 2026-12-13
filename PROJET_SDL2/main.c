
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "src/jeu.h"
#include "src/etudiants.h"
#include "src/tourelles.h"
#include "src/common.h"
#include "src/graphismes.h"



int i = 0;
int k = 0;
int l = 0;
SDL_Texture** tab_texture = NULL;
SDL_Renderer** tab_renderer = NULL;
SDL_Window** tab_window = NULL;




int main(){
    Jeu *jeu = initialisationJeu();
    srand(time(NULL));  // On plante la graine pour l'aléatoire

    //Initialisation
    if(0 != SDL_Init(SDL_INIT_VIDEO)){
        printf("ERREUR : %s\n", SDL_GetError());
        printf("Le jeu va se fermer.\n");
        STOP(jeu);
    }
    
    char *base = SDL_GetBasePath();
    if (base) {
        chdir(base);
        SDL_free(base);
    }


    tab_texture = malloc(sizeof(SDL_Texture*));
    tab_renderer = malloc(sizeof(SDL_Renderer*));
    tab_window = malloc(sizeof(SDL_Window*));

    //Création acceuil
    const int largeur = 1024, longueur = 1024;
    SDL_Window* acceuil = NULL;
    acceuil = SDL_CreateWindow("Etudiants Pas CONTENTS", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, largeur, longueur, SDL_WINDOW_SHOWN);
    
    tab_window[l] = acceuil;
    l++;
    SDL_Window** tab_window2 = realloc(tab_window, (l+1)*sizeof(SDL_Window*));
    tab_window = tab_window2;


    if (acceuil == NULL){
        printf("ERREUR : %s\n", SDL_GetError());
        STOP(jeu);
    }
    
    //Renderer acceuil
    SDL_Renderer* renderer = NULL;
    renderer = SDL_CreateRenderer(acceuil, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_PRESENTVSYNC);
    tab_renderer[k] = renderer;
    k++;
    SDL_Renderer** tab_renderer2 = realloc(tab_renderer, (k+1)*sizeof(SDL_Renderer*));
    tab_renderer = tab_renderer2;

    if (renderer == NULL){
        printf("ERREUR : %s\n", SDL_GetError());
        STOP(jeu);
    }
    //

    

        
    

    //Affichage du fond
    SDL_Rect rect_fond = {0, 0, largeur, longueur};
    char* img_fond = "Images/Final.bmp";
    if (affiche(rect_fond, img_fond, renderer, 0) == -1){
        STOP(jeu);
    }


    //On rentre dans la bloucle en attente d'une action
    SDL_Event event;
    int tourne = 1;
    int retour = 1;
    while(tourne){
        SDL_PollEvent(&event);
        if(event.type == SDL_QUIT){break;}//Quitter
        else if (event.type == SDL_MOUSEBUTTONDOWN){ //Clique
                int x, y;
                int x1 = 175, x2 = 275, y1 = 830, y2 = 975;
                int decal = 70*2;
                SDL_GetMouseState(&x, &y);
                //Bouton 1 à 5
                if (x >= x1 && x <= x2 && y >= y1 && y <= y2){SDL_HideWindow(acceuil); retour =  partie(1, jeu);}
                if (x >= decal+x1 && x <= decal+x2 && y >= y1 && y <= y2){SDL_HideWindow(acceuil); retour = partie(2, jeu);}
                if (x >= 2*decal+x1 && x <= 2*decal+x2 && y >= y1 && y <= y2){SDL_HideWindow(acceuil); retour = partie(3, jeu);}
                if (x >= 3*decal+x1 && x <= 3*decal+x2 && y >= y1 && y <= y2){SDL_HideWindow(acceuil); retour = partie(4, jeu);}
                if (x >= 4*decal+x1 && x <= 4*decal+x2 && y >= y1 && y <= y2){SDL_HideWindow(acceuil); retour = partie(5, jeu);}
                if (x >= 36 && x <= 114 && y >= 26 && y <= 100){SDL_HideWindow(acceuil); retour = partie(6, jeu);}    // Mode survival
                if (y >= longueur-50 && y <= longueur){SDL_HideWindow(acceuil); retour = partie(7, jeu);}   // Sauvegarde
                if (x >= 928 && x <= 1000 && y >= 26 && y <= 97){SDL_HideWindow(acceuil); retour = 0;}  // Quitter
        }
        if (retour == 1){
            SDL_RenderPresent(renderer);
            SDL_ShowWindow(acceuil);
            tourne = 1;
        }else if (retour == 0){
            tourne = 0;
        }
    }
    //Netoyage
    STOP(jeu);

    return 0;
 }



