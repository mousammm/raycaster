CFLAGS = -I./include/
LDFLAGS += -lraylib -lm

TARGET = raycaster

main: main.c
	gcc $(CFLAGS) -o $(TARGET) main.c $(LDFLAGS)

clean:
	rm ./$(TARGET)

run:
	./$(TARGET)
