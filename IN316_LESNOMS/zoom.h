#ifndef ZOOM_H
#define ZOOM_H

#define NB_MORCEAUX 256     
#define TEMPS_ATTENTE 1000  //c'est le tempd d'attente entre l'affichage de 2 image qui depend doonc de la puissance de l'ordinateur
#define TOUCHE_ECHAP 27     

int compter_images();
struct image *charger_image(int k,int largeur,int hauteur);
int associer_images(struct image *img,int num[]);
void dessiner_image(struct image *img,int x,int y);
int echap_appuye();
int afficher_morceaux(int num[],int largeur,int hauteur,int nb_images);
int zoom(char nom_image[]);
#endif