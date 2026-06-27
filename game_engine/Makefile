CC=gcc
CFLAGS=-Wall -Wextra -g -fPIC -O0
WINLIBS=-lmingw32 lib/libSDL2.a lib/libSDL2main.a lib/libSDL2_ttf.a lib/libSDL2_mixer.a lib/libSDL2_image.a bin/SDL2.dll bin/SDL2_mixer.dll bin/SDL2_ttf.dll bin/SDL2_image.dll
LINLIBS=-lSDL2 -lSDL2main -lSDL2_ttf -lSDL2_mixer -lSDL2_image

SRCS=$(shell find src -name '*.c') # use sh on windows or build will fail

windows: game.exe

linux: game

game.exe: $(SRCS)
	$(CC) -I include $(CFLAGS) $(WINLIBS) $^ -o $@

game:
	$(CC) -I include $(CFLAGS) $(LINLIBS)  $^ -o $@

clean:
	rm bin/game.exe