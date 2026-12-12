/* projet final */
    
/* Bibliothèques */
#include "stdio.h"
#include "stdlib.h"
#include "dirent.h"
#include "sys/stat.h"
#include "sys/types.h"
#include "string.h"
#include "ctype.h"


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

// PENSER A TOUJOURS METTRE DES RETURN -1 POUR LES ERREURS

//Partie création de dossier


int verifie_dossier(const char *chemin){                        // Fonction qui permet de vérifier si un dossier existe ou non
    struct stat info;                                           // Crée la variable "info" vide qui pourra stocker les informations d'un fichier
    return stat(chemin, &info) == 0 && S_ISDIR(info.st_mode);   // Récupère les données du fichier et les stocks dans "info" ET vérifie si il s'agit bien d'un dossier.
}


void cree_dossier(){                                // Fonction qui permet de crée un dossier si celui ci n'existe pas
    if (!verifie_dossier("IMAGE/BASE_PPM")){        // Utilise la fonction Verifie_dossier pour voir si le dossier "BASE_PPM" existe
        mkdir("IMAGE/BASE_PPM", 0755);              // Si il n'existe pas, on le crée  
    }
    
    char *taille[9]={                               // Crée un tableau contenant des chaînes de caractère pour les tailles que chaque image doivent faire
        "IMAGE/BASE_PPM/1024x768",
        "IMAGE/BASE_PPM/512x384",
        "IMAGE/BASE_PPM/256x192",
        "IMAGE/BASE_PPM/128x96",
        "IMAGE/BASE_PPM/64x48",
        "IMAGE/BASE_PPM/32x24",
        "IMAGE/BASE_PPM/16x12",
        "IMAGE/BASE_PPM/8x6",
        "IMAGE/BASE_PPM/4x3"
    };

    for (int i = 0 ; i < 9 ; i++ ){         // Parcours chaque taille des images
        if (!verifie_dossier(taille[i])){   // Grâce a la fonction "verifie_dossier" on vérifie si chaque taille existe bien dans les dossiers
            mkdir(taille[i], 0755);         // Si il n'existe pas, on le crée 
        }
    }
}

void test_dossier(){                                                            // Fonction qui nous permet de tester si la création de dossier fonctionne bien
    cree_dossier();                                                             // On appel la fonction cree_dossier

    printf("test des dossers :\n");                             
    printf("BASE_PPM existe : %d\n", verifie_dossier("BASE_PPM"));              // Avec la fonction verifie_dossier on verifie si BASE_PPM existe bien grâce a la fonction cree_dossier
    printf("BASE_PPM/4x3 existe : %d\n", verifie_dossier("BASE_PPM/4x3"));      // De même avec un exemple de BASE_PPM/4x3
}

//Convertion PPM

void convertir_ppm(const char *nom){                                                                                // Fonction qui permet de transformer une image de n'importe quelle format en image.ppm, elle prend en paramatrère une chaîne de caractère qui correspond au nom de notre fichier (on ne veut pas la modifier donc on met const)
    char *nouveau = malloc(strlen(nom) + 1);                                                                        // On crée une nouvelle chaîne de caractère qui va stocker en mémoire une copie du nom de l'image (on met le + 1 pour bien prendre en compte le "\0" qui est à la fin de la chaine de caractère)
    if (nouveau == NULL){                                                                                           // On vérifie si nouveau a bien été allouer
        printf("Erreur lors de l'allocation de la mémoire\n");
        return;                                                                                                     // si non alos on quitte la fonction 
    }
    strcpy(nouveau, nom);                                                                                           // On copie le nom de l'image dans notre variable "nouveau"

    char *point = strrchr(nouveau, '.');                                                                            // on définie un pointeur qui va chercher dans notre variable "nouveau" quand il y a eu pour la dérnière fois un "."
    if (point != NULL){                                                                                             // si il y a un point dans le nom de "nouveau"
        *point = '\0';                                                                                              // on ajoute "\0" pour couper tout ce qu'il y a apres le point 
    }

    char commande[250];                                                                                             // On définit une chaine de caractère "commande" qui va stocker la commande magick qui va être écrite dans le terminale 
    snprintf(commande, sizeof commande, "magick IMAGE/BASE/%s -compress none BASE_PPM/%s.ppm", nom, nouveau);       // On écrit dans "commande" la commande magick qui va stocker notre nouvelle image PPM dans le dossier "BASE_PPM" et va s'assurer avec "-compress none" que c'est bien en P3 

    int res = system(commande);                                                                                     // execute dans le terminale la commande de notre chaine de caractère "commande", elle convertie donc le fichier en PPM
    if (res != 0){                                                                                                  // On vérifie si l'image a bien été convertie 
        printf("Erreur lors de la conversion de l'image %s\n", nom);                                                //si non on affiche un message d'erreur et on continue jusqu'au free(nouveau)
    }

    free(nouveau);                                                                                                  // Maintenantr qu'on a convertie notre image en PPM on peut libérer "nouveau"
}

//Ouverture, lecture  et allocation de mémoire pour les images en PPM

FILE *ouverture_fichier_ppm(const char *nom){                                          // Fonction qui permet de lire l'image qu'on vient de convertir en ppm
    FILE *fichier = fopen(nom, "r");
    if (fichier == NULL){
        printf("Erreur lors de l'ouverture du fichier %s\n", nom);
        return NULL;
    }
    return fichier;
}

void sauter_commntaire(FILE *fichier){          // Fonction qui permet de sauter les commentaires 
    while (1){                                  // On rentre dans une boucle pour vérifier chaque élément 
        int c = fgetc(fichier);                 // On définit une variable c qui lit le caractère

        if (c == EOF){                          // On vérifie si on est a la fin du fichier 
            return;                             // Si oui, on sort de la fonction
        }
        else if (c == '#'){                     // sinon, on vérifie si le caractère lu est un # (les commentaires commencent par un #)
            while (c != '\n' && c != EOF){      // Si oui, tant qu'on ne retourne pas a la ligne (pour marquer la fin du commentaire) ou qu'on n'est pas à la fin du fichier
                c = fgetc(fichier);             // On avance 
            }
        }
        else if (isspace(c)){                   // Sinon, on vérifie avec isspace si on a un espace, une tabulation, un retour à la ligne
                                                // Si il y a, juste on passe au caractère suivant 
        }
        else {                                  
            ungetc(c, fichier);                 // Sinon, on remet le caractère dans le flux
            return;                             // Et on quitte la fonction 
        }
    }
}


int lire_entete(FILE *fichier, struct image *img){                              // Fonctio qui permet de lire l'en-tête du fichier PPM et de ranger largeur, hauteur et range dans la structure image
    char magic[3];                                                              // On crée une chaîne de caractère de 3 éléments (2 caractères + '\0')

    if (fscanf(fichier, "%s", magic) != 1){                                     // On vérifie que les 3 premiers éléments soient bien lu (normalement P3\0 devrait être lu), si rien n'est lu on arrete 
        return -1;                                                             
    }
    if (strcmp(magic, "P3") != 0){                                              // On compare magic a P3, si on magic est égal a P3 alors on passe à la suite 
        printf("Le fichier n'est pas au format PPM\n");
        return -1;
    }

    sauter_commntaire(fichier);                                                 // Si il y a un commentaire, on le saute 
    if (fscanf(fichier, "%d %d", &img -> largeur, &img -> hauteur) != 2){       // On lit la largeur et la hauteur 
        return -1;
    }

    sauter_commntaire(fichier);                                                 // Si il y a un commentaire, on le saute 
    if (fscanf(fichier, "%d", &img -> range) != 1){                             // On lit le range 
        return -1;
    }

    return 0;
}

int allouer_pixel(FILE *fichier, struct image *img ) {

    if (fichier == NULL) {
        printf("Erreur fichier");
        return -1;
    }

    if (img == NULL) {
        printf("Erreur image");
        return -1;
    }
    if (img->rouge == NULL || img->vert == NULL || img->bleu == NULL) {
        printf("Erreur, image non allouer");
        return -1;
    }
    
    for (int i = 0; i < img->hauteur; i++) {
        for (int k = 0; k < img->largeur; k++) {
            //On pourrait rajouter le une vérification que le fscanf est bien égale a 3 mais je pense que c'est inutiles car on considere que l'ouverture ppm c'est bien passer
            fscanf( fichier, "%d %d %d", &img->rouge[i][k], &img->vert[i][k], &img->bleu[i][k]);
        }
    }
    return 0;
}

int allouer_memoire_image(struct image *img){          // Fonction qui permet d'allouer de la mémoire 

    if (img == NULL){
        printf("Erreur lors de l'allocation de la mémoire\n");
        return -1;
    }
    if (img->hauteur == 0 || img->largeur == 0) {
        printf("Dimension invalides");
        return -1;
    }
    //On alloue de la mémoire en hauteur et largeur pour chaque composante rgb 
    
    img -> rouge = malloc(img -> hauteur * sizeof(int *)); 
    img -> vert = malloc(img -> hauteur * sizeof(int *)); 
    img -> bleu = malloc(img -> hauteur * sizeof(int *)); 
    if (img -> rouge == NULL || img -> vert == NULL || img -> bleu == NULL) {

        return -1;
    }

    int i;

    for (i = 0; i < img -> hauteur; i++){
        img -> rouge[i] = malloc(img -> largeur * sizeof(int ));
        img -> vert[i] = malloc(img -> largeur * sizeof(int ));  
        img -> bleu[i] = malloc(img -> largeur * sizeof(int ));

        if (img -> rouge[i] == NULL || img -> vert[i] == NULL || img -> bleu[i] == NULL) {
            return -1;
        }
    }
    return 0;
}

void libere_image(struct image *img){           // Fonction qui permet de liberer l'image 
    if (img == NULL){
        return;
    }

    int i; 
    
    for (i = 0; i < img -> hauteur; i++){
        if (img -> rouge != NULL){
            free(img -> rouge[i]);
        }
        if (img -> vert != NULL){
            free(img -> vert[i]);
        }
        if (img -> bleu != NULL){
            free(img -> bleu[i]);
        }
    }

    free(img -> rouge);
    free(img -> vert);
    free(img -> bleu);

    free(img);
}


struct image *lire_image_ppm (char *nom) {
    //On ouvre le fichier
    FILE* fichier = ouverture_fichier_ppm(nom);
    if (fichier == NULL) {
        printf("Fichier NULL");
        return NULL;
    }

    // on alloue la mémoire pour acceuilir l'image
    struct image *img = malloc(sizeof(struct image));
    
    if (img== NULL) {
        printf("Allocation mémoire impossible");
        fclose(fichier);
        return NULL;
    }

    //On initialise a NULL car si on trouve une erreur et que l'on free() un pointeur pas initialiser on aura une erreur.
    img->rouge = NULL;
    img->vert = NULL;
    img->bleu = NULL;

    //on lit l'entete
    if (lire_entete(fichier,img)==-1) {
        printf("Entete non valide");
        fclose(fichier);
        free(img);
        return NULL;
    }

    //lire_entete(fichier,img);

    //on alloue la mémoire pour acceuilir l'image
    if (allouer_memoire_image(img)==-1) {
        printf("Erreur allocation largeur et hauteur de l'image");
        fclose(fichier);
        libere_image(img);
        return NULL;
    }

    //allouer_memoire_image(img);

    //on alloue chaque pixel de l'image
    if (allouer_pixel(fichier,img)==-1) {
        printf("Erreur allocation pixel de l'image");
        fclose(fichier);
        libere_image(img);
        return NULL;
    }

    //allouer_pixel(fichier,img);

    fclose(fichier);
    return img;
}


//Fonction de Test
void test_conversion(){
    printf("test de la conversion :\n");
    convertir_ppm("ArcDeTriomphe.jpg");
}


// fonction de la question 3 (h) qui permet de stocker les 

int stockage_pixels_images_liste(){

}


// fonction qui calcule les moyennes de pixels

void moyenne_images(struct image *img, int **rouge, int **vert, int **bleu) {
    long somme_rouge = 0;
    long somme_vert = 0;
    long somme_bleu = 0;

    for (int i = 0; i < img->hauteur; i++) {
        for (int j = 0; j < img->largeur; j++) {
            somme_rouge += rouge[i][j]; //la somme des pixels
            somme_vert += vert[i][j];
            somme_bleu += bleu[i][j];
        }
    }

    long total_pixels = img->largeur * img->hauteur; // Calcul du nombre total de pixels H x L
    int moyenne_rouge = somme_rouge / total_pixels;
    int moyenne_vert = somme_vert / total_pixels;
    int moyenne_bleu = somme_bleu / total_pixels;

}

// fonction qui permet de crée le chemin jusqu'a l'image que l'on doit afficher.

int chemin_de_chaque_image(char *chem) {

}


int main(){
    //Pour l'instatn c'est juste un teste du début
    struct image *img = lire_image_ppm("test.ppm");
    if (img == NULL) {
        printf("ERREUR");
        return 1;
    }

    for (int i = 0; i < img->hauteur; i++) {
        for (int j = 0; j < img->largeur; j++) {
            printf("pixel %d %d : rouge=%d, vert=%d, bleu=%d\n",
                   i, j,
                   img->rouge[i][j],
                   img->vert[i][j],
                   img->bleu[i][j]);
        }
    }
    
    libere_image(img);

    return 0;
}
