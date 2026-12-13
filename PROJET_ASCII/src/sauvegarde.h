#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "common.h"

// PROTOTYPES

void sauvegarder(char *NomFichier, Jeu *jeu);
void chargerSauvegarde(char *NomFichier, Jeu *jeu);

void meilleurScore(Jeu *jeu);
void afficherMeilleurScore(char *fichier);


#endif // SAUVEGARDE_H