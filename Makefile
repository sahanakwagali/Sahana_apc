CC = gcc

SRC = main.c \
      validate.c \
      create_list.c \
      insert_at_last.c \
      insert_first.c \
      print_list.c \
      arithmetic.c \
      compare_lists.c \
      remove_leading_zeros.c \
      delete_list.c

OBJ = $(SRC:.c=.o)

TARGET = apc

$(TARGET): $(OBJ)
	$(CC) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) -c $<

clean:
	rm -f *.o $(TARGET)