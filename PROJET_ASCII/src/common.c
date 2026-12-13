#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"


int lire(char *buffer, int longueur){   // Securité pour lire ce qui est entré par l'utilisateur
    char *positionEntree = NULL;
 
    if(fgets(buffer, longueur, stdin) != NULL){
        positionEntree = strchr(buffer, '\n');
        if (positionEntree != NULL)
            *positionEntree = '\0';
        
        else
            viderBuffer();

        return 1;
    }
    else{
        viderBuffer();
        return 0;
    }
}

void viderBuffer(void){ // Vide le buffer d'entrée (stdin)
    char c = 0;
    while(c!='\n' && c!= EOF)
        c = getchar();
}

int lireLigneFichier(FILE *f, char *buffer, int longueur){   // Securité pour lire une ligne d'un fichier
        if(fgets(buffer, longueur, f) == NULL)
            return 0;

        char *positionEntree = strchr(buffer, '\n');
        if(positionEntree == NULL)  // Si la ligne est trop longue
            return 0;

        *positionEntree = '\0';
        return 1;
    }


int ligneVide(char *Ligne){    // Verifie si la ligne est vide.
    int i=0;
    while((Ligne[i]== ' ') || (Ligne[i]=='\t'))
        i++;
    if((Ligne[i] == '\n') || (Ligne[i] == '\0')) 
        return 1;
    return 0;
}


