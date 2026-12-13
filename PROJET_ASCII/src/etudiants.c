#include <stdio.h>
#include <stdlib.h>
#include "jeu.h"
#include "sauvegarde.h"
#include "etudiants.h"
#include "tourelles.h"

void ajoutEtudiant(Jeu *jeu, int tour, int ligne, char type, int position, int PV){
    if(ligne < 1 || ligne > LIGNES || position < 0 || position > COLONNES) return;  // Securité
    Etudiant *nouvelEtudiant = malloc(sizeof(Etudiant));
    if(nouvelEtudiant == NULL){
        printf("Erreur d'allocation de mémoire\n");
        nettoyageJeu(jeu);
        free(jeu);
        exit(1);
    }
    nouvelEtudiant->type = type;
    nouvelEtudiant->ligne = ligne--;    // Ligne[0] == tete de la ligne 1
    nouvelEtudiant->position = position; 
    nouvelEtudiant->tour = tour;
    nouvelEtudiant->next = NULL;
    nouvelEtudiant->next_line = NULL;
    Etudiant *x = NULL;
    if(jeu->etudiants == NULL){     // Cas du premier etudiant ajouté
        jeu->etudiants = nouvelEtudiant;
    }
    else{
        x = dernierEtudiant(jeu);
        x->next = nouvelEtudiant;
    }
    if(jeu->TabEtu[ligne] == NULL){    // Cas du premier etudiant ajouté sur une ligne
        jeu->TabEtu[ligne] = nouvelEtudiant;
        nouvelEtudiant->prev_line = NULL;
    }
    else{
        x = dernierEtudiantLigne(jeu, ligne);
        x->next_line = nouvelEtudiant;
        nouvelEtudiant->prev_line = x;
    }
    switch(type){   // Stats dependants du type
        case ETUDIANT_BASE:
            nouvelEtudiant->pointsDeVie = ETUDIANT_BASE_PV;
            nouvelEtudiant->vitesse = ETUDIANT_BASE_VITESSE;
            nouvelEtudiant->degats = ETUDIANT_BASE_DEGATS;
            break;
        case ETUDIANT_RAPIDE:
            nouvelEtudiant->pointsDeVie = ETUDIANT_RAPIDE_PV;
            nouvelEtudiant->vitesse = ETUDIANT_RAPIDE_VITESSE;
            nouvelEtudiant->degats = ETUDIANT_RAPIDE_DEGATS;
            break;
        case ETUDIANT_TANK:
            nouvelEtudiant->pointsDeVie = ETUDIANT_TANK_PV;
            nouvelEtudiant->vitesse = ETUDIANT_TANK_VITESSE;
            nouvelEtudiant->degats = ETUDIANT_TANK_DEGATS;
            break;
        case ETUDIANT_KAMIKAZE:
            nouvelEtudiant->pointsDeVie = ETUDIANT_KAMIKAZE_PV;
            nouvelEtudiant->vitesse = ETUDIANT_KAMIKAZE_VITESSE;
            nouvelEtudiant->degats = ETUDIANT_KAMIKAZE_DEGATS;
            break;
        case ETUDIANT_ALEATOIRE:
            nouvelEtudiant->pointsDeVie = ETUDIANT_ALEATOIRE_PV;
            nouvelEtudiant->vitesse = ETUDIANT_ALEATOIRE_VITESSE;
            nouvelEtudiant->degats = ETUDIANT_ALEATOIRE_DEGATS;
            break;
        case ETUDIANT_SAUTEUR:
            nouvelEtudiant->pointsDeVie = ETUDIANT_SAUTEUR_PV;
            nouvelEtudiant->vitesse = ETUDIANT_SAUTEUR_VITESSE;
            nouvelEtudiant->degats = ETUDIANT_SAUTEUR_DEGATS;
            break;
        default:
            supprimerEtudiant(jeu, nouvelEtudiant);
            break;
    }
    if(nouvelEtudiant->prev_line != NULL && nouvelEtudiant->prev_line->tour >= nouvelEtudiant->tour) // Si il y a deux fois la meme ligne dans le fichier creation, on change le tour d'apparition
        nouvelEtudiant->tour = nouvelEtudiant->prev_line->tour + 1;

    if(PV != 0)
        nouvelEtudiant->pointsDeVie = PV;   // Si l'etudiant est chargé avec des PV, on les change (Cas de la sauvegarde)
}


Etudiant *dernierEtudiant(Jeu *jeu){    // Renvoit le dernier etudiant actuel
    Etudiant *x = jeu->etudiants;
    if(x == NULL)
        return NULL;
    while(x->next != NULL)
        x = x->next;
    return x;
}

Etudiant *dernierEtudiantLigne(Jeu *jeu, int ligneIndex){    // Renvoit le dernier etudiant actuel d'une ligne
    Etudiant *x = jeu->TabEtu[ligneIndex];
    if(x == NULL)
        return NULL;
    while(x->next_line != NULL)
        x = x->next_line;
    return x;
}


void supprimerEtudiant(Jeu *jeu, Etudiant *E){
    Etudiant *x = NULL;
    if(jeu->etudiants == E){    // Supprimer le premier etudiant en place
        jeu->etudiants = E->next;
    }
    else{
        x = prevEtudiant(jeu, E);
        x->next = E->next;
    }
    if(E->prev_line != NULL){
        E->prev_line->next_line = E->next_line;
    }
    else{   // Cas d'un etudiant en tete de file
        jeu->TabEtu[E->ligne - 1] = E->next_line;
    }
    if(E->next_line != NULL)
        E->next_line->prev_line = E->prev_line;

    free(E);
}

Etudiant *prevEtudiant(Jeu *jeu, Etudiant *E){  // Retourne un pointeur sur l'Etudiant ayant Etudiant->next = E
    Etudiant *x = jeu->etudiants;
    while(x->next != E)
        x = x->next;
    return x;
}

void nettoyageEtudiants(Jeu *jeu){  // Supprime tous les etudiants
    Etudiant *E = jeu->etudiants;
    Etudiant *x = NULL;
    while(E != NULL){
        x = E;
        E = E->next;
        supprimerEtudiant(jeu, x);
    }
}


void apparitionEtudiant(Jeu *jeu){
    Etudiant *E = jeu->etudiants;
    Etudiant *x = NULL;
    while(E != NULL){    
        if(E->tour == jeu->tour){   // Condition d'aparition de l'etudiant
            if(E->prev_line != NULL && E->prev_line->position == 1){    // Si la place du spawn est occupée, on attend le prochain tour
                E->tour++;
                x = E;
                while(x->next_line != NULL && x->tour == x->next_line->tour){   // On incremente les tours d'apparition des etudiants de meme ligne jusqu'à ce que deux etudiants consecutifs n'apparaissent pas au meme tour
                    x->next_line->tour++;
                    x = x->next_line;
                }
            }
            else{   // Si la place du spawn est libre, l'etudiant apparait
                E->position = 1;
            }
        }
        E = E->next;
    }
}

int deplacementEtudiant(Jeu *jeu){
    Etudiant *E = jeu->etudiants;
    Etudiant *x = NULL;
    Tourelle *T = NULL;
    int nouvellePosition;
    while(E != NULL){
        if(E->tour > jeu->tour){    // Il faut que le tour de l'etudiant soit passer pour qu'il puisse se deplacer
            E = E->next;
            continue;
        }
        if(E->type == ETUDIANT_TANK){   // Avance un tour sur deux
            if((jeu->tour - E->tour) % 2 == 0){
                E = E->next;
                continue;
            }
        }
        if(positionBloqueeParTourelle(jeu, E, &T)){  // Si la tourelle est en face de lui avant qu'il n'avance, il attaque.
            attaqueEtudiant(jeu, E, T);
            if(E->type == ETUDIANT_KAMIKAZE){   // Si l'etudiant est un kamikaze, il explose
                x = E;
                E = E->next;
                supprimerEtudiant(jeu, x);
                continue;
            }
        }
        else{
            nouvellePosition = E->position + E->vitesse;
            if(E != jeu->TabEtu[E->ligne -1] && E->prev_line->position <= nouvellePosition)  // Si l'etudiant n'est pas en tete de file et qu'un etudiant gene son deplacement, il s'arrete devant
                nouvellePosition = E->prev_line->position - 1;
            
            T = jeu->tourelles;
            while(T != NULL){
                if(T->ligne == E->ligne && T->position > E->position && T->position <= nouvellePosition){    // Si une tourelle est sur son deplacement, il s'arrete devant
                    nouvellePosition = T->position - 1;
                }
                T = T->next;
            }
            E->position = nouvellePosition;  // Deplacement de l'etudiant

            if(E->position < 0) E->position = 0;    // Simple sécurité au cas où
            if(E->position > 15){
                printf("Un etudiant a atteint l'université !\n GAME OVER\n");
                meilleurScore(jeu); // On affiche les meilleurs scores et on regarde s'il y a un nouveau score à enregistrer
                printf("Appuyer sur Entrée pour retourner au menu\n");
                viderBuffer();  // Si l'utilisateur commence à rentrer nimporte quoi, on vide le buffer
                printf("\033[0;0H"); // on se place en haut à gauche
                printf("\033[2J"); // on efface tout
                return 0;
            }
        }
        switch(E->type){    // Si un etudiant est affecté par une tourelle ralentissante, on réajuste sa vitesse apres son deplacement
            case ETUDIANT_RAPIDE:
                if(E->vitesse == 1)
                    E->vitesse = ETUDIANT_RAPIDE_VITESSE;
                break;
            case ETUDIANT_KAMIKAZE:
                if(E->vitesse == 1)
                    E->vitesse = ETUDIANT_KAMIKAZE_VITESSE;
                break;
            case ETUDIANT_ALEATOIRE:
                E->vitesse = rand()%3 + 1;
            default:
                break;
        }
        E = E->next;
    }
    return 1;
}

int positionBloqueeParTourelle(Jeu *jeu, Etudiant *E, Tourelle **T){   // Renvoit 1 si une tourelle est présente juste devant l'etudiant
    Tourelle *x = jeu->tourelles;
    while(x != NULL){
        if(x->ligne == E->ligne && x->position == E->position + 1){
            *T = x;
            return 1;
        }
        x = x->next;
    }
    return 0;
}

void attaqueEtudiant(Jeu *jeu, Etudiant *E, Tourelle *T){
    Tourelle *tourelle = NULL;
    Tourelle *y = NULL;
    switch(E->type){
        case ETUDIANT_TANK:
            T->pointsDeVie -= E->degats;
            tourelle = jeu->tourelles;
            while(tourelle != NULL){
                if(tourelle->ligne == T->ligne && tourelle->position == T->position+1){  // Si une tourelle se situe juste derriere, elle se prend les degats
                    tourelle->pointsDeVie -= E->degats;
                    if(tourelle->pointsDeVie <= 0)    // Si la tourelle derriere est detruite, on la supprime
                        supprimerTourelle(jeu, tourelle);
                    break;
                }
                tourelle = tourelle->next;
            }
            
            break;
        case ETUDIANT_KAMIKAZE:
            T->pointsDeVie -= E->degats;
            E->pointsDeVie = 0; // L'etudiant explose
            tourelle = jeu->tourelles;
            while(tourelle != NULL){
                if((tourelle->ligne == T->ligne + 1 || tourelle->ligne == T->ligne - 1) && tourelle->position == T->position){   // Si une tourelle se situe juste au dessus ou en dessous, elle prend les degats
                    tourelle->pointsDeVie -= E->degats;
                    if(tourelle != T && tourelle->pointsDeVie <= 0){
                        y = tourelle;
                        tourelle = tourelle->next;
                        supprimerTourelle(jeu, y);
                    }
                    else tourelle = tourelle->next;
                }
                else tourelle = tourelle->next;
            }
            break;
        case ETUDIANT_ALEATOIRE:
            T->pointsDeVie -= rand()%3 + 1;
            break;
        case ETUDIANT_SAUTEUR:
            if(T->type != TOURELLE_MUR){    // Si la tourelle n'est pas un mur, l'etudiant saute
                E->position +=2;
                tourelle = jeu->tourelles;
                while(tourelle != NULL){
                    if(tourelle->ligne == E->ligne && tourelle->position == E->position){    // Si une tourelle se situe sur la position de l'etudiant, elle est detruite
                        supprimerTourelle(jeu, tourelle);
                        break;
                    }
                    tourelle = tourelle->next;
                }
            }
            else T->pointsDeVie -= E->degats;  // Si la tourelle est un mur, l'etudiant tape le mur
            break;
        default:
            T->pointsDeVie -= E->degats;
            break;
    }
    if(T->pointsDeVie <= 0)    // Si la tourelle principale est detruite, on la supprime
        supprimerTourelle(jeu, T);
    
}

void pointMortEtudiant(Jeu *jeu, Etudiant *E){
    jeu->score += COLONNES - E->position;   // Le joueur gagne des points en fonction de la position de l'etudiant
    switch(E->type){
        case ETUDIANT_BASE:
            jeu->score += 1;
            jeu->cagnotte += 5;
            break;
        case ETUDIANT_RAPIDE:
            jeu->score += 4;
            jeu->cagnotte += 10;
            break;
        case ETUDIANT_TANK:
            jeu->score += 6;
            jeu->cagnotte += 20;
            break;
        case ETUDIANT_KAMIKAZE:
            jeu->score += 5;
            jeu->cagnotte += 15;
            break;
        case ETUDIANT_ALEATOIRE:
            jeu->score += 3;
            jeu->cagnotte += 12;
            break;
        case ETUDIANT_SAUTEUR:
            jeu->score += 2;
            jeu->cagnotte += 12;
            break;
        default:
            break;
    }
}