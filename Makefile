CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic -O2
OBJ = main.o team.o teamlist.o match.o matchlist.o entrada.o relatorio.o

.PHONY: all clean
all: campeonato

campeonato: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJ:.o=.d)

clean:
	rm -f $(OBJ) $(OBJ:.o=.d) campeonato campeonato.exe
