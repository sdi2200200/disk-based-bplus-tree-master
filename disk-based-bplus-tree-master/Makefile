CC = gcc
CFLAGS = -g -I ./include/ -O2
LDFLAGS = -L ./lib/ -Wl,-rpath,./lib/
LDLIBS = -lbf -lhp_file

TARGET = ./build/sort_main
SOURCES = ./examples/sort_main.c ./src/record.c ./src/sort.c ./src/merge.c ./src/chunk.c

.PHONY: sort run clean

sort:
	@echo "Compile sort_main ..."
	$(CC) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $(TARGET)

run: sort
	@echo "Run sort_main ..."
	$(TARGET)

clean:
	@echo "Clean build artifacts ..."
	rm -f $(TARGET)
