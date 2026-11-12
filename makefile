all:
	@-mkdir bin
	$(CC) test/main.c -DDEBUG -g -lm -o bin/main.bin
	./bin/main.bin
