CC = gcc
CFLAGS = -no-pie -fno-stack-protector -O0 -fno-inline -fno-builtin -Wl,-z,relro,-z,lazy
TARGET = chall

all: $(TARGET)

$(TARGET): $(TARGET).c
	$(CC) $(CFLAGS) -o $(TARGET) $(TARGET).c

clean:
	rm -f $(TARGET)

.PHONY: all clean
