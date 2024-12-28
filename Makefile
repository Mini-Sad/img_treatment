
CC = gcc -Wall -Wextra


OBJ = main.o pictures.o filename.o lut.o
TARGET = projet



all: $(TARGET)

main.o: main.c pictures.h filename.h
pictures.o: pictures.c pictures.h
filename.o: filename.c filename.h
lut.o: lut.c lut.h



$(TARGET): $(OBJ)
	$(CC) -o $@ $^ -lm


%.o: %.c
	$(CC) -c $< -o $@


# clean
clean:
	rm -f $(TARGET) *.o