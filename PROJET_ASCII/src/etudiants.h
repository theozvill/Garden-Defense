#ifndef ETUDIANTS_H
#define ETUDIANTS_H
#include "common.h"

#define ETUDIANT_BASE 'Z'
#define ETUDIANT_BASE_PV 5
#define ETUDIANT_BASE_VITESSE 1
#define ETUDIANT_BASE_DEGATS 1

#define ETUDIANT_RAPIDE 'R'
#define ETUDIANT_RAPIDE_PV 4
#define ETUDIANT_RAPIDE_VITESSE 3
#define ETUDIANT_RAPIDE_DEGATS 1

#define ETUDIANT_TANK 'T'   // Beaucoup de PV, avance un tour sur deux, tape deux tourelles à la fois si elles se suivent
#define ETUDIANT_TANK_PV 15
#define ETUDIANT_TANK_VITESSE 1
#define ETUDIANT_TANK_DEGATS 3

#define ETUDIANT_KAMIKAZE 'K'   // Explose devant la tourelle, fait de lourd degats aux tourelles situées au dessus et en dessous
#define ETUDIANT_KAMIKAZE_PV 7
#define ETUDIANT_KAMIKAZE_VITESSE 2
#define ETUDIANT_KAMIKAZE_DEGATS 8

#define ETUDIANT_ALEATOIRE 'A' // Se deplace aleatoirement sur le plateau de 1 à 3 cases par tour
#define ETUDIANT_ALEATOIRE_PV 5
#define ETUDIANT_ALEATOIRE_VITESSE 1
#define ETUDIANT_ALEATOIRE_DEGATS 1 // Degats aleatoires entre 1 et 3

#define ETUDIANT_SAUTEUR 'S' // Saute par dessus la tourelle presente en face de lui (sauf mur). Si deux tourelles se suivent, la deuxieme est detruite
#define ETUDIANT_SAUTEUR_PV 9
#define ETUDIANT_SAUTEUR_VITESSE 1
#define ETUDIANT_SAUTEUR_DEGATS 3 // Degats infligés aux murs



// PROTOTYPES

void ajoutEtudiant(Jeu *jeu, int tour, int ligne, char type, int position, int PV);
Etudiant *dernierEtudiant(Jeu *jeu);
Etudiant *dernierEtudiantLigne(Jeu *jeu, int ligneIndex);
void supprimerEtudiant(Jeu *jeu, Etudiant *E);
Etudiant *prevEtudiant(Jeu *jeu, Etudiant *E);
void nettoyageEtudiants(Jeu *jeu);
void apparitionEtudiant(Jeu *jeu);
int deplacementEtudiant(Jeu *jeu);
int positionBloqueeParTourelle(Jeu *jeu, Etudiant *E, Tourelle **T);
void attaqueEtudiant(Jeu *jeu, Etudiant *E, Tourelle *T);
void pointMortEtudiant(Jeu *jeu, Etudiant *E);


#endif //ETUDIANTS_H