#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "jeu.h"
#include "sauvegarde.h"
#include "tourelles.h"


int menu(Jeu *jeu){
    printf(".-------------------------.\n");
    printf("|      Tower Defense      |\n");
    printf("|-------------------------|\n");
    printf("| 1. Jouer                |\n");
    printf("|-------------------------|\n");
    printf("| 2. Charger              |\n");
    printf("|-------------------------|\n");
    printf("| 3. Quitter              |\n");
    printf("|_________________________|\n");
    char buffer[5];
    int choix;
    do{
        printf("Entrez 1, 2 ou 3 !\n");
    } while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%d", &choix) != 1 || (choix != 1 && choix != 2 && choix != 3));
    printf("\033[0;0H"); // on se place en haut à gauche
    printf("\033[2J"); // on efface tout
    switch(choix){
        case 1: // On lance une nouvelle partie
            selectionNiveau(jeu);
            nettoyageJeu(jeu);
            return 1;
            
        case 2:
            chargerSauvegarde("docs/save/sauvegarde.txt", jeu);
            nettoyageJeu(jeu);
            return 1;
        case 3:
            printf("Au revoir !\n");
            nettoyageJeu(jeu);
            return 0;
        default:
            return 1;
    }
}

void selectionNiveau(Jeu *jeu){
    char buffer[5];
    int choix;
    char reponse;
    while(1){
        printf(".-------------------------.\n");
        printf("|      Selection Niveau   |\n");
        printf("|-------------------------|\n");
        printf("| 1. Niveau 1             |\n");
        printf("|-------------------------|\n");
        printf("| 2. Niveau 2             |\n");
        printf("|-------------------------|\n");
        printf("| 3. Niveau 3             |\n");
        printf("|-------------------------|\n");
        printf("| 4. Niveau 4             |\n");
        printf("|-------------------------|\n");
        printf("| 5. Niveau 5             |\n");
        printf("|-------------------------|\n");
        printf("| 6. Survival             |\n");
        printf("|-------------------------|\n");
        printf("| 7. Retour               |\n");
        printf("|_________________________|\n");
        do{
            printf("Entrez 1, 2, 3, 4, 5, 6 ou 7 !\n");
        } while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%d", &choix) != 1 || (choix < 1 || choix > 7));
        
        printf("\033[0;0H"); // on se place en haut à gauche
        printf("\033[2J"); // on efface tout
        if(choix == 7) return;  // Retour au menu

        if(choix == 6){ // Survival
            jeu->niveau = 6;
            printf("Bienvenue dans le mode Survival !\n");
            survialMode(jeu);
            return;
        }

        char Fichier[50];
        snprintf(Fichier, sizeof(Fichier), "docs/levels/niveau%d.txt", choix);

        if(!chargerPartie(Fichier, jeu)){    // On charge le niveau, si le fichier n'existe pas on revient à la selection de niveau
            nettoyageJeu(jeu);
            continue;
        }

        afficherVague(jeu);
        do{
            printf("Voulez-vous jouer à ce niveau ? (O/N)\n");
        } while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%c", &reponse) != 1 || (reponse != 'O' && reponse != 'N' && reponse != 'o' && reponse != 'n'));
        if(reponse == 'N' || reponse == 'n'){ // On revient à la selection de niveau (On doit libérer la mémoire des etudiants)
            nettoyageJeu(jeu);
            printf("\033[0;0H"); // on se place en haut à gauche
            printf("\033[2J"); // on efface tout
            continue;
        }
        break;
    }

    // Niveau selectionné, on place les tourelles

    jeu->niveau = choix;
    printf("\033[0;0H"); // on se place en haut à gauche
    printf("\033[2J"); // on efface tout
    printf("Bienvenue dans le Tower Defense !\n");
    printf("Phase de placement des tourelles...\n");
    placerTourelle(jeu);
    printf("\nDébut de la partie !\n");
    jeu->tour = 1;
    jouerTour(jeu);
}


int menuPause(Jeu *jeu){
    char buffer[5];
    int choix;
    while(1){
        printf(".-------------------------.\n");
        printf("|          Pause          |\n");
        printf("|-------------------------|\n");
        printf("| 1. Reprendre            |\n");
        printf("|-------------------------|\n");
        printf("| 2. Sauvegarder          |\n");
        printf("|-------------------------|\n");
        printf("| 3. Quitter              |\n");
        printf("|_________________________|\n");
        do{
            printf("Entrez 1, 2 ou 3 !\n");
        } while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%d", &choix) != 1 || (choix != 1 && choix != 2 && choix != 3));
        printf("\033[0;0H"); // on se place en haut à gauche
        printf("\033[2J"); // on efface tout
        switch(choix){
            case 1:
                return 1;
            case 2:
                sauvegarder("docs/save/sauvegarde.txt", jeu);
                break;
            case 3:
                return 0;
                break;
        }
    }
}