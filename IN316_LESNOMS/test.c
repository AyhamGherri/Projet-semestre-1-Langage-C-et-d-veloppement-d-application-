#include "Initialiser.c"
// cree_dossier
void test_verifie_dossier(){
    if (verifie_dossier("dossier_test")){
        printf("verifier_dossier marche bien\n");
    } 
    else {
        printf("verifie_dossier ne marche pas\n");
    }
}
//cree_dossier
void test_cree_dossier(){
    if (cree_dossier() == 0){
        printf("cree_dossier marche bien\n");
    }
    if (cree_dossier() == -1) {
        printf("cree_dossier ne marche pas\n");
    }
}
//convertir_ppm
void test_convertir_ppm(){
    char *a = NULL;
    if ((a = convertir_ppm("../../dossier_test/photo.png")) != NULL){
        printf("convertir_ppm marche bien\n");
    } 
    if (a=convertir_ppm("../../dossier_test/photo.png") == NULL){
        printf("convertir_ppm ne marche pas\n");
    }
    free(nom);
}
//ouvertur_fichier
void test_ouverture_fichier(){
    FILE *f = ouverture_fichier("dossier_test/image.ppm");
    if (f != NULL){
        printf("ouverture_fichier marche bien\n");
        fclose(f);
    } 
    else {
        printf("ouverture_fichier ne marche pas\n");
    }
}
//lire_pixel
void test_lire_pixel(){
    FILE *f = fopen("dossier_test/image_petit.ppm", "r");
    struct image *img = calloc(1, sizeof(struct image));

    if (f != NULL){
        lire_entete(f, img);
        allouer_memoire_image(img);
    }

    if (lire_pixel(f, img) == 0){
        printf("lire_pixel marche bien\n");
    }
    if (lire_pixel(f, img) == -1) {
        printf("lire_pixel ne marche pas\n");
    }

    libere_image(img);
}
//alouer_mémoire_image
void test_allouer_memoire_image(){
    FILE *f = fopen("dossier_test/image_petit.ppm", "r");
    struct image *img = calloc(1, sizeof(struct image));

    // Preparation : lire les dimensions de l'image
    if (f != NULL){
        lire_entete(f, img);
    }

    if (allouer_memoire_image(img) == 0){
        printf("allouer_memoire_image marche bien\n");
    }
    else if (allouer_memoire_image(img) == -1){
        printf("allouer_memoire_image ne marche pas\n");
    }

    if (f != NULL){
        fclose(f);
    }
    libere_image(img);
}
//libere_image
void test_libere_image(){
    struct image *img = lire_image_ppm("dossier_test/image.ppm");
    //jsp comment faire je verrais + tard
}
//lire_image_ppm
void test_lire_image_ppm(){
    struct image *img = lire_image_ppm("dossier_test/image.ppm");
    if ((img != NULL) && (img->largeur == 32) && (img->hauteur == 24) && (lire_image_ppm("dossier_test/p6.ppm")) == NULL && (lire_image_ppm("dossier_test/incomplet.ppm")) == NULL){
        printf("lire_image_ppm marche bien\n");
    }
    //ici on test pas chaque pixel puisque on a deja tester la fonction lire_pixel
    else {
        printf("lire_image_ppm ne marche pas\n");
    }
    libere_image(img);
}

void test_recadrer_image() {

}

void test_redimensionner_image() {

}

void test_ecrire_image_ppm() {

}

void test_moyenne_4_pixels() {

}

void test_reduire_image() {

}
void test_generer_image() {
    
}
int main(){
    //fichier initialiser.c
    test_verifie_dossier();
    test_cree_dossier();
    test_convertir_ppm();
    test_ouverture_fichier();
    test_lire_pixel();
    test_allouer_memoire_image();
    test_libere_image();
    test_lire_image_ppm();
    test_recadrer_image();
    test_redimensionner_image();
    test_ecrire_image_ppm();
    test_moyenne_4_pixels();
    test_reduire_image();
    test_generer_image();
    test_moyenne_images();
    test_stockage_pixels_images_liste();
    //fichier mosaique.c
    return 0;
}