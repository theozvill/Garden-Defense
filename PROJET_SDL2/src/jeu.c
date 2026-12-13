#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
#include "jeu.h"
#include "menu.h"
#include "sauvegarde.h"
#include "etudiants.h"
#include "tourelles.h"
#include "graphismes.h"

Jeu *initialisationJeu(void){
    Jeu *jeu = malloc(sizeof(Jeu));
    if(!jeu){   // Verification de l'allocation de mémoire
        printf("Erreur d'allocation de mémoire\n");
        STOP(jeu);
    }
    // Initialisation des pointeurs et autres
    jeu->tourelles = NULL;
    jeu->etudiants = NULL;
    jeu->cagnotte = 0;
    jeu->tour = 0;
    jeu->score = 0;
    jeu->niveau = 0;
    jeu->vague = 0;
    for(int i = 0 ; i < LIGNES; i++)
        jeu->TabEtu[i] = NULL;
    return jeu;
}

void nettoyageJeu(Jeu *jeu){    // Reinitialise le jeu (NE FREE PAS LE JEU)
    nettoyageEtudiants(jeu);
    nettoyageTourelles(jeu);
    jeu->cagnotte = 0;
    jeu->tour = 0;
    jeu->score = 0;
    jeu->niveau = 0;
    jeu->vague = 0;
}


int chargerPartie(char *NomFichier, Jeu *jeu){   // Charge une partie depuis un fichier et verifie la validité du fichier
    FILE* f = fopen(NomFichier, "r");
    if(!f){
        printf("Erreur d'ouverture de fichier\n");
        return 0;
    }
    char buffer[TAILLEBUFFER];
    if(!lireLigneFichier(f, buffer, sizeof(buffer)) || sscanf(buffer, "%d", &(jeu->cagnotte)) != 1){ // Verifie que la premiere ligne contient un nombre (si plus, on ne prend pas en compte)
        printf("Erreur : Impossible de lire la cagnotte\n");
        fclose(f);
        return 0;
    }
    printf("Argent disponible : %d\n", jeu->cagnotte);
    int dernierTour = 1;
    int tour, ligne;
    char type;
    while(fscanf(f, "%d %d %c", &tour, &ligne, &type) == 3){    // On peut utiliser fscanf car on verifie bien la validité des données ensuite
        if(tour < dernierTour){             // Verifie que les numeros de tour sont croissant
            printf("Erreur : les tours ne sont pas dans l'odre croissant\n");
            fclose(f);
            return 0;
        }
        dernierTour = tour;

        if(ligne < 1 || ligne > LIGNES){    // Verifie que la ligne est valide
            printf("Erreur : Ligne invalide (%d)\n", ligne);
            fclose(f);
            return 0;
        }
         if(type != ETUDIANT_BASE && type != ETUDIANT_RAPIDE && type != ETUDIANT_TANK 
                && type != ETUDIANT_KAMIKAZE && type != ETUDIANT_ALEATOIRE && type != ETUDIANT_SAUTEUR){   // Verifie que le type d'ennemi est valide
            printf("Erreur : Type d'ennemi invalide (%c)\n", type);
            fclose(f);
            return 0;
        }
        ajoutEtudiant(jeu, tour, ligne, type, 0, 0);
    }
    fclose(f);
    return 1;
}



// Partie infinie :

void survivalMode(Jeu *jeu, SDL_Renderer* renderer){   // Mode de jeu infini
    int retour = 1;
    int nbEtudiants = 5;
    int sauve = 2;
    if(jeu->vague == 0){
        jeu->cagnotte = 1000;
        jeu->vague = 1;
        jeu->tour = 1;
    }
    else{   // Cas de la sauvegarde chargée
        for(int i = 2 ; i < jeu->vague+1 ; i++)
            nbEtudiants += i / 2;
        sauve = 1;
    }
    
    // placementTourelles(renderer, jeu);
    
    while(1){
        if(sauve == 0) genererVague(jeu, nbEtudiants, jeu->vague);  
        else sauve -= 1;

        if(sauve == 0) retour = jouerTourSDL(jeu, renderer, 1);
        else sauve -= 1;

        if(!retour){
            printf("Fin de la partie, vous avez survecu %d vagues !\n", jeu->vague - 1);
            return;
        }
        if(retour == 2){
            return;
        }
        
        SDL_RenderClear(renderer);
        SDL_Rect rect_jeu2 = {0, 0, 450*2, 450*2};
        char* img_jeu2 = "Images/PlateauTourelles.bmp";
        if (affiche(rect_jeu2, img_jeu2, renderer, 0) == -1){
            STOP(jeu);
        }
        SDL_RenderPresent(renderer);
        attendre(10); 
        
        afficherEtudiantsSDL(jeu, renderer);
        if(placementTourelles(renderer, jeu) == 2){
            return;
        }
        nbEtudiants += jeu->vague / 2;

    }

}

void genererVague(Jeu *jeu, int nbEtudiants, int vague){
    char TypeEtudiant[6] = {ETUDIANT_BASE, ETUDIANT_RAPIDE, ETUDIANT_TANK, ETUDIANT_KAMIKAZE, ETUDIANT_ALEATOIRE, ETUDIANT_SAUTEUR};
    for(int i = 0 ; i < nbEtudiants ; i++){

        // On augmente le nombre d'etudiants et leur type en fonction de la vague

        if(vague < 5)
            ajoutEtudiant(jeu, rand() % (vague / 2 + 1) + 1, rand()%7 + 1, ETUDIANT_BASE, 0, 0);
        
        else if(vague < 10)
            ajoutEtudiant(jeu, rand() % (vague / 2 + 1) + 1, rand()%7 + 1, TypeEtudiant[rand()%3], 0, 0);

        else
            ajoutEtudiant(jeu, rand() % (vague / 2 + 1) + 1, rand()%7 + 1, TypeEtudiant[rand()%6], 0, 0);
    }
}
