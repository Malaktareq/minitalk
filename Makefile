SRCS = server.c client.c
OBJS = $(SRCS:.c=.o)
CFLAGS = -Wall -Werror -Wextra
LINK = -L./libft -lft
CC = cc

all: libft server client

server  : server.o 
	$(CC) server.o $(LINK) -o server
	
client : client.o
	$(CC) client.o $(LINK) -o client
libft :
	make -C libft 
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean :
	make fclean -C libft 
	rm -rf $(OBJS)

fclean : clean
	make fclean -C libft
	rm -rf server client
re : fclean all
.PHONY : clean all fclean libft