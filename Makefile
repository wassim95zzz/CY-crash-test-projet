# Makefile du projet Crash Tech
#   make        : compile le programme crashTech
#   make clean  : supprime les fichiers créés par la compilation

CC = gcc
CFLAGS = -Wall -Wextra -std=c99
EXEC = crashTech
OBJETS = main.o outils.o lecture.o avl.o mode_annee.o

# Règle par défaut : fabrique l'exécutable
all: $(EXEC)

# Édition de liens : on assemble tous les fichiers .o
$(EXEC): $(OBJETS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJETS)

# Une règle par module : le .o est refait si le .c ou un .h utilisé change
main.o: main.c outils.h mode_annee.h
	$(CC) $(CFLAGS) -c main.c

outils.o: outils.c outils.h
	$(CC) $(CFLAGS) -c outils.c

lecture.o: lecture.c lecture.h outils.h
	$(CC) $(CFLAGS) -c lecture.c

avl.o: avl.c avl.h lecture.h outils.h
	$(CC) $(CFLAGS) -c avl.c

mode_annee.o: mode_annee.c mode_annee.h avl.h lecture.h outils.h
	$(CC) $(CFLAGS) -c mode_annee.c

# Nettoyage : supprime les .o et l'exécutable
clean:
	rm -f *.o $(EXEC)
