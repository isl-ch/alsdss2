# Makefile for History of Algeria Database

CC = gcc
CFLAGS = -Wall -Wno-unused-variable -Wno-use-after-free

# Console application (no dependencies needed)
console: main.c linked_list.c stack.c tree.c recursion.c
	$(CC) $(CFLAGS) -o history_db main.c -lm
	@echo "Built: ./history_db"

# GTK GUI application (requires libgtk-3-dev)
gui: gui.c linked_list.c stack.c tree.c recursion.c
	$(CC) $(CFLAGS) -o history_gui gui.c $$(pkg-config --cflags --libs gtk+-3.0) -lm
	@echo "Built: ./history_gui"

# Build both
all: console gui

# Run console
run: console
	./history_db

# Run GUI
run-gui: gui
	./history_gui

# Install GTK3 dev (needed for GUI)
install-gtk:
	sudo apt-get install -y libgtk-3-dev

clean:
	rm -f history_db history_gui temp.txt

.PHONY: console gui all run run-gui install-gtk clean
