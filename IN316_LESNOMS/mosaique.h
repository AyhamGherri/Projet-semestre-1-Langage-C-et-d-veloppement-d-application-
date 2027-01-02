#ifndef MOSAIQUE_H
#define MOSAIQUE_H

typedef struct { int r, v, b; } pixel;

int parcours(pixel *p, int num[]);
char *fct_nom_image_choisie(int k, char nom[1000]);

#endif