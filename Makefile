CC = gcc
CFLAGS = -Wall -Wextra
LDLIBS = -lcrypto

OBJ = src/main.o src/scanner.o src/hasher.o src/baseline.o src/detector.o

fim: $(OBJ)
	$(CC) $(OBJ) -o fim $(LDLIBS)

# Rebuild everything if a header changes
$(OBJ): $(wildcard src/*.h)

clean:
	rm -f fim $(OBJ)

.PHONY: clean
