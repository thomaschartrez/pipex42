AR = ar -rcs

CC = gcc

CFLAGS = -Wall -Wextra -Werror

EXEC = pipex

SRC =  main.c

OBJS = $(SRC:.c=.o)

all : $(EXEC)

$(EXEC) : $(OBJS)
	make -C ft_printf
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS) ft_printf/libftprintf.a
 
clean:
	make -C ft_printf clean
	rm -rf $(OBJS)

fclean : clean 
	make -C ft_printf fclean
	rm -rf $(EXEC)

re : fclean
	make -C ft_printf re
	make all

.PHONY: all clean fclean re