#include <stdio.h>
#include <stdlib.h>
#include "tourelles.h"
#include "jeu.h"
#include "etudiants.h"


void ajoutTourelle(Jeu *jeu, int type, int ligne, int position, int prix, int PV, int degats){
    if(ligne < 1 || ligne > LIGNES || position <= 1 || position > COLONNES) return;  // Securité
    Tourelle *nouvelleTourelle = malloc(sizeof(Tourelle));
    if(nouvelleTourelle == NULL){
        printf("Erreur d'allocation de mémoire\n");
        nettoyageJeu(jeu);
        free(jeu);
        exit(1);
    }
    Tourelle *y = NULL;
    nouvelleTourelle->type = type;
    nouvelleTourelle->ligne = ligne--;
    nouvelleTourelle->position = position;
    nouvelleTourelle->prix = prix;
    nouvelleTourelle->pointsDeVie = PV;
    nouvelleTourelle->degats = degats;
    nouvelleTourelle->next = NULL;
    if(jeu->tourelles == NULL){     // Premiere tourelle ajoutée
        jeu->tourelles = nouvelleTourelle;
    }
    else{
        y = derniereTourelle(jeu);
        y->next = nouvelleTourelle;
    }
}


Tourelle *derniereTourelle(Jeu *jeu){    // Renvoit la derniere tourelle actuelle
    Tourelle *y = jeu->tourelles;
    if(y == NULL)
        return NULL;
    while(y->next != NULL)
        y = y->next;
    return y;
}



void supprimerTourelle(Jeu *jeu, Tourelle *T){
    Tourelle *y = NULL;
    if(jeu->tourelles == T){    // Supprimer la premiere tourelle du jeu
        jeu->tourelles = T->next;
    }
    else{
        y = prevTourelle(jeu, T);
        y->next = T->next;
    }
    free(T);
}

Tourelle *prevTourelle(Jeu *jeu, Tourelle *T){  // Retourne un pointeur sur la Tourelle ayant Tourelle->next = T
    Tourelle *y = jeu->tourelles;
    while(y->next != T)
        y = y->next;
    return y;
}

void nettoyageTourelles(Jeu *jeu){  // Supprime toutes les tourelles
    Tourelle *T = jeu->tourelles;
    Tourelle *y = NULL;
    while(T != NULL){
        y = T;
        T = T->next;
        supprimerTourelle(jeu, y);
    }
}


void afficherTourellesDisponibles(void){
    printf("Types de tourelles disponibles :\n");
    printf("%d. Tourelle de base (%d crédits)\n",TOURELLE_BASE, PRIX_TOURELLE_BASE);
    printf("%d. Tourelle ralentisseur (%d crédits)\n",TOURELLE_RALENTISSEUR, PRIX_TOURELLE_RALENTISSEUR);
    printf("%d. Tourelle mine (%d crédits)\n",TOURELLE_MINE, PRIX_TOURELLE_MINE);
    printf("%d. Tourelle zone (%d crédits)\n",TOURELLE_ZONE, PRIX_TOURELLE_ZONE);
    printf("%d. Tourelle mur (%d crédits)\n",TOURELLE_MUR, PRIX_TOURELLE_MUR);
}


void placerTourelle(Jeu *jeu){
    int type, ligne, position, prix, PV, degats;
    char buffer[5];

    while(1){
        afficherPlateau(jeu);
        afficherTourellesDisponibles();
        printf("Cagnotte actuelle : %d crédits\n", jeu->cagnotte);

        printf("Entrez le type de la tourelle à placer (0 pour terminer)\n");
        while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%d", &type) != 1 || (type < 0 || type > 5))     // Utilisation de lire (se trouve dans common.c)
            printf("Type de tourelle inconnue\n");
        

        if(type == 0){
            printf("\033[0;0H"); // on se place en haut à gauche
            printf("\033[2J"); // on efface tout
            break;  // Placement terminé
        } 

        switch(type){   // Stats dépendants du type de la tourelle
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
            default :
                printf("Type de tourelle inconnue\n");
                continue;
            
        }

        if(jeu->cagnotte < prix){
            printf("\033[0;0H"); // on se place en haut à gauche
            printf("\033[2J"); // on efface tout
            printf("Mince, vous n'avez pas assez de crédits pour cette tourelle !\n");
            continue;
        }

        // Lecture de la ligne
        printf("Entrez la ligne où vous voulez placer la tourelle (1-7) :\n");
        while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%d", &ligne) != 1 || ligne < 1 || ligne > 7)
            printf("Ligne invalide, veuillez entrer un nombre entre 1 et 7\n");
        

        // Lecture de la position
        printf("Entrez la position où vous voulez placer la tourelle (1-14) :\n");
        while(!lire(buffer, sizeof(buffer)) || sscanf(buffer, "%d", &position) != 1 || position < 1 || position > 14)
            printf("Position invalide, veuillez entrer un nombre entre 1 et 14\n");

        position = 16-position;   // On inverse la position pour que la position 1 soit à droite (comme pour les etudiants)

        if(tourellePresente(jeu, ligne, position)){
            printf("\033[0;0H"); // on se place en haut à gauche
            printf("\033[2J"); // on efface tout
            printf("Mince, il y a déjà une tourelle à cet endroit...\n");
            continue;
        }

        ajoutTourelle(jeu, type, ligne, position, prix, PV, degats);
        jeu->cagnotte -= prix;
        printf("\033[0;0H"); // on se place en haut à gauche
        printf("\033[2J"); // on efface tout
        printf("Tourelle placée en ligne %d case : %d\n", ligne, 16-position);


    }
}

int tourellePresente(Jeu *jeu, int ligne, int position){    // Renvoit 1 si une tourelle est présente à la position donnée
    Tourelle *T = jeu->tourelles;
    while(T != NULL){
        if(T->ligne == ligne && T->position == position)
            return 1;
        T = T->next;
    }
    return 0;
}

void tireTourelle(Jeu *jeu){
    Tourelle *T = jeu->tourelles;
    Tourelle *y = NULL;
    Etudiant *E = NULL;
    Etudiant *x = NULL;
    while(T != NULL){
        E = jeu->TabEtu[T->ligne - 1];  // Etudiant susceptible d'etre touché par la tourelle
        while(E != NULL && E->position > T->position && E->position > 0){    // On cherche l'etudiant le plus proche de la tourelle devant elle
            E = E->next_line;
        }
        if(E != NULL && E->position > 0){   // Si un etudiant se situe sur le plateau + sur la ligne de la tourelle + en tete, alors il se fait taper
            switch(T->type){
                case TOURELLE_BASE:
                    E->pointsDeVie -= T->degats;
                    if(E->pointsDeVie <= 0){    // Si l'etudiant est mort, on le supprime et on donne les points à l'utilisateur
                        pointMortEtudiant(jeu, E);
                        supprimerEtudiant(jeu, E);
                    }
                    break;
                case TOURELLE_RALENTISSEUR:
                    E->pointsDeVie -= T->degats;
                    E->vitesse = 1;
                    if(E->pointsDeVie <= 0){
                        pointMortEtudiant(jeu, E);
                        supprimerEtudiant(jeu, E);
                    }
                    break;
                case TOURELLE_ZONE:
                    if(jeu->tour % 4 == 1)   // Attaque un tour sur 4
                        while(E != NULL && E->position > 0){    // Fait des degats à tous les etudiants sur la ligne
                            E->pointsDeVie -= T->degats;
                            if(E->pointsDeVie <= 0){
                                x = E;
                                E = E->next_line;
                                pointMortEtudiant(jeu, x);
                                supprimerEtudiant(jeu, x);
                            }
                            else E = E->next_line;
                        }
                    break;
                case TOURELLE_MINE:
                    if(E->position == T->position - 1){    // Si l'etudiant est juste devant la mine
                        E->pointsDeVie -= T->degats;
                        if(E->next_line != NULL && E->next_line->position == E->position-1 && E->position-1 > 0){ // Si un etudiant et juste derriere l'etudiant visé par la tourelle mine, il explose aussi
                            E->next_line->pointsDeVie -= T->degats;
                            if(E->next_line->pointsDeVie <= 0){
                                pointMortEtudiant(jeu, E->next_line);
                                supprimerEtudiant(jeu, E->next_line);
                            }
                        }
                        if(E->pointsDeVie <= 0){
                            pointMortEtudiant(jeu, E);
                            supprimerEtudiant(jeu, E);
                        }
                        y = T;
                        T = T->next;
                        supprimerTourelle(jeu, y);  // La mine est detruite
                        continue;
                    }
                    break;
                default:    // Les autres tourelles n'attaquent pas
                    break;
            }
        }
        T = T->next;
    }
}