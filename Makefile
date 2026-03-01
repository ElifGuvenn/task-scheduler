# ============================================================
# Görev Zamanlayıcı – Makefile
# ============================================================

CC      := gcc
TARGET  := task-scheduler
SRCDIR  := src
INCDIR  := include

SRCS    := $(wildcard $(SRCDIR)/*.c)
OBJS    := $(SRCS:.c=.o)

GTK_CFLAGS := $(shell pkg-config --cflags gtk+-3.0)
GTK_LIBS   := $(shell pkg-config --libs   gtk+-3.0)

CFLAGS  := -Wall -Wextra -Wpedantic -std=c11 -I$(INCDIR) $(GTK_CFLAGS)
LDFLAGS := $(GTK_LIBS) -lpthread

.PHONY: all clean install uninstall

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "Build successful"

$(SRCDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRCDIR)/*.o $(TARGET)
