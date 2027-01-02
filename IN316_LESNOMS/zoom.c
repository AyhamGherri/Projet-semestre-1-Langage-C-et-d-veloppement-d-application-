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

//permet de connaitre le nombre d'image que l'on a et renvoie -1 si y'en a pas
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

//grace a pixels_images_liste on cree le chemin dans base_ppm pour lire l'image a la ligne k 
struct image *charger_image(int k,int largeur, int hauteur) {
    char nom[1000];
    char chemin[1100];

    if (fct_nom_image_choisie(k,nom) == NULL) {
        printf("il n'y a pas d'image a la ligne %d\n",k);
        return NULL;
    }

    sprintf(chemin, "IMAGES/BASE_PPM/%dx%d/%s.ppm",largeur,hauteur,nom);

    return lire_image_ppm(chemin);
}
//transforme l'image ppm en image reel, on alloue de la mémoire grace a la hauteur et la largeur de la mémoire puis on remplie pour chaque case du tableau ,r ,v et b
int associer_images(struct image *img, int num[]) {

    pixel *pixels_image = malloc(1024*768*sizeof(pixel));

    if (pixels_image == NULL) {
        printf("Allocation de la mémoire rater avec associer_image\n");
        return -1;
    }

    //on recopie l'image dans un tableau à une dimension et pas 2 parce que parcours il prend que un tableau a une dimension
    for (int i = 0; i < 768; i++) {
        for (int j = 0; j < 1024; j++) {
            pixels_image[i*1024 + j].r= img->rouge[i][j];
            pixels_image[i*1024 + j].v= img->vert[i][j];
            pixels_image[i*1024 + j].b= img->bleu[i][j];
        }
    }

    int resultat=parcours(pixels_image,num);
    free(pixels_image);

    return resultat;
}

//fonction qui dessine l'image mais ne l'affiche pas encore je verrais plus tard comment faire
void dessiner_image(struct image *img, int x, int y) {
    POINT p;

    for (int i = 0; i < img -> hauteur; i++) {          // on parcourt les lignes de l'image
        for (int j = 0; j < img -> largeur; j++) {      // on parcourt les colonnes de l'image
            p.x = x + j;
            p.y = y + i;
            draw_pixel(point, couleur_RGB(img -> rouge[i][j], img -> vert[i][j], img -> bleu[i][j]));
        }
    }
}
//fonction qui permet de savoir si la touche echap a etait appuyer ou
int echap_appuye() {
    int echap = 0;
    int touche = get_key();

    while (touche != -1) {         ///-1 parce que c'est ce que renvoie get_keys quand y'a plus de touche
        if (touche == TOUCHE_ECHAP) {
            echap = 1;
        }
        touche = get_key();
    }
    return echap;
}