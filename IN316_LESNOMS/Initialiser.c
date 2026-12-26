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

// PENSER A TOUJOURS METTRE DES RETURN -1 POUR LES ERREURS (quand c'est des int, sinon quand c'est un void on fait juste "return;" et pour le reste on renvoie NULL)

int verifie_dossier(const char *chemin){                        // Fonction qui permet de vérifier si un dossier existe ou non
    struct stat info;                                           // Crée la variable "info" vide qui pourra stocker les informations d'un fichier
    return stat(chemin, &info) == 0 && S_ISDIR(info.st_mode);   // Récupère les données du fichier et les stocks dans "info" ET vérifie si il s'agit bien d'un dossier.
}


int cree_dossier(){                                                                 // Fonction qui permet de crée un dossier si celui ci n'existe pas
    if (!verifie_dossier("IMAGES")){                                                // Utilise la fonction Verifie_dossier pour voir si le dossier "IMAGES" existe
        if(mkdir("IMAGES", 0755) != 0){                                             // Si il n'existe pas, on le crée et on vérifie que la création a fonctionné
            printf("Erreur lors de la création du dossier IMAGES\n");
            return -1;
        }  
    }   
    if (!verifie_dossier("IMAGES/BASE")){                                           // Utilise la fonction Verifie_dossier pour voir si le dossier "BASE" existe
        if(mkdir("IMAGES/BASE", 0755) != 0){                                        // Si il n'existe pas, on le crée et on vérifie que la création a fonctionné
            printf("Erreur lors de la création du dossier IMAGES/BASE\n");
            return -1;
        } 
    }
    if (!verifie_dossier("IMAGES/BASE_PPM")){                                       // Utilise la fonction Verifie_dossier pour voir si le dossier "BASE_PPM" existe
        if(mkdir("IMAGES/BASE_PPM", 0755) != 0){                                    // Si il n'existe pas, on le crée et on vérifie que la création a fonctionné
            printf("Erreur lors de la création du dossier IMAGES/BASE_PPM\n");
            return -1;
        }               
    }
    char *taille[9]={                                                               // Crée un tableau contenant des chaînes de caractère pour les tailles que chaque image doivent faire
        "IMAGES/BASE_PPM/1024x768",
        "IMAGES/BASE_PPM/512x384",
        "IMAGES/BASE_PPM/256x192",
        "IMAGES/BASE_PPM/128x96",
        "IMAGES/BASE_PPM/64x48",
        "IMAGES/BASE_PPM/32x24",
        "IMAGES/BASE_PPM/16x12",
        "IMAGES/BASE_PPM/8x6",
        "IMAGES/BASE_PPM/4x3"
    };
    for (int i = 0 ; i < 9 ; i++ ){                                                 // Parcours chaque taille des images
        if (!verifie_dossier(taille[i])){                                           // Grâce a la fonction "verifie_dossier" on vérifie si chaque taille existe bien dans les dossiers
            if(mkdir(taille[i], 0755) != 0){                                        // Si il n'existe pas, on le crée et on vérifie que la création a fonctionné
                printf("Erreur lors de la création du dossier %s\n", taille[i]);
                return -1;
            }         
        }
    }
    return 0;
}

char *convertir_ppm(const char *nom){                                                                                           // Fonction qui permet de transformer une image de n'importe quelle format en image.ppm, elle prend en paramatrère une chaîne de caractère qui correspond au nom de notre fichier (on ne veut pas la modifier donc on met const)
    char *nouveau = malloc(strlen(nom) + 1);                                                                                    // On crée une nouvelle chaîne de caractère qui va stocker en mémoire une copie du nom de l'image (on met le + 1 pour bien prendre en compte le "\0" qui est à la fin de la chaine de caractère)
    if (nouveau == NULL){                                                                                                       // On vérifie si nouveau a bien été allouer
        printf("Erreur lors de l'allocation de la mémoire\n");
        return NULL;                                                                                                            // si non alos on quitte la fonction 
    }
    strcpy(nouveau, nom);                                                                                                       // On copie le nom de l'image dans notre variable "nouveau"

    char *point = strrchr(nouveau, '.');                                                                                        // on définie un pointeur qui va chercher dans notre variable "nouveau" quand il y a eu pour la dérnière fois un "."
    if (point != NULL){                                                                                                         // si il y a un point dans le nom de "nouveau"
        *point = '\0';                                                                                                          // On remplace le dernier point par "\0" comme ca on supprime l'extension du nom 
    }

    char commande[1024];                                                                                                        // On définit une chaine de caractère "commande" qui va stocker la commande magick qui va être écrite dans le terminale 
    int n = snprintf(commande, sizeof(commande), "magick IMAGES/BASE/%s -compress none IMAGES/BASE_PPM/%s.ppm", nom, nouveau);  // On écrit dans "commande" la commande magick qui va stocker notre nouvelle image PPM dans le dossier "BASE_PPM" et va s'assurer avec "-compress none" que c'est bien en P3 

    if (n < 0 || n >= 1024){                                                                                                    // Si le nombre de caractère est inférieur a 0 ou supérieur ou égale a 1000 alors on libère la mémoire allouer
        printf("Erreur lors de la creation de la commande\n");                                                                  // On affiche une erreur
        free(nouveau);                                                                                                          // Et on libère la mémoire allouer par nouveau
        return NULL;
    }

    int res = system(commande);                                                                                                 // execute dans le terminale la commande de notre chaine de caractère "commande", elle convertie donc le fichier en PPM
    if (res != 0){                                                                                                              // On vérifie si l'image a bien été convertie 
        printf("Erreur lors de la conversion de l'image %s\n", nom);                                                            //si non on affiche un message d'erreur et on continue jusqu'au free(nouveau)
        free(nouveau);
        return NULL;
    }

    return nouveau;
}

FILE *ouverture_fichier(const char *nom){                           // Fonction qui permet de lire l'image qu'on vient de convertir en ppm
    FILE *fichier = fopen(nom, "r");                                    // On ouvre le fichier en mode lecture (read)
    if (fichier == NULL){                                               // Si le fichier ne s'ouvre pas 
        printf("Erreur lors de l'ouverture du fichier %s\n", nom);      // On affiche une erreur
        return NULL;
    }
    return fichier;                                                     
}

void sauter_commentaire(FILE *fichier){         // Fonction qui permet de sauter les commentaires 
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
    if (fscanf(fichier, "%2s", magic) != 1){                                    // On lit au max 2 caractères dans magic et on vérifie que la lecture a fonctionner 
        return -1;                                                             
    }
    if (strcmp(magic, "P3") != 0){                                              // On compare magic a P3, si on magic est égal a P3 alors on passe à la suite 
        printf("Le fichier n'est pas au format PPM\n");
        return -1;
    }
    sauter_commentaire(fichier);                                                // Si il y a un commentaire, on le saute 
    if (fscanf(fichier, "%d %d", &img -> largeur, &img -> hauteur) != 2){       // On lit la largeur et la hauteur 
        return -1;
    }
    sauter_commentaire(fichier);                                                // Si il y a un commentaire, on le saute 
    if (fscanf(fichier, "%d", &img -> range) != 1){                             // On lit le range 
        return -1;
    }
    return 0;
}

int lire_pixel(FILE *fichier, struct image *img ) {
    if (fichier == NULL) {
        printf("Erreur fichier\n");
        return -1;
    }
    if (img == NULL) {
        printf("Erreur image\n");
        return -1;
    }
    if (img->rouge == NULL || img->vert == NULL || img->bleu == NULL) {
        printf("Erreur, image non allouer\n");
        return -1;
    }
    for (int i = 0; i < img->hauteur; i++) {
        for (int k = 0; k < img->largeur; k++) {
            if(fscanf(fichier, "%d %d %d", &img->rouge[i][k], &img->vert[i][k], &img->bleu[i][k]) != 3){
                printf("Erreur lors de la lecture des pixels\n");
                return -1;
            }
        }
    }
    return 0;
}

int allouer_memoire_image(struct image *img){                                               // Fonction qui permet d'allouer de la mémoire 
    if (img == NULL){
        printf("Erreur lors de l'allocation de la mémoire\n");
        return -1;
    }
    if (img -> hauteur <= 0 || img -> largeur <= 0) {
        printf("Dimension invalides\n");
        return -1;
    }
    //On alloue de la mémoire en hauteur et largeur pour chaque composante rgb 

    img -> rouge = calloc(img -> hauteur, sizeof(int *)); 
    img -> vert = calloc(img -> hauteur, sizeof(int *)); 
    img -> bleu = calloc(img -> hauteur, sizeof(int *)); 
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
    FILE* fichier = ouverture_fichier(nom);                             // On ouvre le fichier
    if (fichier == NULL) {
        printf("Fichier NULL\n");
        return NULL;
    }

    struct image *img = malloc(sizeof(struct image));                   // on alloue la mémoire pour acceuilir l'image
    
    if (img == NULL) {
        printf("Allocation mémoire impossible\n");
        fclose(fichier);
        return NULL;
    }

    img -> rouge = NULL;                                                // On initialise a NULL car si on trouve une erreur et que l'on free() un pointeur pas initialiser on aura une erreur.
    img -> vert = NULL;
    img -> bleu = NULL;

    if (lire_entete(fichier,img) == -1) {                               // on lit l'entete
        printf("Entete non valide\n");
        fclose(fichier);
        free(img);
        return NULL;
    }

    if (allouer_memoire_image(img) == -1) {                             // on alloue la mémoire pour acceuilir l'image
        printf("Erreur allocation largeur et hauteur de l'image\n");
        fclose(fichier);
        libere_image(img);
        return NULL;
    }

    if (lire_pixel(fichier,img) == -1) {                                // On lit les pixels et on les stocke dans les matrices des composantes rouge, vert bleu
        printf("Erreur allocation pixel de l'image\n");
        fclose(fichier);
        libere_image(img);
        return NULL;
    }

    fclose(fichier);
    return img;
}

struct image *recadrer_image(struct image *img){                                    // Fonction qqui permet de recadrer un image en 4/3
    if (img == NULL || img -> largeur < 4 || img -> hauteur < 3){                   // on vérifie qu'on a bien une image et que cette image a au moins 4 pixels en largeur et 3 en hauteur
        printf("Erreur l'image n'est pas dans le bon format\n");                    // si une des conditions n'est pas vérifier on affiche une erreur
        return NULL;
    }

    int k_largeur = img -> largeur / 4;                                             // on calcul le coeff max de la largeur 
    int k_hauteur = img -> hauteur / 3;                                             // on calcul le coeff max de la hauteur 
    int k;                                                                          // on stock le plus petit coeff entre celui de la largeur et celui de la hauteur 

    if (k_largeur < k_hauteur){                                                     // on vérifie quelle coeff est le plus petit entre le coeff max de la largeur et le coeff max de la hauteur 
        k = k_largeur;                                                              // Si c'est le coeff max de la largeur, on stock dans k le coeff max de la largeur 
    }
    else {
        k = k_hauteur;                                                              // sinon on stock dans k le coeff max de la hauteur 
    }
    
    int nouv_largeur = 4 * k;                                                       // On attribue la nouvelle largeur avec le plus petit coeff max entre la largeur et la hauteur pour obtenir un format qui correspond au format 4/3
    int nouv_hauteur = 3 * k;                                                       // pareil avec la hauteur
    int decalage_x = (img -> largeur - nouv_largeur) / 2;                           // On calcul le nombre de pixel a supprimer a gauche et a droite (la division par 2 nous permet d'avoir le nombre de pixel correspondant au nombre de pixel qu'on va supprimer a gauche et a droite, exemple si il y a un surplus de 8 pixels, 8/2 = 4, donc on supprime 4 pixels a gauche et 4 pixels a droite (si c'est impaire (exemple : 9) alors 4 pixels a gauche et 5 a droite))
    int decalage_y = (img -> hauteur - nouv_hauteur) / 2;                           // pareil avec les pixels en haut et bas

    struct image *nouv = malloc(sizeof(struct image));                              // on alloue de la mémoire pour stocker notre nouvelle image
 
    if (nouv == NULL){                                                              // On vérifie si l'allocation de la mémoire a bien fonctionner
        printf("Erreur lors de la création de  la nouvelle image\n");
        return NULL;
    }
 
    nouv -> largeur = nouv_largeur;                                                 // On stock la largeur calcué dans la nouvelle image 
    nouv -> hauteur = nouv_hauteur;                                                 // pareil avec la hauteur 
    nouv -> range = img -> range;                                                   // on garde la valeur du range de l'ancienne image dans la nouvelle image 
    nouv -> rouge = NULL;                                                           // on indique que la mémoir pour le rouge n'a pas été encore allouer
    nouv -> vert = NULL;                                                            // pareil pour le vert
    nouv -> bleu = NULL;                                                            // pareil pour le bleu
 
    if (allouer_memoire_image(nouv) == -1){                                         // Avec la fonction allouer_memoire_image on alloue la mémoire de nos 3 couleurs (rouge, vert et bleu)
        libere_image(nouv);                                                         // si l'allocation de la mémoire de l'image échoue, on libere la mémoire allouer
        return NULL;                                                                // et on quitte la focntion
    }
  
    int i, j;
    for (i = 0; i < nouv_hauteur; i++){                                             // On parcours les lignes de la nouvelle image 
        for (j = 0; j < nouv_largeur; j++){                                         // pareil avec les colonnes 
            nouv -> rouge[i][j] = img -> rouge[i + decalage_y][j + decalage_x];     // on copie la composante rouge correspondante a celle de l'image d'origine 
            nouv -> vert[i][j] = img -> vert[i + decalage_y][j + decalage_x];       // pareil avec le vert
            nouv -> bleu[i][j] = img -> bleu[i + decalage_y][j + decalage_x];       // pareil avec le bleu
        }
    }

    return nouv;                                                                    // on renvoie la nouvelle image dans le format 4/3
}

struct image *redimensionner_image(struct image *img){                          // Fonction qui permet de redimensionner une image pour quelle soit en format 1024x768
    if (img == NULL || img -> largeur <= 0 || img -> hauteur <= 0){             // On vérifie qu'on a bien une image et quelle est dans les bonnes dimensions
        printf("Erreur l'image est invalide\n");                                // si une des conditions n'est pas vérifier on affiche une erreur
        return NULL;
    }
    struct image *nouv = malloc(sizeof(struct image));                          // On alloue de la mémoire pour stocker une nouvelle image
    if (nouv == NULL){                                                          // On vérifie que la mémoire a bien été allouer
        printf("Erreur lors de la création de la nouvelle image\n");            // On affiche une erreur si l'allocation de la mémoire a échoué
        return NULL;
    }
    nouv -> largeur = LARGEUR;                                                  // On attribue a 1024 (qui a été défini plus haut avec "#define LARGEUR 1024")
    nouv -> hauteur = HAUTEUR;                                                  // pareil avec la hauteur
    nouv -> range = img -> range;                                               // On indique qu'on conserve le range de l'image originale
    nouv -> rouge = NULL;                                                       // On indique qu'on met a null pour l'instant car on alloura la mémoire plus tard
    nouv -> vert = NULL;                                                        // pareil pour le vert 
    nouv -> bleu = NULL;                                                        // pareil pour le bleu
    if (allouer_memoire_image(nouv) == -1){                                     // On alloue de la mémoire pour nos 3 couleurs rouge, vert et bleu
        libere_image(nouv);                                                     // si l'allocation échoue alors on libère la mémoire
        return NULL;                                                            // et on quitte la fonction
    }
    int i, j;
    int x_source, y_source;                                                     // on déclare les coordonnées x et y du pixel source
    for (i = 0; i < nouv -> hauteur; i++){
        y_source = (long long)i * img -> hauteur / nouv -> hauteur;             // nous permet de savoir quelle pixel de l'image d'origine correspond au pixel de la nouvelle image (ligne)
        for (j = 0; j < nouv -> largeur; j++){
            x_source = (long long)j * img -> largeur / nouv -> largeur;         // pareil mais cette fois sur les colonnes

            nouv -> rouge[i][j] = img -> rouge[y_source][x_source];             // on copie la composante rouge correspondante a celle de l'image d'origine
            nouv -> vert[i][j] = img -> vert[y_source][x_source];               // pareil pour le vert
            nouv -> bleu[i][j] = img -> bleu[y_source][x_source];               // pareil pour le bleu
        }
    }
    return nouv;
}

int ecrire_image_ppm(struct image *img, const char *nom){                                               // Fonction qui nous permet d'ecrire dans l'image qu'on a convertie en image.ppm 
    if (img == NULL){                                                                                   // On vérifie que le pointage vers l'image est valide
        printf("Erreur l'image n'est pas valide\n");                                                    // si elle ne s'est pas ouverte, on affihce une erreur
        return -1; 
    }   
    FILE *fichier = fopen(nom, "w");                                                                    // On ouvre maintenant notre fichier en mode écriture (write)
    if (fichier == NULL){                                                                               // On vérifie si le fichier s'est bien ouvert
        printf("Erreur lors de la création du fichier %s\n", nom);                                      // si il ne s'est pas ouvert on affiche une erreur 
        return -1;
    }
    fprintf(fichier, "P3\n");                                                                           // Maintenant qu'on s'est assuré que le fichier est bein ouvert, on écrit les informations qui sont dans l'image originale, ici P3 (pour confirmer qu'on est dans une image ppm)
    fprintf(fichier, "%d %d\n", img -> largeur, img -> hauteur);                                        // on écrit la valeur de la hauteur et de la largeur 
    fprintf(fichier, "%d\n", img -> range);                                                             // et du range
    int i, j;                       
    for (i = 0; i < img -> hauteur; i++){                                                               // parcours les lignes de l'image                    
        for (j = 0; j < img -> largeur; j++){                                                           // parcours les colonnes de l'image
            fprintf(fichier, "%d %d %d\n", img -> rouge[i][j], img -> vert[i][j], img -> bleu[i][j]);   // Avec une double boucle on écrit les composantes rouge, vert et bleu 
        }
    }
    int erreur = ferror(fichier);                                                                       // On vérifie si une erreur c'est produite pendant l'écriture avant de fermer le fichier
    if (fclose(fichier) != 0 || erreur != 0){                                                          // On ferme le fichier et on vérifie les erreurs après fermeture      
        printf("Erreur lors de l'ecriture du fichier\n");                                               // Si il y a bien une erreur on previent qu'il y en a une 
        return -1;
    }                                                                              
    return 0;
}

int moyenne_4_pixels(int **couleur, int i, int j){                                                  // Fonction qui permet de calculer moyenne de 4 pixels
    i = 2 * i;                                                                                      // On multiplie i par 2 pour se déplacer de 2 lignes en 2 lignes dans l'image originale
    j = 2 * j;                                                                                      // pareil pour j 
    return (couleur[i][j] + couleur[i][j + 1] + couleur[i + 1][j] + couleur[i + 1][j + 1]) / 4;     // On additionner les 4 composantes d'une couleur (exemple : rouge) a leurs coordonées (i, j) puis on divise par 4 (cette formule nous est donnée dans le 2.3.1)
}

struct image *reduire_image(struct image *img){                                 // Fonction qui permet de diviser les dimensions d'une image par 2 
    if (img == NULL || img->largeur < 2 || img->hauteur < 2){                   // On vérifie que l'image existe et que ces dimensions sont valides
        printf("Erreur : image invalide\n");                                    // Si non on affiche une erreur
        return NULL;
    }
    struct image *nouv = malloc(sizeof(struct image));                          // On alloue de la mémoire pour la nouvelle image 
    if (nouv == NULL){                                                          // On vérifie que l'allocation a bien fonction 
        printf("Erreur lors de la creation de la nouvelle image\n");            // Si non on affiche une erreur
        return NULL;
    }
    nouv -> largeur = img -> largeur / 2;                                       // On divise par 2 la largeur de l'image
    nouv -> hauteur = img -> hauteur / 2;                                       // pareil pour la hauteur 
    nouv -> range = img -> range;                                               // on garde le range de l'image originale 
    nouv -> rouge = NULL;                                                       // On indique qu'on alloue pas de mémoire pour la composante rouge 
    nouv -> vert = NULL;                                                        // pareil pour la composante vert 
    nouv -> bleu = NULL;                                                        // pareil pour la composante bleu
    if (allouer_memoire_image(nouv) == -1){                                     // On alloue de la mémoire pour les composantes 
        libere_image(nouv);                                                     // Si l'allocation échoue alors on libère la mémoire allouer 
        return NULL;
    }
    int i, j;                                                                   
    for (i = 0; i < nouv -> hauteur; i++){                                      // on parcours les lignes de la nouvelle image                 
        for (j = 0; j < nouv -> largeur; j++){                                  // on parcours les colonnes de la nouvelle image                       
            nouv -> rouge[i][j] = moyenne_4_pixels(img -> rouge, i, j);         // on calcule la moyenne des 4 composantes rouge
            nouv -> vert[i][j] = moyenne_4_pixels(img -> vert, i, j);           // pareil avec le vert
            nouv -> bleu[i][j] = moyenne_4_pixels(img -> bleu, i, j);           // pareil avec le bleu
        }
    }
    return nouv;                                                                // On renvoie l'image avec les dimensions qui sont divisé par 2
}

struct image *generer_image(struct image *img, const char *nom){                                                        // Fonction qui permet de générer et enregistrer les neuf résolutions d'une image puis renvoie l'image finale en 4x3
    char chemin[1024];                                                                                                  // On crée une chaine de caractère pour stocker le chemin de l'image
    while (img != NULL){                                                                                                // On crée une boucle qui continue tant que l'image existe
        int n = snprintf(chemin, sizeof chemin, "IMAGES/BASE_PPM/%dx%d/%s.ppm",img -> largeur, img -> hauteur, nom);    // On initialise une variable n qui représente le nombre de caractères nécessaire pour écrire le chemin IMAGES/BASE_PPM........
        if (n < 0 || n >= 1024 || ecrire_image_ppm(img, chemin) == -1){                                                 // On vérifie si la construction du chemin a échoué, si le chemin est trop long ou juste si l'ecriture a échoué
            libere_image(img);                                                                                          // Si une de ces conditions est vérifié on aura une erreur donc on libère l'image
            return NULL;
        }
        if (img -> largeur == 4 && img -> hauteur == 3){                                                                // On vérifie si on a atteint les dimensions 4/3
            return img;                                                                                                 // si oui on renvoie l'image obtenue en 4/3
        }
        struct image *nouv = reduire_image(img);                                                                        // on crée une nouvelle image qui va etre diviser par 2 grace a la fonction reduire_image
        libere_image(img);                                                                                              // on libère la mémoire de l'ancienne image 
        img = nouv;                                                                                                     // la nouvelle image devient l'image a traiter 
    }
    return NULL;                                                                                                            
}

void moyenne_images(struct image *img, int *moyenne_rouge, int *moyenne_vert, int *moyenne_bleu) {
    long somme_rouge = 0;
    long somme_vert = 0;
    long somme_bleu = 0;
    for (int i = 0; i < img -> hauteur; i++) {
        for (int j = 0; j < img -> largeur; j++) {
            somme_rouge += img -> rouge[i][j]; //la somme des pixels
            somme_vert += img -> vert[i][j];
            somme_bleu += img -> bleu[i][j];
        }
    }
    long total_pixels = img -> largeur * img -> hauteur; // Calcul du nombre total de pixels H x L
    *moyenne_rouge = somme_rouge / total_pixels;
    *moyenne_vert = somme_vert / total_pixels;
    *moyenne_bleu = somme_bleu / total_pixels;
}


int stockage_pixels_images_liste(FILE *fichier, const char *nom, struct image *img){       
    if (fichier == NULL || nom == NULL || img == NULL){                                     // On vérifie si le fichier, le nom et l'image existe 
        return -1;                                                                          
    }
    if (img->largeur != 4 || img->hauteur != 3){                                            // On vérifie que l'image possède bien les dimensions 4/3
        return -1;
    }
    int r, v, b;                                                                            // On initialise r, v et b qui vont stocker les moyennes des composantes rouge, vert et bleu
    moyenne_images(img, &r, &v, &b);                                                        // On calcul la moyenne de nos 3 composantes 
    if (fprintf(fichier, "%s %d %d %d\n", nom, r, v, b) < 0){                               // On écrit le nom de l'image ainsi que la moyenne des 3 composantes
        return -1;                                                                          // Si l'écriture échoue, on quitte la fonction
    }
    return 0;
}

int main(){
    if (cree_dossier() == -1) {                                                                 // Cree les dossier qui stocke les images jpeg
        printf("Erreur dans la creation de dossier/fichier\n");
        return -1;
    }

    DIR *dossier = opendir("IMAGES/BASE");                                                      // Ouvre le dossier avec les images jpeg
    
    if (dossier == NULL) {                                                                      // On vérifie que le dossier c'est bien ouvert
        printf("Erreur dans l'ouvertir du dossier\n");                                          // Si non, on affiche une erreur
        return -1;
    
    }

    FILE *liste = fopen("IMAGES/pixels-images.liste", "w");                                     // On cree et on ouvre le fichier qui stockera les moyennes des composantes rouges, vert et bleu 

    if (liste == NULL){                                                                         // On verifie que le fichier a bien ete ouvert
        printf("Erreur dans l'ouverture du fichier liste\n");                                   // si non, on affiche une erreur
        closedir(dossier);                                                                      // On ferme le dossier BASE ouvert juste avant
        return -1;
    }

    int nb_image_max = 10;//pour le debut                                                       // On définit le nombre d'image max (il faut faire une fonction qui augmente ce nombre si le tableau est plein)
    int nb_image = 0;                                                                           // On initialise un compteur qui compte le nombre d'image
    struct image **tb_img = malloc(nb_image_max * sizeof(struct image *));                      // On définit un tableau d'image qui permet de stocker en mémoire toutes les images grace a un pointeur de pointeur
    char **tb_nom = malloc(nb_image_max * sizeof(char *));                                      // On définit un tableau qui permer de stocker en mémoire les noms des images

    if (tb_img == NULL || tb_nom == NULL){                                                      // On vérifie que les allocations on bien été définit 
        free(tb_img);                                                                           // Si non, on libère la mémmoire allouer pour la tableau des images
        free(tb_nom);                                                                           // Pareil pour le tableau des noms
        closedir(dossier);                                                                      // On ferme le dossier BASE ouvert juste avant
        fclose(liste);                                                                          // On ferme aussi notre fichier liste qui stockait les moyennes des composantes rouges, vert et bleu                                                
        return -1;
    }

    struct dirent *fichier;                                                                     // On ouvre le fichier du dossier

    while ((fichier = readdir(dossier)) != NULL) {                                              // On parcours chaque fichier du dossier BASE
        if (strcmp(fichier -> d_name, ".") == 0 || strcmp(fichier -> d_name, "..") == 0) {      // On skip le . et le .. contenue dans le dossier (car en C les deux premier fichier du dossier sont toujours '.' et '..')
            continue;
        }
        
        char *nom = convertir_ppm(fichier -> d_name);                                           // On convertir l'image en ppm + on change son nom en .ppm + on le place dans BASE_PPM

        if (nom == NULL){
            continue;
        }

        char chemin[1024];                                                                      // On crée un chaine de caractère qui correspond a notre chemin

        int n = snprintf(chemin, sizeof(chemin), "IMAGES/BASE_PPM/%s.ppm", nom);                // On définit le chemin 

        if (n < 0 || n >= 1024){                                                                // Si le nombre de caractère est inférieur a 0 ou supérieur ou égale a 1000 alors on libère la mémoire allouer
            free(nom);
            continue;
        }

        struct image *img = lire_image_ppm(chemin);                                             // On lit l'image que l'on vient de convertir en ppm

        if (img == NULL){
            free(nom);
            continue;
        }

        if (nb_image == nb_image_max) {
            int inter = nb_image_max + 1000;

            struct image **tb_inter = realloc(tb_img, inter * sizeof(struct image *));

            if (tb_inter == NULL){                                                              // On vérifie que la réallocation de la mémoire a fonctionné
                printf("Erreur lors de la reallocation\n");
                libere_image(img);
                free(nom);
                break;
            }

            tb_img = tb_inter;

            char **nom_inter = realloc(tb_nom, inter * sizeof(char *));                         // On aggrandie le tableau des noms en réallouant de la mémoire

            if (nom_inter == NULL){                                                             // On vérifie que la réallocation de la mémoire a fonctionné
                printf("Erreur lors de la reallocation\n");
                libere_image(img);
                free(nom);
                break;
            }
            
            tb_nom = nom_inter;                                                                 // On actualise le tableau des nom
            nb_image_max = inter;                                                               // pareil avec la capacité des 2 tableaux
        }

        tb_img[nb_image] = img;                                                                 // On stocke cette image dans notre tableau 
        tb_nom[nb_image] = nom;                                                                 // On stocke son nom dans le meme indice
        nb_image ++;                                                                            // On augmente de le nombre d'images
    }

    int nb_image_traite = 0;                                                                    // On initialise le nombre d'image traiter

    for (int i = 0; i < nb_image; i++){                                                         // Avec une boucle, on parcours toute les images du tableau
        struct image *recadrer = recadrer_image(tb_img[i]);                                     // On recadre notre image origniale en 4/3 (en créant une nouvelle image)
        libere_image(tb_img[i]);                                                                // Puis on libère l'image originale
        
        if (recadrer == NULL){                                                                  // On vérifie que le recadrage a bien fonctionner 
            printf("Erreur lors du recadrage\n");                                               // Si non on affiche une erreur 
            continue;
        }

        struct image *redimensionnee = redimensionner_image(recadrer);                          // On redimmensionne l'image qu'on vient de recadrer en 4/3 en 1024x768
        libere_image(recadrer);                                                                 // On libère l'image qu'on avait recadrer juste avant

        if (redimensionnee == NULL){                                                            // On vérifie que le redimenssionement de l'image a fonctioner
            printf("Erreur lors du redimensionnement\n");                                       // Si non on affiche une erreur
            continue;
        }

        struct image *finale = generer_image(redimensionnee, tb_nom[i]);                        // On génère les 9 résolutions de l'image demander jusqu'au 4x3

        if (finale == NULL){                                                                    // On vérifie si la génération a fonctionner
            printf("Erreur lors de la generation des images\n");                                // Si non on affiche une erreur
            continue;
        }

        if (stockage_pixels_images_liste(liste, tb_nom[i], finale) == -1){                      // On calcul et stocke les moyennes des composantes rouge, vert et bleu
            printf("Erreur lors du stockage des moyennes\n");                                   // Si le calcul et le stockage a échoué, on affiche une erreur
            libere_image(finale);                                                               // Et on libère notre image 
            continue;
        }

        libere_image(finale);                                                                   // On libère notre image finale                             
        nb_image_traite++;                                                                      // On augmente le nombre d'image traiter
        printf("l'image %s a bien été traiter\n", tb_nom[i]);                                   // On affiche que l'image a bien été traiter
    }

    closedir(dossier);

    for (int i = 0; i < nb_image; i++) {                                                        // On libère chaque nom d'image
        free(tb_nom[i]);
    }

    free(tb_img);                                                                               // On libère la mémoire allouer pour le tableau des images
    free(tb_nom);                                                                               // pareil pour le tableau avec les noms

    if (fclose(liste) != 0){                                                                    // On ferme le fichier contenant la moyennes des composantes rouge, vert et bleu
        printf("Erreur lors de la fermeture du fichier liste\n");
    }

    printf("%d images traitees sur %d images chargees\n", nb_image_traite, nb_image);           // affiche le nombre d'image traiter et le nombre d'image

    return 0;
}