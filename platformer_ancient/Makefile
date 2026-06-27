CC=g++
CFLAGS=-g -fPIC -fpermissive -static -static-libgcc
LIBS=-lmingw32 lib/libSDL2.a lib/libSDL2main.a lib/libSDL2_ttf.a lib/libSDL2_mixer.a lib/libSDL2_image.a bin/SDL2.dll bin/SDL2_mixer.dll bin/SDL2_ttf.dll bin/SDL2_image.dll

all: bin/platformer.exe

bin/platformer.exe: src/*
	$(CC) -I include $(CFLAGS) $(LIBS) $^ -o $@