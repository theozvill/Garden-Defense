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