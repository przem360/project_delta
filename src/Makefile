CC = gcc
CFLAGS = -Wall -Wextra -std=c99
LDFLAGS_SDL = -lSDL -lSDL_image -lSDL_ttf
LDFLAGS_NC = -lncurses

# sudo apt install libsdl1.2-dev libsdl-image1.2-dev libsdl-ttf2.0-dev libncurses-dev

OBJS = settings.o main.o battle.o npc.o character.o helpers.o log.o scenes.o ui_txt.o

all: game_sdl game_nc

game_sdl: $(OBJS) ui_sdl.o ui_sdl_dispatcher.o
	$(CC) $(CFLAGS) $(OBJS) ui_sdl.o ui_sdl_dispatcher.o -o game_sdl $(LDFLAGS_SDL)

game_nc: $(OBJS) ui_nc.o ui_nc_dispatcher.o
	$(CC) $(CFLAGS) $(OBJS) ui_nc.o ui_nc_dispatcher.o -o game_nc $(LDFLAGS_NC)

settings.o: helpers.h settings.h
	$(CC) $(CFLAGS) -c settings.c -o settings.o

main.o: main.c log.h globals.h settings.h ui.h scenes.h
	$(CC) $(CFLAGS) -c main.c -o main.o

battle.o: battle.c battle.h log.h helpers.h globals.h
	$(CC) $(CFLAGS) -c battle.c -o battle.o

character.o: character.c character.h log.h helpers.h
	$(CC) $(CFLAGS) -c character.c -o character.o

npc.o: npc.c npc.h log.h
	$(CC) $(CFLAGS) -c npc.c -o npc.o

helpers.o: helpers.c settings.h helpers.h
	$(CC) $(CFLAGS) -c helpers.c -o helpers.o

log.o: log.c log.h
	$(CC) $(CFLAGS) -c log.c -o log.o

scenes.o: scenes.c settings.h helpers.h scenes.h
	$(CC) $(CFLAGS) -c scenes.c -o scenes.o

ui_txt.o: ui_txt.c log.h globals.h settings.h scenes.h ui_txt.h ui.h
	$(CC) $(CFLAGS) -c ui_txt.c -o ui_txt.o

ui_sdl.o: ui_sdl.c log.h globals.h settings.h scenes.h ui_sdl.h ui.h
	$(CC) $(CFLAGS) -c ui_sdl.c -o ui_sdl.o

ui_nc.o: ui_nc.c log.h globals.h settings.h scenes.h ui_nc.h ui.h
	$(CC) $(CFLAGS) -c ui_nc.c -o ui_nc.o


ui_sdl_dispatcher.o: ui.c log.h globals.h settings.h ui_txt.h ui_sdl.h ui.h
	$(CC) $(CFLAGS) -DVER_SDL=1 -c ui.c -o ui_sdl_dispatcher.o

ui_nc_dispatcher.o: ui.c log.h globals.h settings.h ui_txt.h ui_nc.h ui.h
	$(CC) $(CFLAGS) -DVER_NC=1 -c ui.c -o ui_nc_dispatcher.o


clean:
	rm -f game_sdl game_nc *.o *.log *.LOG
