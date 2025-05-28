CC = gcc
CFLAGS = -Wall -g -fsanitize=address -D_POSIX_C_SOURCE=200112L -D_GNU_SOURCE

SRC_PATH = .
OBJ_PATH = .
TARG = test

TARGET_NAME := $(TARG)
SRC_NAMES := $(TARG) ftp_tools sock_util

SRC = $(addprefix $(SRC_PATH)/, $(addsuffix .c, $(SRC_NAMES)))
OBJ = $(addprefix $(OBJ_PATH)/, $(addsuffix .o, $(SRC_NAMES)))
TARGET := $(TARGET_NAME)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ -lm

$(OBJ_PATH)/%.o: $(SRC_PATH)/%.c
	$(CC) $(CFLAGS) -o $@ -c $^

rebuild: clean all

run: all
	./$(TARG)

clean:
	rm -f $(TARGET_NAME) *.o