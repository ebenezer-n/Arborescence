CC      = gcc
CFLAGS  = -Wall -Wextra -Werror -std=c11 -g
LDFLAGS =

OBJS = main.o \
       parser_arborescence.o \
       compter_fichiers.o \
       profondeur_max.o \
       taille_totale.o \
       afficher_arbre.o \
       liberer_arbre.o

TARGET = arborescence

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c arborescence.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

re: clean all

.PHONY: all clean re