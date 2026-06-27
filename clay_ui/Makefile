CC=gcc
LIBS=-lm -lz -lmingw32 ./lib/libSDL2.a ./lib/libSDL2_image.a ./lib/libSDL2_ttf.a .\lib\libSDL2main.a  D:\lib\SDL2.dll D:\lib\SDL2_image.dll D:/lib/SDL2_ttf.dll
CFLAGS=-I. -Wall -Wextra

main.exe: src/*
	$(CC) $(CFLAGS) -o $@ $(LIBS) -I include $^