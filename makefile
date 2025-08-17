# Project name derived from directory name
PROJECT_ID := $(shell basename "$(CURDIR)")
PROJECT_ID := $(subst $(space),_,$(PROJECT_ID))
space :=
space +=

# Compiler and flags
CC = gcc
CFLAGS = -std=gnu11 -Iinclude
LDFLAGS = 
EXE = calculator

# Detect OS
ifeq ($(OS),Windows_NT)
    PLATFORM = win
else
    UNAME_S := $(shell uname -s)
    ifeq ($(UNAME_S),Darwin)
        PLATFORM = mac
    else
        PLATFORM = linux
    endif
endif

# Platform-specific settings
ifeq ($(PLATFORM),win)
    DEPS = gtk+-3.0
    CFLAGS += $(shell pkg-config --cflags $(DEPS)) -mwindows
    LDFLAGS += $(shell pkg-config --libs $(DEPS)) -mwindows
else ifeq ($(PLATFORM),mac)
    DEPS = gtk+-3.0 glib-2.0
    CFLAGS += $(shell pkg-config --cflags $(DEPS))
    LDFLAGS += $(shell pkg-config --libs $(DEPS))
else
    DEPS = gtk+-3.0
    CFLAGS += $(shell pkg-config --cflags $(DEPS))
    LDFLAGS += $(shell pkg-config --libs $(DEPS))
endif

# Source files
SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(EXE)

$(EXE): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(EXE) *.o