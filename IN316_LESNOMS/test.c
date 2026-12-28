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
    else {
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
    if (lire_pixel == -1) {
        printf("lire_pixel ne marche pas\n");
    }

    libere_image(img);
}
int main(){
    test_dossier();
    test_conversion();
    

    return 0;
}