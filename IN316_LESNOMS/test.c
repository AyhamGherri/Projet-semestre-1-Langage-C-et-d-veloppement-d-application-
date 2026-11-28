#include "Initialiser.c"

void test_dossier(){                                                            // Fonction qui nous permet de tester si la création de dossier fonctionne bien
    cree_dossier();                                                             // On appel la fonction cree_dossier

    printf("test des dossers :\n");                             
    printf("BASE_PPM existe : %d\n", verifie_dossier("BASE_PPM"));              // Avec la fonction verifie_dossier on verifie si BASE_PPM existe bien grâce a la fonction cree_dossier
    printf("BASE_PPM/4x3 existe : %d\n", verifie_dossier("BASE_PPM/4x3"));      // De même avec un exemple de BASE_PPM/4x3
}

void test_conversion(){
    printf("test de la conversion :\n");
    convertir_ppm("ArcDeTriomphe.jpg");
}

int main(){
    test_dossier();
    test_conversion();
    // test_allocation();

    return 0;
}