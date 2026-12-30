run: initialiser mosaique

initialiser: initialiser.c initialiser.h
	gcc -Wall -Wextra -std=c11 -o initialiser initialiser.c

mosaique: mosaique.c initialiser.c mosaique.h initialiser.h
	gcc -Wall -Wextra -std=c11 -Dsans_main -Dinitialiser_sans_main -o mosaique mosaique.c initialiser.c

test: test.c initialiser.c mosaique.c initialiser.h mosaique.h
	gcc -Wall -Wextra -std=c11 -Dsans_main -Dinitialiser_sans_main -o test test.c initialiser.c mosaique.c
	./test

clean:
	rm -f initialiser mosaique