# =====================================================
#  Super Bulles - Makefile (Linux / MinGW)
#  Compile en utilisant Allegro 4.
# =====================================================

CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -Isrc
LDFLAGS = -lalleg -lm

SRC_DIR = src
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/joueur.c \
          $(SRC_DIR)/bulle.c \
          $(SRC_DIR)/projectile.c \
          $(SRC_DIR)/niveau.c \
          $(SRC_DIR)/partie.c \
          $(SRC_DIR)/collisions.c \
          $(SRC_DIR)/affichage.c \
          $(SRC_DIR)/ihm.c \
          $(SRC_DIR)/menu.c \
          $(SRC_DIR)/sauvegarde.c

OBJECTS = $(SOURCES:.c=.o)
TARGET  = super_bulles

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

.PHONY: all clean
