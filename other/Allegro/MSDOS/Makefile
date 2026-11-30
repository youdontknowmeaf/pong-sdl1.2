DJGPP_DIR := /usr/local/djgpp
export PATH := $(DJGPP_DIR)/i586-pc-msdosdjgpp/bin:$(DJGPP_DIR)/bin:$(PATH)
export GCC_EXEC_PREFIX := $(DJGPP_DIR)/lib/gcc/
export DJDIR := $(DJGPP_DIR)/i586-pc-msdosdjgpp

CC := $(DJGPP_DIR)/bin/i586-pc-msdosdjgpp-gcc
CFLAGS := -O2 -Wall -fgnu89-inline -Iinclude
LDFLAGS := -Llib
LDLIBS := -lalleg

SRC := main.c
OBJ := $(SRC:.c=.o)
TARGET := MAIN.EXE

.PHONY: all clean allegro run

all: $(TARGET)

$(TARGET): $(OBJ) lib/liballeg.a
	$(CC) $(OBJ) $(LDFLAGS) $(LDLIBS) -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	dosbox -c "mount c ." -c "c:" -c "$(TARGET)" -c "exit"

clean:
	rm -f $(OBJ) $(TARGET) MAIN.exe
