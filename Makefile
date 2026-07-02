CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

TARGET = student_app
OBJ = main.o student.o

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

main.o: main.c student.h
	$(CC) $(CFLAGS) -c main.c

student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c

clean:
	rm -f $(TARGET) $(OBJ)
