#ifndef JEU_H
#define JEU_H

#include "common.h"

// PROTOTYPES

Jeu *initialisationJeu(void);
void nettoyageJeu(Jeu *jeu);

int chargerPartie(char *NomFichier, Jeu *jeu);
void afficherVague(Jeu *jeu);
void jouerTour(Jeu *jeu);
void afficherPlateau(Jeu* jeu);

void survialMode(Jeu *jeu);
void genererVague(Jeu *jeu, int nbEtudiants, int vague);
int jouerVague(Jeu *jeu);

#endif // JEU_H