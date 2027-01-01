#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "initialiser.h" 
#include "mosaique.h"
#include "zoom.h"
#include "uvsqgraphics_2.h"
#undef rouge
#undef vert
#undef bleu

int compteur_image() {
    FILE *fichier = fopen("IMAGES/pixels-images.liste","r");
    if (fichier == NULL){
        printf("Erreur lors de l'ouverture de pixels-images.liste\n");
        return -1;
    }
    char nom_img[500];
    int r, v, b;
    int nb_images = 0;
    
    while (fscanf(fichier,"%499s %d %d %d",nom,&r,&v,&b) == 4) {
        nb_images+=1;
    }
    fclose(ficheir);
    if (nb_images == 0) {
        printf("pixels-images.liste est vide\n");
        return -1;
    }
    return nb_images
}