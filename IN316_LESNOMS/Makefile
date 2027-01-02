run: initialiser mosaique

initialiser: initialiser.c initialiser.h
	gcc -Wall -Wextra -std=c11 -o initialiser initialiser.c

mosaique: mosaique.c zoom.c initialiser.c uvsqgraphics_2.o initialiser.h mosaique.h zoom.h
	gcc -Wall -Wextra -std=c11 -Dinitialiser_sans_main `sdl2-config --cflags` -o mosaique mosaique.c zoom.c initialiser.c uvsqgraphics_2.o `sdl2-config --libs` -lSDL2_ttf -lm

uvsqgraphics_2.o: uvsqgraphics_2.c uvsqgraphics_2.h uvsqcouleur_2.h
	gcc -O2 -Wall `sdl2-config --cflags` -c uvsqgraphics_2.c -o uvsqgraphics_2.o

test: test.c initialiser.c mosaique.c initialiser.h mosaique.h zoom.h
	gcc -Wall -Wextra -std=c11 -Dinitialiser_sans_main -DSANS_MAIN -o test test.c initialiser.c mosaique.c
	./test

clean:
	rm -f initialiser mosaique test uvsqgraphics_2.o

reset: clean
	rm -rf IMAGES/BASE_PPM
	rm -f IMAGES/pixels-images.liste IMAGES/mosaique.ppm
	rm -f dossier_test/photo.ppm

zip:
	rm -rf IN316_LESNOMS IN316_LESNOMS.zip
	mkdir IN316_LESNOMS
	mkdir IN316_LESNOMS/IMAGES
	cp *.c *.h Makefile IN316_LESNOMS
	cp -r dossier_test IN316_LESNOMS
	cp -r IMAGES/BASE IN316_LESNOMS/IMAGES
	zip -r IN316_LESNOMS.zip IN316_LESNOMS
	rm -rf IN316_LESNOMS

.PHONY: run clean reset zip