AR = ar -rcs

CC = gcc

CFLAGS = -Wall -Wextra -Werror

EXEC = pipex

SRC =  main.c

OBJS = $(SRC:.c=.o)

all : $(EXEC)

$(EXEC) : $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)
 
clean:
	rm -rf $(OBJS)

fclean : clean 
	rm -rf $(EXEC)

re : fclean
	make all

.PHONY: all clean fclean re