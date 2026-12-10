CC      = gcc
CFLAGS  = -Wall -Wextra -O2
TARGET  = diag_engine
DEVELOP     = Develop/diag_engine.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
