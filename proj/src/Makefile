CC = gcc
CFLAGS = -Wall -Wextra -I./include
LDFLAGS = -llcf -lm

SRC = src/timer.c src/keyboard.c src/mouse.c src/video_gr.c src/kbc.c main.c
OBJ = $(SRC:.c=.o)
TARGET = proj

all: $(TARGET)

$(TARGET): $(OBJ)
    $(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
    $(CC) $(CFLAGS) -c $< -o $@

clean:
    rm -f $(OBJ) $(TARGET)