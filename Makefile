all: mapgen

mapgen: src/mapgen.c
	$(CC) -o mapgen src/mapgen.c -Wall -W -pedantic -std=c99

clean:
	rm mapgen

