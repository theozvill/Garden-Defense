#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include "graphismes.h"
#include "jeu.h"
#include "sauvegarde.h"
#include "etudiants.h"
#include "tourelles.h"



//On vérifie si le joueur clique sur un des boutons en haut a droite pendant la partie 
int verifierBouton(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
            if (event.type == SDL_QUIT){
                return 0;
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN){
                int a, b;
                SDL_GetMouseState(&a, &b);
                if ( a >= 823 && a <= 876 && b >= 25 && b <= 79){ // Quitter
                    return 0;
                }else if ( a >= 746 && a <= 796 && b >= 28 && b <= 80){ // Sauvegarder partie
                    return 3;
                }else if ( a >= 668 && a <= 720 && b >= 27 && b <= 80){ // retour menu
                    return 2;
                }
            }
    }
    return -1;
}




//Arreter et Nettoyer 
void STOP(Jeu *jeu){
    for (int p = 0; p < i; p++) {
        if (tab_texture[p] != NULL){
            SDL_DestroyTexture(tab_texture[p]);
        }
    }

   
    for (int p = 0; p < k; p++){
        if (tab_renderer[p] != NULL){
            SDL_DestroyRenderer(tab_renderer[p]);
        }
    }

    for (int p = 0; p < l; p++){
        if (tab_window[p] != NULL){
            SDL_DestroyWindow(tab_window[p]);
        }
    }


    free(tab_texture);
    free(tab_renderer);
    free(tab_window);

    SDL_Quit();
    nettoyageJeu(jeu);
    free(jeu);
    exit(0);
}


// Remplacement de SDL_Delay qui inclue et renvoie la valeur de verifierBouton()
int attendre(int millisecondes) {
    Uint32 start = SDL_GetTicks();
    int a;
    while (SDL_GetTicks() - start < (Uint32)millisecondes) {
        a = verifierBouton();
        if(a == 0) return 0;
        if(a == 2) return 2;
        if(a == 3) return 3;
        SDL_Delay(1);  
    }
    return 1;
}


// Fonction d'affichage d'une image
int affiche(SDL_Rect rect, char image[], SDL_Renderer* renderer, int retard){
    //Surface
    SDL_Surface* surface = NULL;
    surface = SDL_LoadBMP(image);
       


    if (surface == NULL){
        printf("ERREUR : %s\n", SDL_GetError());
        return -1;
    }
       
    //Texture du titre
    SDL_Texture* texture = NULL;
    texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (texture == NULL){
        printf("ERREUR : %s\n", SDL_GetError());
        return -1;
    }
    //Affichage
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_RenderPresent(renderer);


    tab_texture[i] = texture;
    i++;
    SDL_Texture** tab_texture2 = realloc(tab_texture, (i+1)*sizeof(SDL_Texture*));
    tab_texture = tab_texture2;
   

    if(retard != 0){
        attendre(retard); // Attendre le temps "retard"
    }
    return 0;
}


// Affiche une vague
int afficherVagueSDL(Jeu *jeu, SDL_Renderer* renderer_jeu){   
    int base_x = 45;
    int base_y = 550; // x et y qui correspondent au placement en haut a gauche
    int espace_x = 120; 
    int espace_y = 125; // Espacement entre deux monstres

    // Placer les ennemis
    Etudiant* ennemi = jeu->etudiants;
    while (ennemi != NULL){
        if(verifierBouton() == 0) STOP(jeu);
        if(verifierBouton() == 2) return 2;
        int x = ennemi->tour;
        int y = ennemi->ligne;
        char* img_ennemi = NULL;
        switch (ennemi->type){
            case 'Z':
                img_ennemi = "Images/ImgBase.bmp";
                break;
            case 'R':
                img_ennemi = "Images/ImgRapide.bmp";
                break;
            case 'T':
                img_ennemi = "Images/ImgTank.bmp";
                break;
            case 'K':
                img_ennemi = "Images/ImgKamikaze.bmp";
                break;
            case 'A':
                img_ennemi = "Images/ImgAleatoire.bmp";
                break;
            case 'S':
                img_ennemi = "Images/ImgSauteur.bmp";
                break;
            default:
                printf("ERREUR : On cherche un ennemi qui n'existe pas :c");
                STOP(jeu);
        }
        if (ennemi->tour >= 16 && ennemi->tour%15 == 1){ // la vague est trop longue pour etre afficher en une fois 
            attendre(1000);
            SDL_RenderClear(renderer_jeu);
            SDL_Rect rect_jeu2 = {0, 0, 450*2, 450*2};
            char* img_jeu2 = "Images/PlateauTourelles.bmp";
            if (affiche(rect_jeu2, img_jeu2, renderer_jeu, 0) == -1){
                STOP(jeu);
            }
            SDL_RenderPresent(renderer_jeu);
            x = 1;
        }
        else if (ennemi->tour >= 17){
            x = ennemi->tour%15;
            if (x == 0){
                x = 15;
            }
        }

        SDL_Rect rect_ennemi = {(base_x + (espace_x * (x-1)))/2, (base_y + (espace_y * (y-1)))/2, 19*2, 29*2}; // Placement du méchant
        if (affiche(rect_ennemi, img_ennemi, renderer_jeu, 50) == -1){
            STOP(jeu);
        }
        SDL_RenderPresent(renderer_jeu);
        ennemi = ennemi->next;
    }
    int retour = attendre(5000); //Temps pour voir la vague
    if(retour == 2) return 2;
    else if (retour == 0) STOP(jeu);

    SDL_RenderClear(renderer_jeu);
    SDL_Rect rect_jeu2 = {0, 0, 450*2, 450*2};
    char* img_jeu2 = "Images/PlateauTourelles.bmp";
    if (affiche(rect_jeu2, img_jeu2, renderer_jeu, 0) == -1){
        STOP(jeu);
    }
    SDL_RenderPresent(renderer_jeu);
    attendre(10);  

    return 1;
}


// Fonction pour placer une tourelle apres l'avoir selectionne avec placementTourelles()
void placerUneTourelle(char type, Jeu* jeu, SDL_Renderer* renderer) {
    int prix = 0;
    int PV = 0;
    int degats = 0;


    switch (type) {
        case TOURELLE_BASE:
            prix = PRIX_TOURELLE_BASE;
            PV = PV_TOURELLE_BASE;
            degats = DEGATS_TOURELLE_BASE;
            break;
        case TOURELLE_RALENTISSEUR:
            prix = PRIX_TOURELLE_RALENTISSEUR;
            PV = PV_TOURELLE_RALENTISSEUR;
            degats = DEGATS_TOURELLE_RALENTISSEUR;
            break;
        case TOURELLE_MINE:
            prix = PRIX_TOURELLE_MINE;
            PV = PV_TOURELLE_MINE;
            degats = DEGATS_TOURELLE_MINE;
            break;
        case TOURELLE_MUR:
            prix = PRIX_TOURELLE_MUR;
            PV = PV_TOURELLE_MUR;
            degats = DEGATS_TOURELLE_MUR;
            break;
        case TOURELLE_ZONE:
            prix = PRIX_TOURELLE_ZONE;
            PV = PV_TOURELLE_ZONE;
            degats = DEGATS_TOURELLE_ZONE;
            break;
        default:    // N'arrive jamais MAIS on sait jamais...
            printf("Type de tourelle inconnu\n");
            STOP(jeu);
    }

    SDL_Event event_plateau;
    int tourne_plateau = 1;
    while (tourne_plateau) {
        int base_x = 45;
        int base_y = 550;
        int espace_x = 120;
        int espace_y = 125;

        int x, y;
        SDL_GetMouseState(&x, &y);
        SDL_PollEvent(&event_plateau);

        if (event_plateau.type == SDL_QUIT) {
            break;
        } else if (jeu->cagnotte < prix){
            printf("Fonds insuffisants pour placer la tourelle.\n");
            tourne_plateau = 0;
            break;
        } else if (x >= base_x / 2 && x <= (base_x + 14 * espace_x) / 2 &&
                   y >= base_y / 2 && y <= (base_y + 7 * espace_y) / 2 &&
                   event_plateau.type == SDL_MOUSEBUTTONUP) {
            // Calcul position dans le damier
            int i = (x - base_x / 2) / (espace_x / 2);
            int j = (y - base_y / 2) / (espace_y / 2);

            // Vérifier les limites
            if (i < 0 || i >= 14 || j < 0 || j >= 7) {
                printf("Position hors limites.\n");
                continue;
            }

            // Vérifier si la tourelle est deja présente sur la position
            if (!tourellePresente(jeu, j + 1, 14 - i + 1)) {
                ajoutTourelle(jeu, type, j + 1, 14 - i + 1, prix, PV, degats);
                jeu->cagnotte -= prix;
                printf("Cagnotte actuelle : %d crédits\n", jeu->cagnotte);

                x = (base_x + i * espace_x) / 2;
                y = (base_y + j * espace_y) / 2;
                int w = 0;

                // Dimensions en fonction du type
                switch (type) {
                    case TOURELLE_BASE:
                        w = 134 / 2;
                        break;
                    case TOURELLE_RALENTISSEUR:
                        w = 208 / 2;
                        break;
                    case TOURELLE_MINE:
                        w = 165 / 2;
                        break;
                    case TOURELLE_MUR:
                        w = 144 / 2;
                        break;
                    case TOURELLE_ZONE:
                        w = 159 / 2;
                        break;
                    default:
                        printf("Type de tourelle inconnu\n");
                        STOP(jeu);
                }

                // Charger et afficher l'image
                char* image_tour = NULL;
                switch (type) {
                    case TOURELLE_BASE:
                        image_tour = "Images/TBase.bmp";
                        break;
                    case TOURELLE_RALENTISSEUR:
                        image_tour = "Images/TRalentissante.bmp";
                        break;
                    case TOURELLE_MINE:
                        image_tour = "Images/TMine.bmp";
                        break;
                    case TOURELLE_MUR:
                        image_tour = "Images/TMur.bmp";
                        break;
                    case TOURELLE_ZONE:
                        image_tour = "Images/TZone.bmp";
                        break;
                    default:
                        printf("Type de tourelle inconnu\n");
                        STOP(jeu);
                }
    
                SDL_Rect rect_tourelle = {x - w/4, y - w/5, w, w};
                SDL_Rect rect_tourelle2 = {x - w, y - w/2, w, w}; 
                if (type == TOURELLE_RALENTISSEUR && type == TOURELLE_MINE){
                    if (affiche(rect_tourelle2, image_tour, renderer, 0) == -1){ // affiche toutes les tourelles sauf 2
                        STOP(jeu);
                    }
                }else{
                    if (affiche(rect_tourelle, image_tour, renderer, 0) == -1){ // affiche 2 tourelles qui ont besoin d'un dimentionnement specifique
                        STOP(jeu);
                    }
                }
                tourne_plateau = 0;
            }
        }
    }

}

// Fonction pour le chaix des tourelles lors de leurs placement
int placementTourelles(SDL_Renderer* renderer, Jeu* jeu) {
    SDL_Event event;
    int tourne = 1;
    printf("Cagnotte actuelle : %d crédits\n", jeu->cagnotte);
    
    // Tant qu'il n'y a pas de raison d'arreter on pose des tourelles
    while (tourne){
        
        while(SDL_PollEvent(&event)){
            
            if (event.type == SDL_QUIT){
                STOP(jeu);
            }
            if (event.type == SDL_MOUSEBUTTONUP){
                int x, y;
                int y1 = 375*2;
                int y2 = 405*2;
                SDL_GetMouseState(&x, &y);

                // Choix des tourelles
                if (x >= 100*2 && x <= 150*2 && y >= y1 && y <= y2) {
                    placerUneTourelle(TOURELLE_BASE, jeu, renderer);
                } else if (x >= 150*2 && x <= 200*2 && y >= y1 && y <= y2) {
                    placerUneTourelle(TOURELLE_RALENTISSEUR, jeu, renderer);
                } else if (x >= 200*2 && x <= 250*2 && y >= y1 && y <= y2) {
                    placerUneTourelle(TOURELLE_MINE, jeu, renderer);
                } else if (x >= 250*2 && x <= 300*2 && y >= y1 && y <= y2) {
                    placerUneTourelle(TOURELLE_ZONE, jeu, renderer);
                } else if (x >= 300*2 && x <= 350*2 && y >= y1 && y <= y2) {
                    placerUneTourelle(TOURELLE_MUR, jeu, renderer);
                }
                else if( x >= 823 && x <= 876 && y >= 25 && y <= 79){ // Quitter
                    STOP(jeu);
                }else if ( x >= 668 && x <= 720 && y >= 27 && y <= 80){ // retour menu
                    return 2;
                }
                


                // Arreter de placer
                if (x >= 350*2 && x <= 375*2 && y >= 380*2 && y <= 405*2) {
                    tourne = 0;
                }
            }

            
        }
        SDL_RenderPresent(renderer);
    }

    return 1;
}


// Afficher les etudiants et les tourelles lors des tours
void afficherEtudiantsSDL(Jeu *jeu, SDL_Renderer* renderer_jeu){
    int base_x = 45;
    int base_y = 550; 
    int espace_x = 120; 
    int espace_y = 125;

    
    // L'Affichage des tourelles

    Tourelle *tourelle = jeu->tourelles;
    while (tourelle != NULL){
        int x = tourelle->position;
        int y = tourelle->ligne;
        char* img_tourelle = NULL;
        int w = 0;
        switch (tourelle->type){
            case TOURELLE_BASE:
                img_tourelle = "Images/TBase.bmp";
                w = 134 / 2;
                break;
            case TOURELLE_RALENTISSEUR:
                img_tourelle = "Images/TRalentissante.bmp";
                w = 208 / 2;
                break;
            case TOURELLE_MINE:
                img_tourelle = "Images/TMine.bmp";
                w = 165 / 2;
                break;
            case TOURELLE_MUR:
                img_tourelle = "Images/TMur.bmp";
                w = 144 / 2;
                break;
            case TOURELLE_ZONE:
                img_tourelle = "Images/TZone.bmp";
                w = 159 / 2;
                break;
            default:
                printf("ERREUR : On cherche une tourelle qui n'e/xiste pas :c");
                STOP(jeu);
        }

        SDL_Rect rect_tourelle = {((base_x + 14*espace_x) - (espace_x * (x-1)))/2 - w/4, (base_y + (espace_y * (y-1)))/2 - w/5, w, w}; 
        SDL_Rect rect_tourelle2 = {((base_x + 14*espace_x) - (espace_x * (x-1)))/2 - w, (base_y + (espace_y * (y-1)))/2 - w/2, w, w}; 
        if (tourelle->type == TOURELLE_RALENTISSEUR && tourelle->type == TOURELLE_MINE){
            if (affiche(rect_tourelle2, img_tourelle, renderer_jeu, 1) == -1){
                STOP(jeu);
            }
        }else{
            if (affiche(rect_tourelle, img_tourelle, renderer_jeu, 1) == -1){ // Placement des tourelles specifiques
                STOP(jeu);
            }
        }
        
        tourelle = tourelle->next;
    }



    // L'affichage des etudiants

    Etudiant *ennemi = jeu->etudiants;
    while (ennemi != NULL){
        if(ennemi->position <= 0){
            ennemi = ennemi->next;
            continue;
        }
        int x = ennemi->position;
        int y = ennemi->ligne;
        char* img_ennemi = NULL;
        switch (ennemi->type){
            case ETUDIANT_BASE:
                img_ennemi = "Images/ImgBase.bmp";
                break;
            case ETUDIANT_RAPIDE:
                img_ennemi = "Images/ImgRapide.bmp";
                break;
            case ETUDIANT_TANK:
                img_ennemi = "Images/ImgTank.bmp";
                break;
            case ETUDIANT_KAMIKAZE:
                img_ennemi = "Images/ImgKamikaze.bmp";
                break;
            case ETUDIANT_ALEATOIRE:
                img_ennemi = "Images/ImgAleatoire.bmp";
                break;
            case ETUDIANT_SAUTEUR:
                img_ennemi = "Images/ImgSauteur.bmp";
                break;
            default:
                printf("ERREUR : On cherche un ennemi qui n'existe pas :c  %c", ennemi->type);
                STOP(jeu);
        }
        SDL_Rect rect_ennemi = {((base_x + 14*espace_x) - (espace_x * (x-1)))/2, (base_y + (espace_y * (y-1)))/2, 19*2, 29*2}; // Placement du méchant
        if (affiche(rect_ennemi, img_ennemi, renderer_jeu, 0) == -1){
            STOP(jeu);
        }
        
        ennemi = ennemi->next;
    }
    SDL_RenderPresent(renderer_jeu);
}

int jouerTourSDL(Jeu *jeu, SDL_Renderer* renderer_jeu, int mode){  // Joue un tour de jeu ou si mode = 1, joue une vague (Survival)
    int retour;
    while(jeu->etudiants != NULL){
        retour = attendre(1000);
        
        if(retour == 0) STOP(jeu); // Attendre 1 seconde
        if(retour == 2) return 2; // Retour au menu
        if(retour == 3){
            sauvegarder("docs/save/sauvegarde.txt", jeu);
            return 2;
        }
 
        apparitionEtudiant(jeu);

        SDL_RenderClear(renderer_jeu);
        SDL_Rect rect_jeu2 = {0, 0, 450*2, 450*2};
        char* img_jeu2 = "Images/PlateauSimple.bmp";
        if (affiche(rect_jeu2, img_jeu2, renderer_jeu, 0) == -1){
            STOP(jeu);
        }
        afficherEtudiantsSDL(jeu, renderer_jeu);

        // ACTION DES TOURELLES
        tireTourelle(jeu);

        // DEPLACEMENT DES ETUDIANTS
        if(!deplacementEtudiant(jeu)) return 0;   // Si un etudiant atteint la fin du plateau, on arrete la partie
        

        jeu->tour++;
        
    }
    if(mode == 0) meilleurScore(jeu); // On regarde s'il y a un nouveau score à enregistrer
    else{
        jeu->vague++;
        jeu->tour = 1;
    }
    return 1;
}



int partie(int partie, Jeu* jeu){
    nettoyageJeu(jeu); // Utile quand on relance une partie

    //Création de l'affichage du niveau
    const int largeur = 450*2, longueur = 450*2;
    SDL_Window* window_jeu = NULL;
    window_jeu = SDL_CreateWindow("Etudiants Pas CONTENTS", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, largeur, longueur, SDL_WINDOW_SHOWN);
   
    tab_window[l] = window_jeu;
    l++;
    SDL_Window** tab_window2 = realloc(tab_window, (l+1)*sizeof(SDL_Window*));
    tab_window = tab_window2;


    if (window_jeu == NULL){
        printf("ERREUR : %s\n", SDL_GetError());
        STOP(jeu);
    }
   
    //Renderer window_jeu
    SDL_Renderer* renderer_jeu = NULL;
    renderer_jeu = SDL_CreateRenderer(window_jeu, -1, SDL_RENDERER_SOFTWARE | SDL_RENDERER_PRESENTVSYNC);
    tab_renderer[k] = renderer_jeu;
    k++;
    SDL_Renderer** tab_renderer2 = realloc(tab_renderer, (k+1)*sizeof(SDL_Renderer*));
    tab_renderer = tab_renderer2;

    if (renderer_jeu == NULL){
        printf("ERREUR : %s\n", SDL_GetError());
        STOP(jeu);
    }
    //
   
    //Affichage
    SDL_Rect rect_jeu = {0, 0, largeur, longueur};
    char* img_jeu = "Images/Plateau.bmp";
    if (affiche(rect_jeu, img_jeu, renderer_jeu, 0) == -1){
        STOP(jeu);
    }
    

    // Choix du fichier de jeu
    char* fichier = NULL;
    switch (partie){
        case 1:
            fichier = "docs/levels/niveau1.txt";
            break;
        case 2:
            fichier = "docs/levels/niveau2.txt";
            break;
        case 3:
            fichier = "docs/levels/niveau3.txt";
            break;
        case 4:
            fichier = "docs/levels/niveau4.txt";
            break;
        case 5:
            fichier = "docs/levels/niveau5.txt";
            break;
        case 6:
            jeu->niveau = 6;
            survivalMode(jeu, renderer_jeu);
            break;
        case 7:
            chargerSauvegarde("docs/save/sauvegarde.txt", jeu, renderer_jeu);
            break;
        default:
            printf("ERREUR : Chargement fichier :c");
            return 1;
            STOP(jeu);
    }    
    if(jeu->niveau == 0) jeu->niveau = partie;

    if (partie != 7 && partie != 6 && chargerPartie(fichier, jeu) == 0){
        STOP(jeu);
    }
    else if(partie == 7 || partie == 6){
        SDL_HideWindow(window_jeu);
        return 1;
    }
   

    // On affiche la vague
    if(afficherVagueSDL(jeu, renderer_jeu) == 2){   // Si on retourne au menu l'affichage de la vague
        SDL_HideWindow(window_jeu);
        return 1;
    }
    

    // On lance la placement des tourelles
    if(placementTourelles(renderer_jeu, jeu) == 2){
        SDL_HideWindow(window_jeu);
        return 1;
    }


    // On Supprime le bouton pour valider
    SDL_RenderClear(renderer_jeu);
    SDL_Rect rect_jeu2 = {0, 0, 450*2, 450*2};
    char* img_jeu2 = "Images/PlateauSimple.bmp";
    if (affiche(rect_jeu2, img_jeu2, renderer_jeu, 0) == -1){
        STOP(jeu);
    }
    SDL_RenderPresent(renderer_jeu);


    // Lancement de la partie 
    if(jouerTourSDL(jeu, renderer_jeu, 0) == 2){
        SDL_HideWindow(window_jeu);
        return 1;
    }
    attendre(2000);
    SDL_HideWindow(window_jeu);
    return 1;
        
    
}






