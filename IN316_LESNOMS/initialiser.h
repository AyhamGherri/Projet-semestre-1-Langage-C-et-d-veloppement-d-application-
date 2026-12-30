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
//on met toutes les fonctions utiliser dans mosaique.c test.c et zoom.c
struct image *lire_image_ppm(char *nom);
void libere_image(struct image *img);
int verifie_dossier(const char *chemin);
int cree_dossier(void);
char *convertir_ppm(const char *nom);
FILE *ouverture_fichier(const char *nom);
int lire_entete(FILE *fichier, struct image *img);
int lire_pixel(FILE *fichier, struct image *img);
int allouer_memoire_image(struct image *img);
struct image *recadrer_image(struct image *img);
struct image *redimensionner_image(struct image *img);
int ecrire_image_ppm(struct image *img, const char *nom);
int moyenne_4_pixels(int **couleur, int i, int j);
struct image *reduire_image(struct image *img);
struct image *generer_image(struct image *img, char *nom);
void moyenne_images(struct image *img, int *r, int *v, int *b);
int stockage_pixels_images_liste(FILE *fichier, const char *nom, struct image *img);
#endif