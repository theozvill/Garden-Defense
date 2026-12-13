#ifndef COMMON_H
#define COMMON_H

#define LIGNES 7    // NE PAS TOUCHER
#define COLONNES 15 // NE PAS TOUCHER
#define TAILLEBUFFER 100    // Taille du buffer de lecture de fichier


// STRUCTURES

typedef struct tourelle {
    int type;
    int pointsDeVie;
    int ligne;
    int position;
    int prix;
    int degats; // Degats infligés par la tourelle
    struct tourelle* next;
} Tourelle;

typedef struct etudiant {
    int type;
    int pointsDeVie;
    int ligne;
    int position;
    int vitesse;
    int tour;
    int degats; // Degats infligés par l'etudiant
    struct etudiant* next;  // Pointeur vers l'etudiant suivant sur la meme ligne
    struct etudiant* next_line; // Pointeur vers l'etudiant en tete de la ligne suivante
    struct etudiant* prev_line; // Pointeur vers l'etudiant en tete de la ligne precedente
} Etudiant;

typedef struct {
    Tourelle* tourelles;    // Pointeur vers la premiere tourelle
    Etudiant* etudiants;    // Pointeur vers le premier etudiant
    Etudiant* TabEtu[LIGNES];    // Tableau de pointeurs vers les etudiants en tete de ligne
    int cagnotte;
    int tour;
    int tourMax;    // Nombre max de tour d'apparition (Utilisé pour l'affichage des vagues)
    int score;  // Score du joueur
    int niveau; // Niveau selectionné par le joueur (Utilisé pour ouvrir les fichier de meilleur score)
    int vague;  // Vague actuelle (Mode survival)
} Jeu;

// PROTOTYPES

int lire(char *buffer, int longueur);
void viderBuffer(void);
int lireLigneFichier(FILE *f, char *buffer, int longueur);
int ligneVide(char *Ligne);

#endif //COMMON_H