#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "initialiser.h" 
#include "mosaique.h"

//fonction qui calcul la moyenne des 12 pixels de l'image 4x3
pixel moyenne_pixels(pixel tab[12]) {
    pixel m = {0, 0, 0};
    for (int i = 0; i < 12; i++) {
        m.r += tab[i].r;
        m.v += tab[i].v;
        m.b += tab[i].b;
    }
    m.r /= 12; m.v /= 12; m.b /= 12;
    return m;
}


/*Choisir l'image la plus proche pour chaque morceau : 
lire pixels-images.liste, calculer la difference entre les couleurs et garder la plus petite.
Cette fct renvoie un int : c'est le numero de l'image la plus proche sachant que les images 
sont traitées en liste dans un ordre partant de 0*/

int choisir_image(pixel pix_4x3) {
    FILE* fichier = fopen("IMAGES/pixels-images.liste", "r");

    if (fichier == NULL) {
        perror("erreur de fopen");
        return -1;
    }

    int ecart_min = 1000;  //1000 suffit, car la somme ne peut pas dépasser 765 (255 * 3).
    int rouge, vert, bleu;
    char nom[300];
    int image_la_plus_proche = 0;
    int ligne_lue = 0;

    //tant que fscanf lit bien 4 trucs (parce que j'aurais bien fait un for mais j'arrivais pas a récupérer le nb de lignes du fichier (ie la condition d'arrêt))
    while(fscanf(fichier, "%299s %d %d %d", nom, &rouge, &vert, &bleu) == 4) {
        
        int ecart_rouge = abs(rouge - pix_4x3.r);
        int ecart_vert = abs(vert - pix_4x3.v);
        int ecart_bleu = abs(bleu - pix_4x3.b);

        int somme_ecarts = ecart_rouge + ecart_vert + ecart_bleu;

        if (somme_ecarts < ecart_min) {
            ecart_min = somme_ecarts;
            image_la_plus_proche = ligne_lue;
        }

        ligne_lue += 1;
    }

    if (ligne_lue == 0) {
        fclose(fichier);
        printf("pixels_images.listes n'a aucune ligne\n");
        return -1;
    }

    fclose(fichier);

    return image_la_plus_proche;
}







int parcours(pixel* p, int num[]) {
    int x, y;

    for (x=0; (x < 768); x+=3) {  //grande boucle sur les lignes
        for (y=0; (y < 1024); y+=4) {  //grande boucle sur les colonnes

            pixel tab_pixel[12]; //liste a une seule dim !! -> ex : 012 456 789 -> 2 = pixel de la premiere ligne, 3eme colonne


            int i, j;

            for(i=0; (i<3); i++) {       //petite boucle sur les 3 lignes du tab 4x3
                for(j=0; (j<4); j++) {   //petite boucle sur les 4 colonnes du tab 4x3

                    tab_pixel[i*4 + j] = p[(x+i)*1024 + (y+j)];  //aller à la ligne x + i, puis avancer de y + j colonnes
                                                                //chaque ligne est constituée de 1024 pixels donc la ligne x+i commence à (x + i) * 1024
                }
            }

            pixel pix_4x3 = moyenne_pixels(tab_pixel);

            int resultat = choisir_image(pix_4x3);

            if (resultat == -1) {
                printf("Erreur dans le parcours dans mosaique.c\n");
                return -1;
            }
            num[(x/3)*256 + (y/4)] = resultat;
            //x et y avancent de 3 et 4 sauts d'un coup
             // 1024/4 = 256 et 768/3 = 256 : le tab fait 256 lignes par 256 colonnes
            /*Tab à une dimension : lecture ligne par ligne : la ligne 0 occupe les cases 0 à 255, la ligne 1 les cases 256 à 511, etc. 
            Pour atteindre la ligne r, il faut donc sauter r lignes complètes de 256 cases, soit r * 256. Ensuite on ajoute la colonne c, qui indique la position dans la ligne.*/ 


            // if ((x==0) && (y<16)) {
            //     printf("x : %d, y : %d, pix_4x3 : %d %d %d\n", x, y, pix_4x3.r, pix_4x3.v, pix_4x3.b); //printf de vérif
            // }
        }
    }
    return 0;
}







//fct qui retrouve le nom de l'image grace au numéro de la ligne de la pixels-images.liste
//utile pour construire_mosaique
char* fct_nom_image_choisie(int k, char nom[1000]) {  //renvoie un pointeur vers des caractères quui constituent le nom
    
    FILE* fichier = fopen("IMAGES/pixels-images.liste", "r");

    if (fichier == NULL) {
        perror("erreur de fopen");
        return NULL;
    }


    int tour = 0;
    int rouge, vert, bleu;

    while(fscanf(fichier, "%299s %d %d %d", nom, &rouge, &vert, &bleu) == 4) {
        
        if (tour == k) {
            fclose(fichier);

            return nom; //le nom de l'image correspondant
        }

        tour += 1;
    }

    fclose(fichier);

    return NULL;  //cas où il n'y a pas de ref d'image a la ligne demandée
}







pixel* construire_mosaique(int largeur_image, int hauteur_image, int num[256*256]) {   //num = numéro de ligne de l'image choisie dans pixels-images.liste, en comptant à partir de 0.

    pixel* T_image_choisie = (pixel*)malloc((largeur_image * hauteur_image) * sizeof(pixel));
    if (!T_image_choisie) {
        exit(1); //verifier que malloc a reussi
    }

    char chemin_image_choisie[1000];
    char T_nom_image_choisie[1000];

    int x, y;

    for (x=0; (x < 768); x+=3) {        //boucles sur les pixels de toute l'image
        for (y=0; (y < 1024); y+=4) {

            char* var_test_fct_nom_image_choisie = fct_nom_image_choisie(num[(x/3)*256 + (y/4)], T_nom_image_choisie); //numero de la ligne actuelle, tableau qui stocke le nom de l'image choisie (on en a besoin pour construire le chemin juste après)

            
            if (var_test_fct_nom_image_choisie == NULL) { //test si la fct a bien pu renvoyer un nom et pas NULL (pour eviter que ça fasse buguer le sprintf qui suit)
                fprintf(stderr, "pas d'image associée à cette ligne de pixels-images.liste");

                free(T_image_choisie);
                return NULL; 
            }


            sprintf(chemin_image_choisie, "IMAGES/BASE_PPM/4x3/%s.ppm", T_nom_image_choisie);  //on ecrit le chemin

            if (x == 0 && y < 16) {
                printf("%d %s %s\n", num[(x/3)*256 + (y/4)], T_nom_image_choisie, chemin_image_choisie);
            }

            struct image* img_choisie = lire_image_ppm(chemin_image_choisie);
            if (img_choisie == NULL) {
                free(T_image_choisie);
                return NULL;
            }

            int i, j;

            for(i=0; (i<3); i++) {       //boucles sur le bloc de 12 pixels    
                for(j=0; (j<4); j++) {

                    T_image_choisie[(x+i)*1024 + (y+j)].r = img_choisie->rouge[i][j];
                    T_image_choisie[(x+i)*1024 + (y+j)].v = img_choisie->vert[i][j];
                    T_image_choisie[(x+i)*1024 + (y+j)].b = img_choisie->bleu[i][j];
                }
            }

            libere_image(img_choisie);
        }
    }

    return T_image_choisie;
}

//free(T_image_choisie);






//fct int qui retourne 0 si ça a marché. Pas void parce que j'ai mis un return EXIT FAILURE
int ecrire_mosaique(pixel* T_image_choisie, int largeur_image, int hauteur_image) {

    if (T_image_choisie == NULL || largeur_image <=0 || hauteur_image<=0) {
        return EXIT_FAILURE;
    }

    FILE* f_image_mosaique = fopen("IMAGES/mosaique.ppm", "w");

    if (f_image_mosaique == NULL) {
                perror("erreur de fopen");
                return EXIT_FAILURE;
            }

    //ecriture de l'en-tête
    fprintf(f_image_mosaique, "P3\n %d %d\n 255\n", largeur_image, hauteur_image); 

    for (int i=0; i < hauteur_image; i++) {
        for (int j=0; j< largeur_image; j++) {

            fprintf(f_image_mosaique, "%d %d %d ", T_image_choisie[(i*largeur_image) + j].r, T_image_choisie[(i*largeur_image) + j].v, T_image_choisie[(i*largeur_image) + j].b);
        }

        fprintf(f_image_mosaique, "\n"); //retour a la ligne après une ligne de pixels
    } 

    fclose(f_image_mosaique);

    return 0;
}







/*mosaique (dans mosaique.c) ouvre le fichier 1024×768 de l'image de référence, 
le lit en mémoire avec lire_image_ppm, puis appelle parcours(p, num)*/
/*mosaique est une fonction intermédiaire : elle ouvre l'image de référence, appelle 
parcours, puis construire_mosaique. Le fichier mosaique.c ne contient pas de main.*/

int mosaique(char nom_image_reference[300], int num[256*256]) {

    if (system("make initialiser && ./initialiser") != 0) {
        return EXIT_FAILURE;
    }

    char *adresse_point = strrchr(nom_image_reference,'.');
    if (adresse_point!= NULL) {
        *adresse_point = '\0';
    }

    char chemin_1024x768[300];
    sprintf(chemin_1024x768, "IMAGES/BASE_PPM/1024x768/%s.ppm", nom_image_reference);

    struct image* img_ref = lire_image_ppm(chemin_1024x768);
    if (img_ref == NULL) {
        return EXIT_FAILURE;
    }

    int largeur_image = 1024;
    int hauteur_image = 768;

    pixel* p = (pixel*)malloc((largeur_image * hauteur_image) * sizeof(pixel));
    if (p == NULL) {
        libere_image(img_ref);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < hauteur_image; i++) {
        for (int j = 0; j < largeur_image; j++) {
            p[i * largeur_image + j].r = img_ref->rouge[i][j];
            p[i * largeur_image + j].v = img_ref->vert[i][j];
            p[i * largeur_image + j].b = img_ref->bleu[i][j];
        }
    }

    if (parcours(p, num) == -1) {
        free(p);
        libere_image(img_ref);
        return EXIT_FAILURE;
    }

    pixel* T_image_choisie = construire_mosaique(largeur_image, hauteur_image, num);

    if (T_image_choisie != NULL) {
        ecrire_mosaique(T_image_choisie, 1024, 768);
    }

    free(T_image_choisie);    //(au cas où j'ai vérfié et free(NULL) ne fait rien)

    free(p);
    libere_image(img_ref);

    return 0;
}

#ifndef SANS_MAIN
int main(int argc, char *argv[]) {
    int num[256*256];
    if (argc != 2) {
        printf("faire: ./mosaique nom_image\n");
        return -1;
    }
    return mosaique(argv[1], num);
}
#endif