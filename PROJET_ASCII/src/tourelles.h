#ifndef TOURELLES_H
#define TOURELLES_H
#include "common.h"

#define TOURELLE_BASE 1
#define PRIX_TOURELLE_BASE 100
#define PV_TOURELLE_BASE 3
#define DEGATS_TOURELLE_BASE 1

#define TOURELLE_RALENTISSEUR 2 // Mets la vitesse des etudiants à 1 (n'a donc pas d'effet sur les etudiants deja à 1)
#define PRIX_TOURELLE_RALENTISSEUR 150
#define PV_TOURELLE_RALENTISSEUR 3
#define DEGATS_TOURELLE_RALENTISSEUR 1

#define TOURELLE_MINE 3 // explose si un ennemi est devant (degats à l'etudiant juste derriere si present)
#define PRIX_TOURELLE_MINE 50
#define PV_TOURELLE_MINE 1
#define DEGATS_TOURELLE_MINE 8

#define TOURELLE_ZONE 4 // fais des degats à tous les ennemis sur la ligne. Attaque un tour sur 4
#define PRIX_TOURELLE_ZONE 250
#define PV_TOURELLE_ZONE 2
#define DEGATS_TOURELLE_ZONE 2

#define TOURELLE_MUR 5  // empeche les etudiants de passer
#define PRIX_TOURELLE_MUR 50
#define PV_TOURELLE_MUR 8
#define DEGATS_TOURELLE_MUR 0


// PROTOTYPES

void ajoutTourelle(Jeu *jeu, int type, int ligne, int position, int prix, int PV, int degats);
Tourelle *derniereTourelle(Jeu *jeu);
void supprimerTourelle(Jeu *jeu, Tourelle *T);
Tourelle *prevTourelle(Jeu *jeu, Tourelle *T);
void nettoyageTourelles(Jeu *jeu);
void afficherTourellesDisponibles(void);
void placerTourelle(Jeu *jeu);
int tourellePresente(Jeu *jeu, int ligne, int position);
void tireTourelle(Jeu *jeu);



#endif //TOURELLES_H