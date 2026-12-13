#include <stdio.h>
#include <stdlib.h>
#include "jeu.h"
#include "menu.h"
#include "sauvegarde.h"
#include "etudiants.h"
#include "tourelles.h"

Jeu *initialisationJeu(void){
    Jeu *jeu = malloc(sizeof(Jeu));
    if(!jeu){   // Verification de l'allocation de mémoire
        printf("Erreur d'allocation de mémoire\n");
        exit(1);
    }
    // Initialisation des pointeurs et autres
    jeu->tourelles = NULL;
    jeu->etudiants = NULL;
    jeu->cagnotte = 0;
    jeu->tour = 0;
    jeu->tourMax = 0;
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
    jeu->tourMax = 0;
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
    jeu->tourMax = dernierTour;
    fclose(f);
    return 1;
}


void afficherVague(Jeu *jeu){   // Affiche la vague prévue pour le niveau
    printf("Vague prévue :\n");
    char plateau[LIGNES][jeu->tourMax + 1][5];  // Plateau de jeu de taille proportionnelle aux nombre d'étudiants prevu, ayant une taille de 5 caractères pour chaque case

    // Initialiser le plateau vide
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < jeu->tourMax + 1; j++)
            snprintf(plateau[i][j], sizeof(plateau[0][0]), " .  "); // Case vide


    // Placer les ennemis
    Etudiant* ennemi = jeu->etudiants;
    while (ennemi != NULL){
        snprintf(plateau[ennemi->ligne - 1][ennemi->tour], sizeof(plateau[0][0]), "%2d%c ", ennemi->pointsDeVie, ennemi->type); // Etudiant sur le plateau
        ennemi = ennemi->next;
    }

    // Afficher le plateau
    printf("\n=== Plateau de jeu - Tour %d ===\n", jeu->tour);
    for (int i = 0; i < 7; i++){
        printf("%d| ", i + 1); // Numéro de ligne
        for (int j = 0; j < jeu->tourMax + 1; j++){
            printf("%s", plateau[i][j]);
        }
        printf("\n");
    }
}





void jouerTour(Jeu *jeu){
    char buffer[5];
    char choix = 0;
    while(jeu->etudiants != NULL){
        printf("\033[0;0H"); // on se place en haut à gauche
        printf("\033[2J"); // on efface tout
        printf("\n==================== TOUR %d ====================\n", jeu->tour);

        // APPARITION DES ETUDIANTS
        apparitionEtudiant(jeu);

        afficherPlateau(jeu);

        printf("Appuyez sur 'p' pour ouvrir le menu pause ou toute autre touche pour continuer...\n");
        if(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%c", &choix) != 1) choix = ' '; // On ne prend en compte que le premier caractère
        

        if (choix == 'p'){
            printf("\033[0;0H"); // on se place en haut à gauche
            printf("\033[2J"); // on efface tout
            if(!menuPause(jeu)) return; // Ouvre le menu pause, si l'utilisateur quitte on arrete la partie
        }

        // ACTION DES TOURELLES
        tireTourelle(jeu);

        // DEPLACEMENT DES ETUDIANTS
        if(!deplacementEtudiant(jeu)) return;   // Si un etudiant atteint la fin du plateau, on arrete la partie
        

        jeu->tour++;
        
    }
    printf("Vous avez éliminé tous les ennemis ! Félicitations, vous avez gagné !\n");
    meilleurScore(jeu); // On regarde s'il y a un nouveau score à enregistrer
    printf("Appuyer sur Entrée pour retourner au menu\n");
    viderBuffer();  // Si l'utilisateur commence à rentrer nimporte quoi, on vide le buffer (On vous voit venir)
    printf("\033[0;0H"); // on se place en haut à gauche
    printf("\033[2J"); // on efface tout
}




void afficherPlateau(Jeu* jeu){
    char plateau[LIGNES][COLONNES][5];  // Plateau de jeu de taille 7x15 cases, ayant une taille de 5 caractères pour chaque case

    // Initialiser le plateau vide
    for (int i = 0; i < 7; i++)
        for (int j = 0; j < 15; j++)
            snprintf(plateau[i][j], sizeof(plateau[0][0]), " .  "); // Case vide


    // Placer les tourelles (T)
    Tourelle* tourelle = jeu->tourelles;
    while (tourelle != NULL){
        if (tourelle->ligne >= 1 && tourelle->ligne <= LIGNES && tourelle->position >= 1 && tourelle->position <= COLONNES)
            snprintf(plateau[tourelle->ligne - 1][COLONNES - tourelle->position], sizeof(plateau[0][0]), " T%-2d", tourelle->type); // tourelle sur le plateau

        tourelle = tourelle->next;
    }

    // Placer les ennemis
    Etudiant* ennemi = jeu->etudiants;
    while (ennemi != NULL){
        if (ennemi->ligne >= 1 && ennemi->ligne <= LIGNES && ennemi->position >= 1 && ennemi->position <= COLONNES)
            snprintf(plateau[ennemi->ligne - 1][COLONNES - ennemi->position], sizeof(plateau[0][0]), "%2d%c ", ennemi->pointsDeVie, ennemi->type); // Etudiant sur le plateau

        ennemi = ennemi->next;
    }

    // Afficher le plateau
    printf("\n=== Plateau de jeu - Tour %d ===          score : %d\n", jeu->tour, jeu->score);
    for (int i = 0; i < 7; i++){
        printf("%d| ", i + 1); // Numéro de ligne
        for (int j = 0; j < COLONNES; j++){
            printf("%s", plateau[i][j]);
        }
        printf("\n");
    }
}



// Partie infinie :

void survialMode(Jeu *jeu){
    int nbEtudiants = 5;
    if(jeu->vague == 0){
        jeu->cagnotte = 800;
        jeu->vague = 1;
        jeu->tour = 1;
    }
    else{
        for(int i = 2 ; i < jeu->vague+1 ; i++)
            nbEtudiants += i / 2;
        if(!jouerVague(jeu)){
            printf("Fin de la partie, vous avez survecu %d vagues !\n", jeu->vague - 1);
            return;
        }
        nbEtudiants += jeu->vague / 2;
    }

    placerTourelle(jeu);
    
    while(1){
        genererVague(jeu, nbEtudiants, jeu->vague);

        if(!jouerVague(jeu)){
            printf("Fin de la partie, vous avez survecu %d vagues !\n", jeu->vague - 1);
            return;
        }
        printf("\033[0;0H"); // on se place en haut à gauche
        printf("\033[2J"); // on efface tout
        
        placerTourelle(jeu);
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

int jouerVague(Jeu *jeu){
    char buffer[5];
    char choix = 0;
    while(jeu->etudiants != NULL){
        printf("==================== VAGUE %d ====================\n", jeu->vague);
        printf("\n==================== TOUR %d ====================\n", jeu->tour);

        // APPARITION DES ETUDIANTS
        apparitionEtudiant(jeu);

        afficherPlateau(jeu);

        printf("Appuyez sur 'p' pour ouvrir le menu pause ou toute autre touche pour continuer...\n");
        if(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%c", &choix) != 1) choix = ' '; // On ne prend en compte que le premier caractère
        

        if (choix == 'p'){
            printf("\033[0;0H"); // on se place en haut à gauche
            printf("\033[2J"); // on efface tout
            if(!menuPause(jeu)) return 0; // Ouvre le menu pause, si l'utilisateur quitte on arrete la partie
        }

        // ACTION DES TOURELLES
        tireTourelle(jeu);

        // DEPLACEMENT DES ETUDIANTS
        if(!deplacementEtudiant(jeu)) return 0;   // Si un etudiant atteint la fin du plateau, on arrete la partie

        printf("\033[0;0H"); // on se place en haut à gauche
        printf("\033[2J"); // on efface tout
        

        jeu->tour++;
    }
    jeu->vague++;
    jeu->tour = 1;
    return 1;
}