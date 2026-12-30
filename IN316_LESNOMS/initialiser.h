#ifndef INITIALISER_H
#define INITIALISER_H
#define LARGEUR 1024
#define HAUTEUR 768
#define MAXVAL 255 // c'est la valeur max pour un pixel


struct image {
    int largeur, hauteur;
    int range; 

    int** rouge;
    int** vert;
    int** bleu;
};
struct image *lire_image_ppm(char *nom);
void libere_image(struct image *img);
#endif