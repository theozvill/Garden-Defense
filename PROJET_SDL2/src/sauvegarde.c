#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include "sauvegarde.h"
#include "jeu.h"
#include "etudiants.h"
#include "tourelles.h"
#include "graphismes.h"


void sauvegarder(char *NomFichier, Jeu *jeu){   // Sauvegarde la partie en cours
    int nbTourelles = 0;
    Tourelle *T = jeu->tourelles;
    while(T != NULL){
        nbTourelles++;
        T = T->next;
    }
    FILE* f = fopen(NomFichier, "w");
    if(!f){
        printf("Erreur d'ouverture de fichier de sauvegarde\n");
        return;
    }
    fprintf(f, "%d %d %d %d %d %d\n", jeu->cagnotte, jeu->tour, nbTourelles, jeu->score, jeu->niveau, jeu->vague);    // Premiere ligne du fichier de sauvegarde

    T = jeu->tourelles;
    while(T != NULL){
        fprintf(f, "%d %d %d %d %d %d\n", T->type, T->pointsDeVie, T->ligne, T->position, T->prix, T->degats);  // Etats de chaques tourelles ligne par ligne
        T = T->next;
    }

    Etudiant *E = jeu->etudiants;
    while(E != NULL){
        fprintf(f, "%d %d %d %d %d\n", E->type, E->pointsDeVie, E->ligne, E->position, E->tour);    // Etats de chaques etudiants ligne par ligne
        E = E->next;
    }

    fclose(f);
    printf("Sauvegarde réussie !\n");
}

void chargerSauvegarde(char *NomFichier, Jeu *jeu, SDL_Renderer* renderer){   // Charge une partie depuis un fichier de sauvegarde
    int nbTourelles;
    char buffer[TAILLEBUFFER];   // Buffer pour verifier qu'un fichier n'est pas corrompu (ou qu'un prof malveillant ne l'a pas volontairement modifié ^^)
    FILE* f = fopen(NomFichier, "r");
    if(!f){
        printf("Erreur d'ouverture de fichier de sauvegarde\n");
        return;
    }

    if(!lireLigneFichier(f, buffer, sizeof(buffer)) || sscanf(buffer, "%d %d %d %d %d %d", &(jeu->cagnotte), &(jeu->tour), &(nbTourelles), &(jeu->score), &(jeu->niveau), &(jeu->vague)) != 6){ // Verifie que la premiere ligne contient seulement 4 nombres
        printf("Erreur : Impossible de lire le fichier de sauvegarde\n");
        fclose(f);
        return;
    }

    
    int type, PV, ligne, position, prix, degats;
    for(int i = 0 ; i < nbTourelles ; i++){   // On lit les lignes des tourelles pour passer à la suite
        if(lireLigneFichier(f, buffer, sizeof(buffer)) && sscanf(buffer, "%d %d %d %d %d %d", &type, &PV, &ligne, &position, &prix, &degats) == 6)
            ajoutTourelle(jeu, type, ligne, position, prix, PV, degats);

        else{
            printf("Erreur : Impossible de lire les informations d'une tourelle\n");
            fclose(f);
            return;
        }
    }
    
    int tour;
    while(lireLigneFichier(f, buffer, sizeof(buffer)) && sscanf(buffer, "%d %d %d %d %d", &type, &PV, &ligne, &position, &tour) == 5)   // Si une ligne est mal écrite, on s'en fiche et on s'arrete là
        ajoutEtudiant(jeu, tour, ligne, type, position, PV);

    printf("Chargement de la sauvegarde réussi !\n");
    fclose(f);

    if(jeu->niveau == 6){ // Si on charge une partie en mode survival, on affiche le score actuel
        survivalMode(jeu, renderer);
        return;
    }

    jouerTourSDL(jeu, renderer, 0);
}


void meilleurScore(Jeu *jeu){   // Verifie en fin de partie si le joueur a fait un meilleur score
    char fichier[30];
    snprintf(fichier, sizeof(fichier), "docs/score/score%d.txt", jeu->niveau);

    afficherMeilleurScore(fichier);
    FILE* f = fopen(fichier, "r");
    if(!f){
        printf("Erreur d'ouverture du fichier de score\n");
        return;
    }
    int score;
    int i = 0;  // Position du score qui a été battu (si c'est le cas)
    char nom[30];
    while(fscanf(f, "%s %d", nom, &score) == 2 && score >= jeu->score){
        i++;
    }
    if(i<10){
        printf("Vous avez battu le score n°%d !\n", i+1);
        FILE* f2 = fopen("docs/score/temp.txt", "w");  // Fichier pour remplacer la ligne 
        if(!f2){
            printf("Erreur d'ouverture du fichier de score\n");
            return;
        }
        rewind(f);  // On se replace au debut du fichier score.txt
        for(int j = 0 ; j < i ; j++){
            fscanf(f, "%s %d", nom, &score);
            fprintf(f2, "%s %d\n", nom, score);
        }

        printf("Entrez votre nom : ");
        lire(nom, sizeof(nom));
        if(ligneVide(nom))  // Si le joueur ne rentre pas de nom ou que des espaces, on met Anonyme
            strcpy(nom, "Anonyme");
        sscanf(nom, "%s", nom); // On enleve les espaces en trop
        fprintf(f2, "%s %d\n", nom, jeu->score);

        for(int j = i ; j < 9 ; j++){   // 9 car on ne lit pas la derniere ligne qui est le score le moins bon
            fscanf(f, "%s %d", nom, &score);
            fprintf(f2, "%s %d\n", nom, score);
        }
        fclose(f2);
        remove(fichier);
        rename("docs/score/temp.txt", fichier);
    }
    fclose(f);
}

void afficherMeilleurScore(char *fichier){
    FILE* f = fopen(fichier, "r");
    if(!f){
        printf("Erreur d'ouverture du fichier de score\n");
        return;
    }
    char nom[30];
    int score;
    printf("Meilleurs scores :\n");
    for(int i = 0 ; i < 10 ; i++){
        if(fscanf(f, "%s %d", nom, &score) == 2)
            printf("%d. %s : %d\n", i+1, nom, score);
        else
            printf("%d. Inconnu : 0\n", i+1);
    }
    fclose(f);
}